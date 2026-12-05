#include "runtime.h"
#include "../stubs/FcPattern_arginfo.h"

zend_class_entry *phpfc_ce_FcPattern;
zend_class_entry *phpfc_ce_FcCharSet;
zend_class_entry *phpfc_ce_FcLangSet;
zend_class_entry *phpfc_ce_FcRange;
zend_class_entry *phpfc_ce_FcValue;
zend_class_entry *phpfc_ce_FcMatrix;
zend_class_entry *phpfc_ce_FcPatternIter;
zend_class_entry *phpfc_ce_FcObjectType;
zend_class_entry *phpfc_ce_FcConstant;

PHPFC_HANDLE_METHODS(FcPattern)
PHPFC_HANDLE_METHODS(FcCharSet)
PHPFC_HANDLE_METHODS(FcLangSet)
PHPFC_HANDLE_METHODS(FcRange)

static void phpfc_pattern_iter_in(zval *iter, FcPatternIter *out)
{
	void *fields[2];

	phpfc_iter_in(iter, fields, 2);
	memcpy(out, fields, sizeof(*out));
}

static void phpfc_pattern_iter_write(zval *iter, const FcPatternIter *it)
{
	void *fields[2];

	memcpy(fields, it, sizeof(fields));
	phpfc_iter_write(iter, fields, 2);
}

/* An array of the FC_CHARSET_MAP_SIZE words of a charset page. */
static void phpfc_charset_map(zval *rv, const FcChar32 *map)
{
	array_init_size(rv, FC_CHARSET_MAP_SIZE);
	for (int i = 0; i < FC_CHARSET_MAP_SIZE; i++) {
		add_next_index_long(rv, map[i]);
	}
}

ZEND_FUNCTION(FcNameParse)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcNameParse((const FcChar8 *) ZSTR_VAL(name)), phpfc_ce_FcPattern);
}

ZEND_FUNCTION(FcNameUnparse)
{
	zval *pat;
	FcPattern *p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(pat, phpfc_ce_FcPattern)
	ZEND_PARSE_PARAMETERS_END();

	p = phpfc_live(pat, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpfc_owned_string(return_value, FcNameUnparse(p));
}

ZEND_FUNCTION(FcNameRegisterObjectTypes)
{
	zval *types;
	zend_long ntype;
	FcObjectType *native;
	int count;
	FcBool registered;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ARRAY(types)
		Z_PARAM_LONG(ntype)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_records_in(Z_ARRVAL_P(types), phpfc_ce_FcObjectType, 1, &count);
	if (native == NULL) {
		RETURN_THROWS();
	}
	registered = FcNameRegisterObjectTypes(native, (int) ntype);
	efree(native);
	RETURN_BOOL(registered);
}

ZEND_FUNCTION(FcNameUnregisterObjectTypes)
{
	zval *types;
	zend_long ntype;
	FcObjectType *native;
	int count;
	FcBool unregistered;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ARRAY(types)
		Z_PARAM_LONG(ntype)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_records_in(Z_ARRVAL_P(types), phpfc_ce_FcObjectType, 1, &count);
	if (native == NULL) {
		RETURN_THROWS();
	}
	unregistered = FcNameUnregisterObjectTypes(native, (int) ntype);
	efree(native);
	RETURN_BOOL(unregistered);
}

ZEND_FUNCTION(FcNameGetObjectType)
{
	zend_string *object;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(object)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_object_type_out(return_value, FcNameGetObjectType(ZSTR_VAL(object)));
}

ZEND_FUNCTION(FcNameRegisterConstants)
{
	zval *consts;
	zend_long nconsts;
	FcConstant *native;
	int count;
	FcBool registered;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ARRAY(consts)
		Z_PARAM_LONG(nconsts)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_records_in(Z_ARRVAL_P(consts), phpfc_ce_FcConstant, 1, &count);
	if (native == NULL) {
		RETURN_THROWS();
	}
	registered = FcNameRegisterConstants(native, (int) nconsts);
	efree(native);
	RETURN_BOOL(registered);
}

ZEND_FUNCTION(FcNameUnregisterConstants)
{
	zval *consts;
	zend_long nconsts;
	FcConstant *native;
	int count;
	FcBool unregistered;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ARRAY(consts)
		Z_PARAM_LONG(nconsts)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_records_in(Z_ARRVAL_P(consts), phpfc_ce_FcConstant, 1, &count);
	if (native == NULL) {
		RETURN_THROWS();
	}
	unregistered = FcNameUnregisterConstants(native, (int) nconsts);
	efree(native);
	RETURN_BOOL(unregistered);
}

ZEND_FUNCTION(FcNameGetConstant)
{
	zend_string *string;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(string)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_constant_out(return_value, FcNameGetConstant((const FcChar8 *) ZSTR_VAL(string)));
}

ZEND_FUNCTION(FcNameGetConstantFor)
{
	zend_string *string, *object;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(string)
		Z_PARAM_PATH_STR(object)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_constant_out(return_value, FcNameGetConstantFor((const FcChar8 *) ZSTR_VAL(string), ZSTR_VAL(object)));
}

ZEND_FUNCTION(FcNameConstant)
{
	zend_string *string;
	zval *result;
	int value = 0;
	FcBool found;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(string)
		Z_PARAM_ZVAL(result)
	ZEND_PARSE_PARAMETERS_END();

	found = FcNameConstant((const FcChar8 *) ZSTR_VAL(string), &value);
	if (found) {
		ZEND_TRY_ASSIGN_REF_LONG(result, value);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(result);
	}
	RETURN_BOOL(found);
}

ZEND_FUNCTION(FcPatternCreate)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpfc_box_owned(return_value, FcPatternCreate(), phpfc_ce_FcPattern);
}

