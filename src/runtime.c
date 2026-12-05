#include "runtime.h"
#include "zend_interfaces.h"

/* The boxes key: one PHP object per native address and class, so a fromPointer() of another class at the
 * same address does not clear a live handle. */
typedef struct {
	void *ptr;
	zend_class_entry *ce;
} phpfc_box_key;

static zend_object *phpfc_create_object(zend_class_entry *ce)
{
	phpfc_handle *intern = zend_object_alloc(sizeof(phpfc_handle), ce);

	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	intern->std.handlers = ce->default_object_handlers;
	intern->ptr = NULL;
	intern->owners = 0;
	intern->refs = 0;
	ZVAL_UNDEF(&intern->children);

	return &intern->std;
}

static void phpfc_forget(phpfc_handle *intern)
{
	phpfc_box_key key = { intern->ptr, intern->std.ce };

	if (intern->ptr != NULL
		&& zend_hash_str_find_ptr(&PHPFC_G(boxes), (const char *) &key, sizeof(key)) == &intern->std) {
		zend_hash_str_del(&PHPFC_G(boxes), (const char *) &key, sizeof(key));
	}
}

static void phpfc_free_object(zend_object *object)
{
	phpfc_handle *intern = phpfc_handle_from(object);

	phpfc_forget(intern);
	intern->ptr = NULL;
	zval_ptr_dtor(&intern->children);
	zend_object_std_dtor(object);
}

/* isset() and empty() on a record property ask the native record; a handle that holds NULL has none. */
static int phpfc_has_record(zend_object *obj, zend_string *name, int check_empty, void **cache_slot)
{
	zval rv, *value;
	int has;

	if (phpfc_handle_from(obj)->ptr == NULL) {
		return zend_std_has_property(obj, name, check_empty, cache_slot);
	}
	value = obj->handlers->read_property(obj, name, BP_VAR_IS, NULL, &rv);
	has = check_empty == ZEND_PROPERTY_NOT_EMPTY ? zend_is_true(value) : Z_TYPE_P(value) != IS_NULL;
	if (value == &rv) {
		zval_ptr_dtor(&rv);
	}
	return has;
}

/* var_dump() and print_r() show the native record, read field by field. */
static HashTable *phpfc_record_debug_info(zend_object *obj, int *is_temp)
{
	zend_property_info *info;
	HashTable *fields;

	if (phpfc_handle_from(obj)->ptr == NULL) {
		*is_temp = 0;
		return zend_std_get_properties(obj);
	}
	*is_temp = 1;
	fields = zend_new_array(zend_hash_num_elements(&obj->ce->properties_info));
	ZEND_HASH_MAP_FOREACH_PTR(&obj->ce->properties_info, info) {
		zval rv, copy, *value;

		if (info->flags & ZEND_ACC_STATIC) {
			continue;
		}
		value = obj->handlers->read_property(obj, info->name, BP_VAR_IS, NULL, &rv);
		ZVAL_COPY(&copy, value);
		if (value == &rv) {
			zval_ptr_dtor(&rv);
		}
		zend_hash_update(fields, info->name, &copy);
	} ZEND_HASH_FOREACH_END();

	return fields;
}

/* The GC sees the children a handle keeps alive. */
static HashTable *phpfc_get_gc(zend_object *obj, zval **table, int *n)
{
	zend_get_gc_buffer *buffer = zend_get_gc_buffer_create();
	zval *props_table;
	int props_count;
	HashTable *props = zend_std_get_gc(obj, &props_table, &props_count);

	for (int i = 0; i < props_count; i++) {
		zend_get_gc_buffer_add_zval(buffer, &props_table[i]);
	}
	zend_get_gc_buffer_add_zval(buffer, &phpfc_handle_from(obj)->children);
	zend_get_gc_buffer_use(buffer, table, n);

	return props;
}