ZEND_FUNCTION(FcPatternDuplicate)
{
	zval *p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcPatternDuplicate(phpfc_handle_ptr(p)), phpfc_ce_FcPattern);
}

ZEND_FUNCTION(FcPatternReference)
{
	zval *p;
	FcPattern *pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	FcPatternReference(pattern);
	phpfc_referenced(Z_OBJ_P(p));
}

ZEND_FUNCTION(FcPatternFilter)
{
	zval *p, *os;
	FcPattern *pattern;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(os, phpfc_ce_FcObjectSet)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpfc_box_owned(return_value, FcPatternFilter(pattern, phpfc_handle_ptr_or_null(os)), phpfc_ce_FcPattern);
}

ZEND_FUNCTION(FcPatternDestroy)
{
	zval *p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
	ZEND_PARSE_PARAMETERS_END();

	FcPatternDestroy(phpfc_handle_ptr(p));
	phpfc_destroyed(Z_OBJ_P(p));
}

ZEND_FUNCTION(FcPatternEqual)
{
	zval *pa, *pb;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(pa, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS(pb, phpfc_ce_FcPattern)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcPatternEqual(phpfc_handle_ptr(pa), phpfc_handle_ptr(pb)));
}

ZEND_FUNCTION(FcPatternEqualSubset)
{
	zval *pa, *pb, *os;
	FcPattern *a, *b;
	FcObjectSet *set;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(pa, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS(pb, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS(os, phpfc_ce_FcObjectSet)
	ZEND_PARSE_PARAMETERS_END();

	a = phpfc_live(pa, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	b = phpfc_live(pb, 2);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	set = phpfc_live(os, 3);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcPatternEqualSubset(a, b, set));
}

ZEND_FUNCTION(FcPatternHash)
{
	zval *p;
	FcPattern *pattern;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(FcPatternHash(pattern));
}

ZEND_FUNCTION(FcPatternPrint)
{
	zval *p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
	ZEND_PARSE_PARAMETERS_END();

	FcPatternPrint(phpfc_handle_ptr(p));
}

ZEND_FUNCTION(FcPatternFormat)
{
	zval *pat;
	zend_string *format;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(pat, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(format)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_owned_string(return_value, FcPatternFormat(phpfc_handle_ptr(pat), (const FcChar8 *) ZSTR_VAL(format)));
}

ZEND_FUNCTION(FcPatternAdd)
{
	zval *p, *value;
	zend_string *object;
	bool append;
	FcPattern *pattern;
	FcValue v;
	FcMatrix m;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_OBJECT_OF_CLASS(value, phpfc_ce_FcValue)
		Z_PARAM_BOOL(append)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	if (!phpfc_value_in(value, 3, &v, &m, PHPFC_TYPE(FcTypeString) | PHPFC_TYPE(FcTypeRange), false)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcPatternAdd(pattern, ZSTR_VAL(object), v, append ? FcTrue : FcFalse));
}

ZEND_FUNCTION(FcPatternAddWeak)
{
	zval *p, *value;
	zend_string *object;
	bool append;
	FcPattern *pattern;
	FcValue v;
	FcMatrix m;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_OBJECT_OF_CLASS(value, phpfc_ce_FcValue)
		Z_PARAM_BOOL(append)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	if (!phpfc_value_in(value, 3, &v, &m, PHPFC_TYPE(FcTypeString) | PHPFC_TYPE(FcTypeRange), false)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcPatternAddWeak(pattern, ZSTR_VAL(object), v, append ? FcTrue : FcFalse));
}

ZEND_FUNCTION(FcPatternGet)
{
	zval *p, *v, value;
	zend_string *object;
	zend_long id;
	FcValue native;
	FcResult result;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_LONG(id)
		Z_PARAM_ZVAL(v)
	ZEND_PARSE_PARAMETERS_END();

	result = FcPatternGet(phpfc_handle_ptr(p), ZSTR_VAL(object), (int) id, &native);
	if (result == FcResultMatch) {
		phpfc_value_out(&value, &native, Z_OBJ_P(p), false);
		ZEND_TRY_ASSIGN_REF_TMP(v, &value);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(v);
	}
	RETURN_LONG(result);
}

ZEND_FUNCTION(FcPatternGetWithBinding)
{
	zval *p, *v, *b, value;
	zend_string *object;
	zend_long id;
	FcValue native;
	FcValueBinding binding = FcValueBindingWeak;
	FcResult result;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_LONG(id)
		Z_PARAM_ZVAL(v)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();

	result = FcPatternGetWithBinding(phpfc_handle_ptr(p), ZSTR_VAL(object), (int) id, &native, &binding);
	if (result == FcResultMatch) {
		phpfc_value_out(&value, &native, Z_OBJ_P(p), false);
		ZEND_TRY_ASSIGN_REF_TMP(v, &value);
		ZEND_TRY_ASSIGN_REF_LONG(b, binding);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(v);
		ZEND_TRY_ASSIGN_REF_NULL(b);
	}
	RETURN_LONG(result);
}

ZEND_FUNCTION(FcPatternIterStart)
{
	zval *pat, *iter;
	FcPatternIter it;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(pat, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS(iter, phpfc_ce_FcPatternIter)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_pattern_iter_in(iter, &it);
	FcPatternIterStart(phpfc_handle_ptr(pat), &it);
	phpfc_pattern_iter_write(iter, &it);
}

ZEND_FUNCTION(FcPatternIterNext)
{
	zval *pat, *iter;
	FcPatternIter it;
	FcBool more;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(pat, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS(iter, phpfc_ce_FcPatternIter)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_pattern_iter_in(iter, &it);
	more = FcPatternIterNext(phpfc_handle_ptr(pat), &it);
	phpfc_pattern_iter_write(iter, &it);
	RETURN_BOOL(more);
}

ZEND_FUNCTION(FcPatternIterEqual)
{
	zval *p1, *i1, *p2, *i2;
	FcPatternIter it1, it2;
	FcBool equal;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(p1, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS(i1, phpfc_ce_FcPatternIter)
		Z_PARAM_OBJECT_OF_CLASS(p2, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS(i2, phpfc_ce_FcPatternIter)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_pattern_iter_in(i1, &it1);
	phpfc_pattern_iter_in(i2, &it2);
	equal = FcPatternIterEqual(phpfc_handle_ptr(p1), &it1, phpfc_handle_ptr(p2), &it2);
	phpfc_pattern_iter_write(i1, &it1);
	phpfc_pattern_iter_write(i2, &it2);
	RETURN_BOOL(equal);
}

ZEND_FUNCTION(FcPatternFindIter)
{
	zval *pat, *iter;
	zend_string *object;
	FcPattern *pattern;
	FcPatternIter it;
	FcBool found;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(pat, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS(iter, phpfc_ce_FcPatternIter)
		Z_PARAM_PATH_STR(object)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(pat, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpfc_pattern_iter_in(iter, &it);
	found = FcPatternFindIter(pattern, &it, ZSTR_VAL(object));
	phpfc_pattern_iter_write(iter, &it);
	RETURN_BOOL(found);
}

ZEND_FUNCTION(FcPatternIterIsValid)
{
	zval *pat, *iter;
	FcPatternIter it;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(pat, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS(iter, phpfc_ce_FcPatternIter)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_pattern_iter_in(iter, &it);
	RETURN_BOOL(FcPatternIterIsValid(phpfc_handle_ptr(pat), &it));
}

ZEND_FUNCTION(FcPatternIterGetObject)
{
	zval *pat, *iter;
	FcPatternIter it;
	const char *object;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(pat, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS(iter, phpfc_ce_FcPatternIter)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_pattern_iter_in(iter, &it);
	object = FcPatternIterGetObject(phpfc_handle_ptr(pat), &it);
	if (object == NULL) {
		RETURN_NULL();
	}
	RETURN_STRING(object);
}

ZEND_FUNCTION(FcPatternIterValueCount)
{
	zval *pat, *iter;
	FcPatternIter it;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(pat, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS(iter, phpfc_ce_FcPatternIter)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_pattern_iter_in(iter, &it);
	RETURN_LONG(FcPatternIterValueCount(phpfc_handle_ptr(pat), &it));
}

ZEND_FUNCTION(FcPatternIterGetValue)
{
	zval *pat, *iter, *v, *b, value;
	zend_long id;
	FcPatternIter it;
	FcValue native;
	FcValueBinding binding = FcValueBindingWeak;
	FcResult result;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(pat, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS(iter, phpfc_ce_FcPatternIter)
		Z_PARAM_LONG(id)
		Z_PARAM_ZVAL(v)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_pattern_iter_in(iter, &it);
	result = FcPatternIterGetValue(phpfc_handle_ptr(pat), &it, (int) id, &native, &binding);
	if (result == FcResultMatch) {
		phpfc_value_out(&value, &native, Z_OBJ_P(pat), false);
		ZEND_TRY_ASSIGN_REF_TMP(v, &value);
		ZEND_TRY_ASSIGN_REF_LONG(b, binding);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(v);
		ZEND_TRY_ASSIGN_REF_NULL(b);
	}
	RETURN_LONG(result);
}

ZEND_FUNCTION(FcPatternDel)
{
	zval *p;
	zend_string *object;
	FcPattern *pattern;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcPatternDel(pattern, ZSTR_VAL(object)));
}

ZEND_FUNCTION(FcPatternRemove)
{
	zval *p;
	zend_string *object;
	zend_long id;
	FcPattern *pattern;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_LONG(id)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcPatternRemove(pattern, ZSTR_VAL(object), (int) id));
}

ZEND_FUNCTION(FcPatternAddInteger)
{
	zval *p;
	zend_string *object;
	zend_long i;
	FcPattern *pattern;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_LONG(i)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcPatternAddInteger(pattern, ZSTR_VAL(object), (int) i));
}

ZEND_FUNCTION(FcPatternAddDouble)
{
	zval *p;
	zend_string *object;
	double d;
	FcPattern *pattern;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_DOUBLE(d)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcPatternAddDouble(pattern, ZSTR_VAL(object), d));
}

ZEND_FUNCTION(FcPatternAddString)
{
	zval *p;
	zend_string *object, *s;
	FcPattern *pattern;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_PATH_STR(s)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcPatternAddString(pattern, ZSTR_VAL(object), (const FcChar8 *) ZSTR_VAL(s)));
}

ZEND_FUNCTION(FcPatternAddMatrix)
{
	zval *p, *s;
	zend_string *object;
	FcPattern *pattern;
	FcMatrix m;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_OBJECT_OF_CLASS(s, phpfc_ce_FcMatrix)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpfc_matrix_in(s, &m);
	RETURN_BOOL(FcPatternAddMatrix(pattern, ZSTR_VAL(object), &m));
}

ZEND_FUNCTION(FcPatternAddCharSet)
{
	zval *p, *c;
	zend_string *object;
	FcPattern *pattern;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_OBJECT_OF_CLASS(c, phpfc_ce_FcCharSet)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcPatternAddCharSet(pattern, ZSTR_VAL(object), phpfc_handle_ptr(c)));
}

ZEND_FUNCTION(FcPatternAddBool)
{
	zval *p;
	zend_string *object;
	bool b;
	FcPattern *pattern;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_BOOL(b)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcPatternAddBool(pattern, ZSTR_VAL(object), b ? FcTrue : FcFalse));
}

ZEND_FUNCTION(FcPatternAddLangSet)
{
	zval *p, *ls;
	zend_string *object;
	FcPattern *pattern;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_OBJECT_OF_CLASS(ls, phpfc_ce_FcLangSet)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcPatternAddLangSet(pattern, ZSTR_VAL(object), phpfc_handle_ptr(ls)));
}

ZEND_FUNCTION(FcPatternAddRange)
{
	zval *p, *r;
	zend_string *object;
	FcPattern *pattern;
	FcRange *range;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_OBJECT_OF_CLASS(r, phpfc_ce_FcRange)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	range = phpfc_live(r, 3);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcPatternAddRange(pattern, ZSTR_VAL(object), range));
}

ZEND_FUNCTION(FcPatternGetString)
{
	zval *p, *s;
	zend_string *object;
	zend_long n;
	FcChar8 *value = NULL;
	FcResult result;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_LONG(n)
		Z_PARAM_ZVAL(s)
	ZEND_PARSE_PARAMETERS_END();

	result = FcPatternGetString(phpfc_handle_ptr(p), ZSTR_VAL(object), (int) n, &value);
	if (result == FcResultMatch) {
		ZEND_TRY_ASSIGN_REF_STRING(s, (const char *) value);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(s);
	}
	RETURN_LONG(result);
}

ZEND_FUNCTION(FcPatternGetInteger)
{
	zval *p, *i;
	zend_string *object;
	zend_long n;
	int value = 0;
	FcResult result;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_LONG(n)
		Z_PARAM_ZVAL(i)
	ZEND_PARSE_PARAMETERS_END();

	result = FcPatternGetInteger(phpfc_handle_ptr(p), ZSTR_VAL(object), (int) n, &value);
	if (result == FcResultMatch) {
		ZEND_TRY_ASSIGN_REF_LONG(i, value);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(i);
	}
	RETURN_LONG(result);
}

ZEND_FUNCTION(FcPatternGetDouble)
{
	zval *p, *d;
	zend_string *object;
	zend_long n;
	double value = 0;
	FcResult result;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_LONG(n)
		Z_PARAM_ZVAL(d)
	ZEND_PARSE_PARAMETERS_END();

	result = FcPatternGetDouble(phpfc_handle_ptr(p), ZSTR_VAL(object), (int) n, &value);
	if (result == FcResultMatch) {
		ZEND_TRY_ASSIGN_REF_DOUBLE(d, value);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(d);
	}
	RETURN_LONG(result);
}

ZEND_FUNCTION(FcPatternGetBool)
{
	zval *p, *b;
	zend_string *object;
	zend_long n;
	FcBool value = FcFalse;
	FcResult result;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_LONG(n)
		Z_PARAM_ZVAL(b)
	ZEND_PARSE_PARAMETERS_END();

	result = FcPatternGetBool(phpfc_handle_ptr(p), ZSTR_VAL(object), (int) n, &value);
	if (result == FcResultMatch) {
		ZEND_TRY_ASSIGN_REF_BOOL(b, value != FcFalse);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(b);
	}
	RETURN_LONG(result);
}

ZEND_FUNCTION(FcPatternGetCharSet)
{
	zval *p, *c, boxed;
	zend_string *object;
	zend_long n;
	FcCharSet *value = NULL;
	FcResult result;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_LONG(n)
		Z_PARAM_ZVAL(c)
	ZEND_PARSE_PARAMETERS_END();

	result = FcPatternGetCharSet(phpfc_handle_ptr(p), ZSTR_VAL(object), (int) n, &value);
	phpfc_box(&boxed, result == FcResultMatch ? value : NULL, phpfc_ce_FcCharSet, Z_OBJ_P(p));
	ZEND_TRY_ASSIGN_REF_TMP(c, &boxed);
	RETURN_LONG(result);
}

ZEND_FUNCTION(FcPatternGetMatrix)
{
	zval *p, *s, copied;
	zend_string *object;
	zend_long n;
	FcMatrix *value = NULL;
	FcResult result;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_LONG(n)
		Z_PARAM_ZVAL(s)
	ZEND_PARSE_PARAMETERS_END();

	result = FcPatternGetMatrix(phpfc_handle_ptr(p), ZSTR_VAL(object), (int) n, &value);
	phpfc_matrix_out(&copied, result == FcResultMatch ? value : NULL);
	ZEND_TRY_ASSIGN_REF_TMP(s, &copied);
	RETURN_LONG(result);
}

ZEND_FUNCTION(FcPatternGetLangSet)
{
	zval *p, *ls, boxed;
	zend_string *object;
	zend_long n;
	FcLangSet *value = NULL;
	FcResult result;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_LONG(n)
		Z_PARAM_ZVAL(ls)
	ZEND_PARSE_PARAMETERS_END();

	result = FcPatternGetLangSet(phpfc_handle_ptr(p), ZSTR_VAL(object), (int) n, &value);
	phpfc_box(&boxed, result == FcResultMatch ? value : NULL, phpfc_ce_FcLangSet, Z_OBJ_P(p));
	ZEND_TRY_ASSIGN_REF_TMP(ls, &boxed);
	RETURN_LONG(result);
}

ZEND_FUNCTION(FcPatternGetRange)
{
	zval *p, *r, boxed;
	zend_string *object;
	zend_long id;
	FcRange *value = NULL;
	FcResult result;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_LONG(id)
		Z_PARAM_ZVAL(r)
	ZEND_PARSE_PARAMETERS_END();

	result = FcPatternGetRange(phpfc_handle_ptr(p), ZSTR_VAL(object), (int) id, &value);
	phpfc_box(&boxed, result == FcResultMatch ? value : NULL, phpfc_ce_FcRange, Z_OBJ_P(p));
	ZEND_TRY_ASSIGN_REF_TMP(r, &boxed);
	RETURN_LONG(result);
}

ZEND_FUNCTION(FcValueDestroy)
{
	zval *v, rv, *u;
	FcValue native;
	FcMatrix m;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(v, phpfc_ce_FcValue)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpfc_value_in(v, 1, &native, &m, 0, true)) {
		RETURN_THROWS();
	}
	FcValueDestroy(native);
	if (native.type == FcTypeCharSet || native.type == FcTypeLangSet || native.type == FcTypeRange) {
		u = zend_read_property(phpfc_ce_FcValue, Z_OBJ_P(v), ZEND_STRL("u"), true, &rv);
		ZVAL_DEREF(u);
		if (Z_TYPE_P(u) == IS_OBJECT) {
			phpfc_destroyed(Z_OBJ_P(u));
		}
	}
}

ZEND_FUNCTION(FcValueEqual)
{
	zval *va, *vb, rv;
	FcValue a, b;
	FcMatrix ma, mb;
	uint32_t refuse;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(va, phpfc_ce_FcValue)
		Z_PARAM_OBJECT_OF_CLASS(vb, phpfc_ce_FcValue)
	ZEND_PARSE_PARAMETERS_END();

	/* FcValueEqual compares the members only when the two types match; a string, langset or range member it
	 * then dereferences. */
	refuse = zval_get_long(zend_read_property(phpfc_ce_FcValue, Z_OBJ_P(va), ZEND_STRL("type"), true, &rv))
			== zval_get_long(zend_read_property(phpfc_ce_FcValue, Z_OBJ_P(vb), ZEND_STRL("type"), true, &rv))
		? PHPFC_TYPE(FcTypeString) | PHPFC_TYPE(FcTypeLangSet) | PHPFC_TYPE(FcTypeRange)
		: 0;
	if (!phpfc_value_in(va, 1, &a, &ma, refuse, false) || !phpfc_value_in(vb, 2, &b, &mb, refuse, false)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcValueEqual(a, b));
}

ZEND_FUNCTION(FcValueSave)
{
	zval *v;
	FcValue native, saved;
	FcMatrix m;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(v, phpfc_ce_FcValue)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpfc_value_in(v, 1, &native, &m, PHPFC_TYPE(FcTypeString) | PHPFC_TYPE(FcTypeRange), false)) {
		RETURN_THROWS();
	}
	saved = FcValueSave(native);
	phpfc_value_out(return_value, &saved, NULL, true);
}

ZEND_FUNCTION(FcValuePrint)
{
	zval *v;
	FcValue native;
	FcMatrix m;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(v, phpfc_ce_FcValue)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpfc_value_in(v, 1, &native, &m,
			PHPFC_TYPE(FcTypeMatrix) | PHPFC_TYPE(FcTypeCharSet) | PHPFC_TYPE(FcTypeLangSet) | PHPFC_TYPE(FcTypeRange), false)) {
		RETURN_THROWS();
	}
	FcValuePrint(native);
}

ZEND_FUNCTION(FcMatrixCopy)
{
	zval *mat;
	FcMatrix m, *copy;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(mat, phpfc_ce_FcMatrix)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_matrix_in(mat, &m);
	copy = FcMatrixCopy(&m);
	phpfc_matrix_out(return_value, copy);
	free(copy);
}

ZEND_FUNCTION(FcMatrixEqual)
{
	zval *mat1, *mat2;
	FcMatrix a, b;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(mat1, phpfc_ce_FcMatrix)
		Z_PARAM_OBJECT_OF_CLASS(mat2, phpfc_ce_FcMatrix)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_matrix_in(mat1, &a);
	phpfc_matrix_in(mat2, &b);
	RETURN_BOOL(FcMatrixEqual(&a, &b));
}

ZEND_FUNCTION(FcMatrixMultiply)
{
	zval *result, *za, *zb;
	FcMatrix r, a, b;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(result, phpfc_ce_FcMatrix)
		Z_PARAM_OBJECT_OF_CLASS(za, phpfc_ce_FcMatrix)
		Z_PARAM_OBJECT_OF_CLASS(zb, phpfc_ce_FcMatrix)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_matrix_in(result, &r);
	phpfc_matrix_in(za, &a);
	phpfc_matrix_in(zb, &b);
	FcMatrixMultiply(&r, &a, &b);
	phpfc_matrix_write(result, &r);
}

ZEND_FUNCTION(FcMatrixRotate)
{
	zval *zm;
	double c, s;
	FcMatrix m;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(zm, phpfc_ce_FcMatrix)
		Z_PARAM_DOUBLE(c)
		Z_PARAM_DOUBLE(s)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_matrix_in(zm, &m);
	FcMatrixRotate(&m, c, s);
	phpfc_matrix_write(zm, &m);
}

ZEND_FUNCTION(FcMatrixScale)
{
	zval *zm;
	double sx, sy;
	FcMatrix m;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(zm, phpfc_ce_FcMatrix)
		Z_PARAM_DOUBLE(sx)
		Z_PARAM_DOUBLE(sy)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_matrix_in(zm, &m);
	FcMatrixScale(&m, sx, sy);
	phpfc_matrix_write(zm, &m);
}

ZEND_FUNCTION(FcMatrixShear)
{
	zval *zm;
	double sh, sv;
	FcMatrix m;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(zm, phpfc_ce_FcMatrix)
		Z_PARAM_DOUBLE(sh)
		Z_PARAM_DOUBLE(sv)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_matrix_in(zm, &m);
	FcMatrixShear(&m, sh, sv);
	phpfc_matrix_write(zm, &m);
}

ZEND_FUNCTION(FcCharSetCreate)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpfc_box_owned(return_value, FcCharSetCreate(), phpfc_ce_FcCharSet);
}

ZEND_FUNCTION(FcCharSetNew)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpfc_box_owned(return_value, FcCharSetNew(), phpfc_ce_FcCharSet);
}

ZEND_FUNCTION(FcCharSetDestroy)
{
	zval *fcs;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(fcs, phpfc_ce_FcCharSet)
	ZEND_PARSE_PARAMETERS_END();

	FcCharSetDestroy(phpfc_handle_ptr(fcs));
	phpfc_destroyed(Z_OBJ_P(fcs));
}

ZEND_FUNCTION(FcCharSetAddChar)
{
	zval *fcs;
	zend_long ucs4;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(fcs, phpfc_ce_FcCharSet)
		Z_PARAM_LONG(ucs4)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcCharSetAddChar(phpfc_handle_ptr(fcs), (FcChar32) ucs4));
}

ZEND_FUNCTION(FcCharSetDelChar)
{
	zval *fcs;
	zend_long ucs4;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(fcs, phpfc_ce_FcCharSet)
		Z_PARAM_LONG(ucs4)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcCharSetDelChar(phpfc_handle_ptr(fcs), (FcChar32) ucs4));
}

ZEND_FUNCTION(FcCharSetCopy)
{
	zval *src;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(src, phpfc_ce_FcCharSet)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcCharSetCopy(phpfc_handle_ptr(src)), phpfc_ce_FcCharSet);
}