void phpfc_handle_setup_in(zend_object_handlers *h, zend_class_entry *ce, zend_object_read_property_t read)
{
	memcpy(h, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
	h->offset = XtOffsetOf(phpfc_handle, std);
	h->free_obj = phpfc_free_object;
	h->clone_obj = NULL;
	h->get_gc = phpfc_get_gc;
	if (read != NULL) {
		h->read_property = read;
		h->has_property = phpfc_has_record;
		h->get_debug_info = phpfc_record_debug_info;
	}
	ce->create_object = phpfc_create_object;
	ce->default_object_handlers = h;
	ce->ce_flags |= ZEND_ACC_NOT_SERIALIZABLE | ZEND_ACC_FINAL;
}

/* Drops the children whose native object was destroyed, so a long-lived parent does not grow. */
static void phpfc_prune_children(phpfc_handle *owner)
{
	zend_ulong index;
	zval *child;

	ZEND_HASH_FOREACH_NUM_KEY_VAL(Z_ARRVAL(owner->children), index, child) {
		if (phpfc_handle_from(Z_OBJ_P(child))->ptr == NULL) {
			zend_hash_index_del(Z_ARRVAL(owner->children), index);
		}
	} ZEND_HASH_FOREACH_END();
}

void phpfc_box(zval *rv, void *ptr, zend_class_entry *ce, zend_object *parent)
{
	phpfc_box_key key = { ptr, ce };
	zend_object *existing;

	if (ptr == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	existing = zend_hash_str_find_ptr(&PHPFC_G(boxes), (const char *) &key, sizeof(key));
	if (existing != NULL) {
		ZVAL_OBJ_COPY(rv, existing);
	} else {
		object_init_ex(rv, ce);
		phpfc_handle_from(Z_OBJ_P(rv))->ptr = ptr;
		zend_hash_str_update_ptr(&PHPFC_G(boxes), (const char *) &key, sizeof(key), Z_OBJ_P(rv));
	}

	if (parent != NULL) {
		phpfc_handle *owner = phpfc_handle_from(parent);
		zval child;

		if (Z_TYPE(owner->children) != IS_ARRAY) {
			array_init(&owner->children);
		}
		/* Keyed by the child's object handle, so a parent owns a child once however often it boxes it. */
		if (zend_hash_index_find(Z_ARRVAL(owner->children), Z_OBJ_P(rv)->handle) == NULL) {
			phpfc_prune_children(owner);
			ZVAL_OBJ_COPY(&child, Z_OBJ_P(rv));
			zend_hash_index_add_new(Z_ARRVAL(owner->children), Z_OBJ_P(rv)->handle, &child);
			phpfc_handle_from(Z_OBJ_P(rv))->owners++;
		}
	}
}

void phpfc_box_owned(zval *rv, void *ptr, zend_class_entry *ce)
{
	phpfc_box(rv, ptr, ce, NULL);
	if (Z_TYPE_P(rv) == IS_OBJECT) {
		phpfc_handle_from(Z_OBJ_P(rv))->refs++;
	}
}

void phpfc_referenced(zend_object *obj)
{
	phpfc_handle_from(obj)->refs++;
}

void phpfc_adopt(zend_object *child, zend_object *parent)
{
	phpfc_handle *intern = phpfc_handle_from(child);
	zval boxed;

	phpfc_box(&boxed, intern->ptr, child->ce, parent);
	zval_ptr_dtor(&boxed);
	if (intern->refs > 0) {
		intern->refs--;
	}
}

void phpfc_destroyed(zend_object *obj)
{
	phpfc_handle *intern = phpfc_handle_from(obj);

	if (intern->refs > 1) {
		intern->refs--;
		return;
	}
	/* PHP's last reference went, and a parent still holds the native object: a pattern's charset that PHP
	 * had copied. A destroy call on a handle PHP held no reference to is the caller's own, and releases it. */
	if (intern->refs == 1 && intern->owners > 0) {
		intern->refs = 0;
		return;
	}
	phpfc_release(obj);
}

void *phpfc_handle_ptr(zval *zv)
{
	return phpfc_handle_from(Z_OBJ_P(zv))->ptr;
}

void *phpfc_live(zval *zv, uint32_t arg_num)
{
	void *ptr = phpfc_handle_ptr_or_null(zv);

	if (!PHPFC_PROBE_OFF("fontconfig-null-handle") && ptr == NULL) {
		zend_argument_value_error(arg_num, zv == NULL ? "is null, which this call dereferences" : "holds NULL: it was destroyed, or made from address 0"); /* binding:fontconfig-null-handle */
	}
	return ptr;
}

void *phpfc_ft_face_ptr(zval *face)
{
	zval address;
	void *ptr;

	if (face == NULL) {
		return NULL;
	}
	zend_call_method_with_0_params(Z_OBJ_P(face), Z_OBJCE_P(face), NULL, "pointer", &address);
	ptr = Z_TYPE(address) == IS_LONG ? (void *) (uintptr_t) Z_LVAL(address) : NULL;
	zval_ptr_dtor(&address);

	return ptr;
}

void *phpfc_live_ft_face(zval *face, uint32_t arg_num)
{
	void *ptr = phpfc_ft_face_ptr(face);

	if (!PHPFC_PROBE_OFF("fontconfig-ft-face-null") && ptr == NULL) {
		zend_argument_value_error(arg_num, "holds NULL: it was released, or made from address 0"); /* binding:fontconfig-ft-face-null */
	}
	return ptr;
}

void phpfc_ft_face_box(zval *rv, void *face)
{
	zval address;

	if (face == NULL || phpfc_ce_FT_Face == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	ZVAL_LONG(&address, (zend_long) (uintptr_t) face);
	zend_call_method_with_1_params(NULL, phpfc_ce_FT_Face, NULL, "frompointer", rv, &address);
}

FcFontSet **phpfc_font_sets(HashTable *sets, zend_long nsets, uint32_t arg_num)
{
	uint32_t count = zend_hash_num_elements(sets), i = 0;
	FcFontSet **out;
	zval *set;

	ZEND_HASH_FOREACH_VAL(sets, set) {
		if (Z_TYPE_P(set) != IS_OBJECT || Z_OBJCE_P(set) != phpfc_ce_FcFontSet) {
			zend_argument_type_error(arg_num, "must hold only FcFontSet, %s given", zend_zval_value_name(set));
			return NULL;
		}
	} ZEND_HASH_FOREACH_END();
	if (!PHPFC_PROBE_OFF("fontconfig-nsets") && nsets > (zend_long) count) {
		zend_argument_value_error(arg_num + 1, "is past the end of $sets, which holds %u", count); /* binding:fontconfig-nsets */
		return NULL;
	}
	/* An empty array is still an array: fontconfig gets an address with no sets at it, never NULL. */
	out = safe_emalloc(count > 0 ? count : 1, sizeof(FcFontSet *), 0);
	ZEND_HASH_FOREACH_VAL(sets, set) {
		out[i++] = phpfc_handle_ptr(set);
	} ZEND_HASH_FOREACH_END();

	return out;
}

static zval *phpfc_prop(zval *obj, const char *name, size_t len, zval *rv)
{
	return zend_read_property(Z_OBJCE_P(obj), Z_OBJ_P(obj), name, len, true, rv);
}

void phpfc_matrix_in(zval *zv, FcMatrix *out)
{
	zval rv;

	out->xx = zval_get_double(phpfc_prop(zv, ZEND_STRL("xx"), &rv));
	out->xy = zval_get_double(phpfc_prop(zv, ZEND_STRL("xy"), &rv));
	out->yx = zval_get_double(phpfc_prop(zv, ZEND_STRL("yx"), &rv));
	out->yy = zval_get_double(phpfc_prop(zv, ZEND_STRL("yy"), &rv));
}

void phpfc_matrix_write(zval *zv, const FcMatrix *m)
{
	zend_update_property_double(phpfc_ce_FcMatrix, Z_OBJ_P(zv), ZEND_STRL("xx"), m->xx);
	zend_update_property_double(phpfc_ce_FcMatrix, Z_OBJ_P(zv), ZEND_STRL("xy"), m->xy);
	zend_update_property_double(phpfc_ce_FcMatrix, Z_OBJ_P(zv), ZEND_STRL("yx"), m->yx);
	zend_update_property_double(phpfc_ce_FcMatrix, Z_OBJ_P(zv), ZEND_STRL("yy"), m->yy);
}

void phpfc_matrix_out(zval *rv, const FcMatrix *m)
{
	if (m == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	object_init_ex(rv, phpfc_ce_FcMatrix);
	phpfc_matrix_write(rv, m);
}

/* The native object a member of FcValue's u holds, into out: NULL for a PHP null. False when u holds anything
 * but null or an instance of ce. */
static bool phpfc_value_member(zval *u, zend_class_entry *ce, void **out)
{
	if (Z_TYPE_P(u) == IS_NULL) {
		*out = NULL;
		return true;
	}
	if (ce == NULL || Z_TYPE_P(u) != IS_OBJECT || !instanceof_function(Z_OBJCE_P(u), ce)) {
		return false;
	}
	*out = ce == phpfc_ce_FT_Face ? phpfc_ft_face_ptr(u) : phpfc_handle_ptr(u);
	return true;
}

bool phpfc_value_in(zval *zv, uint32_t arg_num, FcValue *out, FcMatrix *matrix, uint32_t refuse, bool owned)
{
	zval rv_type, rv_u, *u;
	void *member = NULL;
	const char *expected = NULL;
	bool pointer = true;

	memset(out, 0, sizeof(*out));
	out->type = (FcType) zval_get_long(phpfc_prop(zv, ZEND_STRL("type"), &rv_type));
	u = phpfc_prop(zv, ZEND_STRL("u"), &rv_u);
	ZVAL_DEREF(u);

	switch (out->type) {
	case FcTypeInteger:
		pointer = false;
		if (Z_TYPE_P(u) != IS_LONG) {
			expected = "int";
			break;
		}
		out->u.i = (int) Z_LVAL_P(u);
		break;
	case FcTypeDouble:
		pointer = false;
		if (Z_TYPE_P(u) != IS_DOUBLE && Z_TYPE_P(u) != IS_LONG) {
			expected = "float";
			break;
		}
		out->u.d = zval_get_double(u);
		break;
	case FcTypeBool:
		pointer = false;
		if (Z_TYPE_P(u) != IS_TRUE && Z_TYPE_P(u) != IS_FALSE) {
			expected = "bool";
			break;
		}
		out->u.b = Z_TYPE_P(u) == IS_TRUE ? FcTrue : FcFalse;
		break;
	case FcTypeString:
		if (Z_TYPE_P(u) != IS_STRING && Z_TYPE_P(u) != IS_NULL) {
			expected = "string or null";
			break;
		}
		member = Z_TYPE_P(u) == IS_STRING ? Z_STRVAL_P(u) : NULL;
		break;
	case FcTypeMatrix:
		if (!phpfc_value_member(u, phpfc_ce_FcMatrix, &member)) {
			expected = "FcMatrix or null";
		} else if (Z_TYPE_P(u) == IS_OBJECT) {
			phpfc_matrix_in(u, matrix);
			member = matrix;
		}
		break;
	case FcTypeCharSet:
		expected = phpfc_value_member(u, phpfc_ce_FcCharSet, &member) ? NULL : "FcCharSet or null";
		break;
	case FcTypeLangSet:
		expected = phpfc_value_member(u, phpfc_ce_FcLangSet, &member) ? NULL : "FcLangSet or null";
		break;
	case FcTypeRange:
		expected = phpfc_value_member(u, phpfc_ce_FcRange, &member) ? NULL : "FcRange or null";
		break;
	case FcTypeFTFace:
		expected = phpfc_value_member(u, phpfc_ce_FT_Face, &member) ? NULL : "FT_Face or null";
		break;
	default:
		pointer = false;
		break;
	}

	if (expected != NULL) {
		zend_argument_type_error(arg_num, "must hold %s in u for its type, %s given", expected, zend_zval_value_name(u));
		return false;
	}
	if (!PHPFC_PROBE_OFF("fontconfig-value-null") && pointer && member == NULL && out->type >= 0 && (refuse & PHPFC_TYPE(out->type))) {
		zend_argument_value_error(arg_num, "holds NULL in u, which this call dereferences for its type"); /* binding:fontconfig-value-null */
		return false;
	}

	switch (out->type) {
	case FcTypeString:
		out->u.s = member != NULL && owned ? FcStrCopy(member) : member;
		break;
	case FcTypeMatrix:
		out->u.m = member != NULL && owned ? FcMatrixCopy(member) : member;
		break;
	case FcTypeCharSet:
		out->u.c = member;
		break;
	case FcTypeLangSet:
		out->u.l = member;
		break;
	case FcTypeRange:
		out->u.r = member;
		break;
	case FcTypeFTFace:
		out->u.f = member;
		break;
	default:
		break;
	}
	return true;
}

void phpfc_value_out(zval *rv, const FcValue *v, zend_object *parent, bool owned)
{
	zval u;

	switch (v->type) {
	case FcTypeInteger:
		ZVAL_LONG(&u, v->u.i);
		break;
	case FcTypeDouble:
		ZVAL_DOUBLE(&u, v->u.d);
		break;
	case FcTypeBool:
		ZVAL_BOOL(&u, v->u.b != FcFalse);
		break;
	case FcTypeString:
		if (owned) {
			phpfc_owned_string(&u, (FcChar8 *) v->u.s);
		} else if (v->u.s != NULL) {
			ZVAL_STRING(&u, (const char *) v->u.s);
		} else {
			ZVAL_NULL(&u);
		}
		break;
	case FcTypeMatrix:
		phpfc_matrix_out(&u, v->u.m);
		if (owned && v->u.m != NULL) {
			free((void *) v->u.m);
		}
		break;
	case FcTypeCharSet:
		if (owned) {
			phpfc_box_owned(&u, (void *) v->u.c, phpfc_ce_FcCharSet);
		} else {
			phpfc_box(&u, (void *) v->u.c, phpfc_ce_FcCharSet, parent);
		}
		break;
	case FcTypeLangSet:
		if (owned) {
			phpfc_box_owned(&u, (void *) v->u.l, phpfc_ce_FcLangSet);
		} else {
			phpfc_box(&u, (void *) v->u.l, phpfc_ce_FcLangSet, parent);
		}
		break;
	case FcTypeRange:
		if (owned) {
			phpfc_box_owned(&u, (void *) v->u.r, phpfc_ce_FcRange);
		} else {
			phpfc_box(&u, (void *) v->u.r, phpfc_ce_FcRange, parent);
		}
		break;
	case FcTypeFTFace:
		phpfc_ft_face_box(&u, v->u.f);
		break;
	default:
		ZVAL_NULL(&u);
		break;
	}

	object_init_ex(rv, phpfc_ce_FcValue);
	zend_update_property_long(phpfc_ce_FcValue, Z_OBJ_P(rv), ZEND_STRL("type"), v->type);
	zend_update_property(phpfc_ce_FcValue, Z_OBJ_P(rv), ZEND_STRL("u"), &u);
	zval_ptr_dtor(&u);
}

void *phpfc_records_in(HashTable *records, zend_class_entry *ce, uint32_t arg_num, int *count)
{
	uint32_t n = zend_hash_num_elements(records), i = 0;
	size_t size = ce == phpfc_ce_FcObjectType ? sizeof(FcObjectType) : sizeof(FcConstant);
	char *out;
	zval *record;

	ZEND_HASH_FOREACH_VAL(records, record) {
		if (Z_TYPE_P(record) != IS_OBJECT || Z_OBJCE_P(record) != ce) {
			zend_argument_type_error(arg_num, "must hold only %s, %s given", ZSTR_VAL(ce->name), zend_zval_value_name(record));
			return NULL;
		}
	} ZEND_HASH_FOREACH_END();

	out = safe_emalloc(n > 0 ? n : 1, size, 0);
	ZEND_HASH_FOREACH_VAL(records, record) {
		zval rv, *field;

		if (ce == phpfc_ce_FcObjectType) {
			FcObjectType *t = (FcObjectType *) out + i;

			field = phpfc_prop(record, ZEND_STRL("object"), &rv);
			t->object = Z_TYPE_P(field) == IS_STRING ? Z_STRVAL_P(field) : NULL;
			t->type = (FcType) zval_get_long(phpfc_prop(record, ZEND_STRL("type"), &rv));
		} else {
			FcConstant *c = (FcConstant *) out + i;

			field = phpfc_prop(record, ZEND_STRL("name"), &rv);
			c->name = Z_TYPE_P(field) == IS_STRING ? (const FcChar8 *) Z_STRVAL_P(field) : NULL;
			field = phpfc_prop(record, ZEND_STRL("object"), &rv);
			c->object = Z_TYPE_P(field) == IS_STRING ? Z_STRVAL_P(field) : NULL;
			c->value = (int) zval_get_long(phpfc_prop(record, ZEND_STRL("value"), &rv));
		}
		i++;
	} ZEND_HASH_FOREACH_END();

	*count = (int) n;
	return out;
}

static void phpfc_update_string_or_null(zend_class_entry *ce, zval *obj, const char *name, size_t len, const char *value)
{
	if (value != NULL) {
		zend_update_property_string(ce, Z_OBJ_P(obj), name, len, value);
	} else {
		zend_update_property_null(ce, Z_OBJ_P(obj), name, len);
	}
}

void phpfc_object_type_out(zval *rv, const FcObjectType *t)
{
	if (t == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	object_init_ex(rv, phpfc_ce_FcObjectType);
	phpfc_update_string_or_null(phpfc_ce_FcObjectType, rv, ZEND_STRL("object"), t->object);
	zend_update_property_long(phpfc_ce_FcObjectType, Z_OBJ_P(rv), ZEND_STRL("type"), t->type);
}

void phpfc_constant_out(zval *rv, const FcConstant *c)
{
	if (c == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	object_init_ex(rv, phpfc_ce_FcConstant);
	phpfc_update_string_or_null(phpfc_ce_FcConstant, rv, ZEND_STRL("name"), (const char *) c->name);
	phpfc_update_string_or_null(phpfc_ce_FcConstant, rv, ZEND_STRL("object"), c->object);
	zend_update_property_long(phpfc_ce_FcConstant, Z_OBJ_P(rv), ZEND_STRL("value"), c->value);
}

void phpfc_owned_string(zval *rv, FcChar8 *s)
{
	if (s == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	ZVAL_STRING(rv, (const char *) s);
	FcStrFree(s);
}

bool phpfc_utf_length(zend_string *s, zend_long len, uint32_t arg_num)
{
	if (!PHPFC_PROBE_OFF("fontconfig-utf-length") && len > (zend_long) ZSTR_LEN(s)) {
		zend_argument_value_error(arg_num, "is past the end of the string, which holds %zu bytes", ZSTR_LEN(s)); /* binding:fontconfig-utf-length */
		return false;
	}
	return true;
}

static const char *const phpfc_iter_fields[] = { "dummy1", "dummy2", "dummy3" };

void phpfc_iter_in(zval *zv, void **fields, int n)
{
	for (int i = 0; i < n; i++) {
		zval rv;

		fields[i] = (void *) (uintptr_t) zval_get_long(phpfc_prop(zv, phpfc_iter_fields[i], strlen(phpfc_iter_fields[i]), &rv));
	}
}

void phpfc_iter_write(zval *zv, void *const *fields, int n)
{
	for (int i = 0; i < n; i++) {
		zend_update_property_long(Z_OBJCE_P(zv), Z_OBJ_P(zv), phpfc_iter_fields[i], strlen(phpfc_iter_fields[i]), (zend_long) (uintptr_t) fields[i]);
	}
}

void phpfc_release(zend_object *obj)
{
	phpfc_handle *intern = phpfc_handle_from(obj);
	zval children, *child;

	phpfc_forget(intern);
	intern->ptr = NULL;
	intern->refs = 0;
	ZVAL_COPY_VALUE(&children, &intern->children);
	ZVAL_UNDEF(&intern->children);
	if (Z_TYPE(children) == IS_ARRAY) {
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL(children), child) {
			phpfc_handle *owned = phpfc_handle_from(Z_OBJ_P(child));

			/* A child PHP still holds a reference to outlives its parent: a copied charset. */
			if (owned->owners > 0 && --owned->owners == 0 && owned->refs == 0) {
				phpfc_release(Z_OBJ_P(child));
			}
		} ZEND_HASH_FOREACH_END();
	}
	zval_ptr_dtor(&children);
}

#ifdef PHPFC_PROBES
bool phpfc_probe_off(const char *id)
{
	const char *off = getenv("PHPFC_PROBE_OFF");

	return off != NULL && strcmp(off, id) == 0;
}
#endif