ZEND_FUNCTION(FcCharSetEqual)
{
	zval *a, *b;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(a, phpfc_ce_FcCharSet)
		Z_PARAM_OBJECT_OF_CLASS(b, phpfc_ce_FcCharSet)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcCharSetEqual(phpfc_handle_ptr(a), phpfc_handle_ptr(b)));
}

ZEND_FUNCTION(FcCharSetIntersect)
{
	zval *a, *b;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(a, phpfc_ce_FcCharSet)
		Z_PARAM_OBJECT_OF_CLASS(b, phpfc_ce_FcCharSet)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcCharSetIntersect(phpfc_handle_ptr(a), phpfc_handle_ptr(b)), phpfc_ce_FcCharSet);
}

ZEND_FUNCTION(FcCharSetUnion)
{
	zval *a, *b;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(a, phpfc_ce_FcCharSet)
		Z_PARAM_OBJECT_OF_CLASS(b, phpfc_ce_FcCharSet)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcCharSetUnion(phpfc_handle_ptr(a), phpfc_handle_ptr(b)), phpfc_ce_FcCharSet);
}

ZEND_FUNCTION(FcCharSetSubtract)
{
	zval *a, *b;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(a, phpfc_ce_FcCharSet)
		Z_PARAM_OBJECT_OF_CLASS(b, phpfc_ce_FcCharSet)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcCharSetSubtract(phpfc_handle_ptr(a), phpfc_handle_ptr(b)), phpfc_ce_FcCharSet);
}

ZEND_FUNCTION(FcCharSetMerge)
{
	zval *a, *b, *changed;
	FcBool c = FcFalse, merged;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(a, phpfc_ce_FcCharSet)
		Z_PARAM_OBJECT_OF_CLASS(b, phpfc_ce_FcCharSet)
		Z_PARAM_ZVAL(changed)
	ZEND_PARSE_PARAMETERS_END();

	merged = FcCharSetMerge(phpfc_handle_ptr(a), phpfc_handle_ptr(b), &c);
	ZEND_TRY_ASSIGN_REF_BOOL(changed, c != FcFalse);
	RETURN_BOOL(merged);
}

ZEND_FUNCTION(FcCharSetHasChar)
{
	zval *fcs;
	zend_long ucs4;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(fcs, phpfc_ce_FcCharSet)
		Z_PARAM_LONG(ucs4)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcCharSetHasChar(phpfc_handle_ptr(fcs), (FcChar32) ucs4));
}

ZEND_FUNCTION(FcCharSetCount)
{
	zval *a;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(a, phpfc_ce_FcCharSet)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(FcCharSetCount(phpfc_handle_ptr(a)));
}

ZEND_FUNCTION(FcCharSetIntersectCount)
{
	zval *a, *b;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(a, phpfc_ce_FcCharSet)
		Z_PARAM_OBJECT_OF_CLASS(b, phpfc_ce_FcCharSet)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(FcCharSetIntersectCount(phpfc_handle_ptr(a), phpfc_handle_ptr(b)));
}

ZEND_FUNCTION(FcCharSetSubtractCount)
{
	zval *a, *b;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(a, phpfc_ce_FcCharSet)
		Z_PARAM_OBJECT_OF_CLASS(b, phpfc_ce_FcCharSet)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(FcCharSetSubtractCount(phpfc_handle_ptr(a), phpfc_handle_ptr(b)));
}

ZEND_FUNCTION(FcCharSetIsSubset)
{
	zval *a, *b;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(a, phpfc_ce_FcCharSet)
		Z_PARAM_OBJECT_OF_CLASS(b, phpfc_ce_FcCharSet)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcCharSetIsSubset(phpfc_handle_ptr(a), phpfc_handle_ptr(b)));
}

ZEND_FUNCTION(FcCharSetFirstPage)
{
	zval *a, *map, *next, words;
	FcChar32 m[FC_CHARSET_MAP_SIZE] = {0}, n = 0, page;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(a, phpfc_ce_FcCharSet)
		Z_PARAM_ZVAL(map)
		Z_PARAM_ZVAL(next)
	ZEND_PARSE_PARAMETERS_END();

	page = FcCharSetFirstPage(phpfc_handle_ptr(a), m, &n);
	phpfc_charset_map(&words, m);
	ZEND_TRY_ASSIGN_REF_TMP(map, &words);
	ZEND_TRY_ASSIGN_REF_LONG(next, n);
	RETURN_LONG(page);
}

ZEND_FUNCTION(FcCharSetNextPage)
{
	zval *a, *map, *next, words;
	FcChar32 m[FC_CHARSET_MAP_SIZE] = {0}, n, page;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(a, phpfc_ce_FcCharSet)
		Z_PARAM_ZVAL(map)
		Z_PARAM_ZVAL(next)
	ZEND_PARSE_PARAMETERS_END();

	n = (FcChar32) zval_get_long(Z_REFVAL_P(next));
	page = FcCharSetNextPage(phpfc_handle_ptr(a), m, &n);
	phpfc_charset_map(&words, m);
	ZEND_TRY_ASSIGN_REF_TMP(map, &words);
	ZEND_TRY_ASSIGN_REF_LONG(next, n);
	RETURN_LONG(page);
}

ZEND_FUNCTION(FcCharSetCoverage)
{
	zval *a, *result, words;
	zend_long page;
	FcChar32 r[FC_CHARSET_MAP_SIZE] = {0}, next;
	FcCharSet *set;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(a, phpfc_ce_FcCharSet)
		Z_PARAM_LONG(page)
		Z_PARAM_ZVAL(result)
	ZEND_PARSE_PARAMETERS_END();

	set = phpfc_live(a, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	next = FcCharSetCoverage(set, (FcChar32) page, r);
	phpfc_charset_map(&words, r);
	ZEND_TRY_ASSIGN_REF_TMP(result, &words);
	RETURN_LONG(next);
}

ZEND_FUNCTION(FcLangSetCreate)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpfc_box_owned(return_value, FcLangSetCreate(), phpfc_ce_FcLangSet);
}

ZEND_FUNCTION(FcLangSetDestroy)
{
	zval *ls;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(ls, phpfc_ce_FcLangSet)
	ZEND_PARSE_PARAMETERS_END();

	FcLangSetDestroy(phpfc_handle_ptr(ls));
	phpfc_destroyed(Z_OBJ_P(ls));
}

ZEND_FUNCTION(FcLangSetCopy)
{
	zval *ls;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(ls, phpfc_ce_FcLangSet)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcLangSetCopy(phpfc_handle_ptr(ls)), phpfc_ce_FcLangSet);
}

ZEND_FUNCTION(FcLangSetAdd)
{
	zval *ls;
	zend_string *lang;
	FcLangSet *set;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(ls, phpfc_ce_FcLangSet)
		Z_PARAM_PATH_STR(lang)
	ZEND_PARSE_PARAMETERS_END();

	set = phpfc_live(ls, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcLangSetAdd(set, (const FcChar8 *) ZSTR_VAL(lang)));
}

ZEND_FUNCTION(FcLangSetDel)
{
	zval *ls;
	zend_string *lang;
	FcLangSet *set;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(ls, phpfc_ce_FcLangSet)
		Z_PARAM_PATH_STR(lang)
	ZEND_PARSE_PARAMETERS_END();

	set = phpfc_live(ls, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcLangSetDel(set, (const FcChar8 *) ZSTR_VAL(lang)));
}

ZEND_FUNCTION(FcLangSetHasLang)
{
	zval *ls;
	zend_string *lang;
	FcLangSet *set;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(ls, phpfc_ce_FcLangSet)
		Z_PARAM_PATH_STR(lang)
	ZEND_PARSE_PARAMETERS_END();

	set = phpfc_live(ls, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(FcLangSetHasLang(set, (const FcChar8 *) ZSTR_VAL(lang)));
}

ZEND_FUNCTION(FcLangSetCompare)
{
	zval *lsa, *lsb;
	FcLangSet *a, *b;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(lsa, phpfc_ce_FcLangSet)
		Z_PARAM_OBJECT_OF_CLASS(lsb, phpfc_ce_FcLangSet)
	ZEND_PARSE_PARAMETERS_END();

	a = phpfc_live(lsa, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	b = phpfc_live(lsb, 2);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(FcLangSetCompare(a, b));
}

ZEND_FUNCTION(FcLangSetContains)
{
	zval *lsa, *lsb;
	FcLangSet *a, *b;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(lsa, phpfc_ce_FcLangSet)
		Z_PARAM_OBJECT_OF_CLASS(lsb, phpfc_ce_FcLangSet)
	ZEND_PARSE_PARAMETERS_END();

	a = phpfc_live(lsa, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	b = phpfc_live(lsb, 2);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcLangSetContains(a, b));
}

ZEND_FUNCTION(FcLangSetEqual)
{
	zval *lsa, *lsb;
	FcLangSet *a, *b;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(lsa, phpfc_ce_FcLangSet)
		Z_PARAM_OBJECT_OF_CLASS(lsb, phpfc_ce_FcLangSet)
	ZEND_PARSE_PARAMETERS_END();

	a = phpfc_live(lsa, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	b = phpfc_live(lsb, 2);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcLangSetEqual(a, b));
}

ZEND_FUNCTION(FcLangSetHash)
{
	zval *ls;
	FcLangSet *set;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(ls, phpfc_ce_FcLangSet)
	ZEND_PARSE_PARAMETERS_END();

	set = phpfc_live(ls, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(FcLangSetHash(set));
}

ZEND_FUNCTION(FcLangSetGetLangs)
{
	zval *ls;
	FcLangSet *set;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(ls, phpfc_ce_FcLangSet)
	ZEND_PARSE_PARAMETERS_END();

	set = phpfc_live(ls, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpfc_box_owned(return_value, FcLangSetGetLangs(set), phpfc_ce_FcStrSet);
}

ZEND_FUNCTION(FcLangSetUnion)
{
	zval *za, *zb;
	FcLangSet *a, *b;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(za, phpfc_ce_FcLangSet)
		Z_PARAM_OBJECT_OF_CLASS(zb, phpfc_ce_FcLangSet)
	ZEND_PARSE_PARAMETERS_END();

	a = phpfc_live(za, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	b = phpfc_live(zb, 2);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpfc_box_owned(return_value, FcLangSetUnion(a, b), phpfc_ce_FcLangSet);
}

ZEND_FUNCTION(FcLangSetSubtract)
{
	zval *za, *zb;
	FcLangSet *a, *b;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(za, phpfc_ce_FcLangSet)
		Z_PARAM_OBJECT_OF_CLASS(zb, phpfc_ce_FcLangSet)
	ZEND_PARSE_PARAMETERS_END();

	a = phpfc_live(za, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	b = phpfc_live(zb, 2);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpfc_box_owned(return_value, FcLangSetSubtract(a, b), phpfc_ce_FcLangSet);
}

ZEND_FUNCTION(FcLangNormalize)
{
	zend_string *lang;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(lang)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_owned_string(return_value, FcLangNormalize((const FcChar8 *) ZSTR_VAL(lang)));
}

ZEND_FUNCTION(FcLangGetCharSet)
{
	zend_string *lang;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(lang)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box(return_value, (void *) FcLangGetCharSet((const FcChar8 *) ZSTR_VAL(lang)), phpfc_ce_FcCharSet, NULL);
}

ZEND_FUNCTION(FcGetLangs)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpfc_box_owned(return_value, FcGetLangs(), phpfc_ce_FcStrSet);
}

ZEND_FUNCTION(FcGetDefaultLangs)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpfc_box_owned(return_value, FcGetDefaultLangs(), phpfc_ce_FcStrSet);
}

ZEND_FUNCTION(FcRangeCreateDouble)
{
	double begin, end;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_DOUBLE(begin)
		Z_PARAM_DOUBLE(end)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcRangeCreateDouble(begin, end), phpfc_ce_FcRange);
}

ZEND_FUNCTION(FcRangeCreateInteger)
{
	zend_long begin, end;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(begin)
		Z_PARAM_LONG(end)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcRangeCreateInteger((FcChar32) begin, (FcChar32) end), phpfc_ce_FcRange);
}

ZEND_FUNCTION(FcRangeDestroy)
{
	zval *range;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(range, phpfc_ce_FcRange)
	ZEND_PARSE_PARAMETERS_END();

	FcRangeDestroy(phpfc_handle_ptr(range));
	phpfc_destroyed(Z_OBJ_P(range));
}

ZEND_FUNCTION(FcRangeCopy)
{
	zval *r;
	FcRange *range;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(r, phpfc_ce_FcRange)
	ZEND_PARSE_PARAMETERS_END();

	range = phpfc_live(r, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpfc_box_owned(return_value, FcRangeCopy(range), phpfc_ce_FcRange);
}

ZEND_FUNCTION(FcRangeGetDouble)
{
	zval *range, *begin, *end;
	double b = 0, e = 0;
	FcBool found;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(range, phpfc_ce_FcRange)
		Z_PARAM_ZVAL(begin)
		Z_PARAM_ZVAL(end)
	ZEND_PARSE_PARAMETERS_END();

	found = FcRangeGetDouble(phpfc_handle_ptr(range), &b, &e);
	if (found) {
		ZEND_TRY_ASSIGN_REF_DOUBLE(begin, b);
		ZEND_TRY_ASSIGN_REF_DOUBLE(end, e);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(begin);
		ZEND_TRY_ASSIGN_REF_NULL(end);
	}
	RETURN_BOOL(found);
}

ZEND_FUNCTION(FcWeightFromOpenType)
{
	zend_long ot_weight;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(ot_weight)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(FcWeightFromOpenType((int) ot_weight));
}

ZEND_FUNCTION(FcWeightToOpenType)
{
	zend_long fc_weight;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(fc_weight)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(FcWeightToOpenType((int) fc_weight));
}

ZEND_FUNCTION(FcWeightFromOpenTypeDouble)
{
	double ot_weight;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(ot_weight)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_DOUBLE(FcWeightFromOpenTypeDouble(ot_weight));
}

ZEND_FUNCTION(FcWeightToOpenTypeDouble)
{
	double fc_weight;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(fc_weight)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_DOUBLE(FcWeightToOpenTypeDouble(fc_weight));
}

void phpfc_register_FcPattern(int module_number)
{
	(void) module_number;
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	phpfc_ce_FcPattern = register_class_FcPattern();
	phpfc_handle_setup(phpfc_ce_FcPattern, NULL);
	phpfc_ce_FcCharSet = register_class_FcCharSet();
	phpfc_handle_setup(phpfc_ce_FcCharSet, NULL);
	phpfc_ce_FcLangSet = register_class_FcLangSet();
	phpfc_handle_setup(phpfc_ce_FcLangSet, NULL);
	phpfc_ce_FcRange = register_class_FcRange();
	phpfc_handle_setup(phpfc_ce_FcRange, NULL);
	phpfc_ce_FcValue = register_class_FcValue();
	phpfc_ce_FcMatrix = register_class_FcMatrix();
	phpfc_ce_FcPatternIter = register_class_FcPatternIter();
	phpfc_ce_FcObjectType = register_class_FcObjectType();
	phpfc_ce_FcConstant = register_class_FcConstant();
}
