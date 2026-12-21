#ifndef PHPFC_RUNTIME_H
#define PHPFC_RUNTIME_H

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

#include "php.h"
#include "php_fontconfig.h"
#include <stddef.h>
#include <fontconfig/fontconfig.h>

ZEND_BEGIN_MODULE_GLOBALS(fontconfig)
	HashTable boxes;               /* (native address, class) => zend_object*, live handles only, not refcounted */
ZEND_END_MODULE_GLOBALS(fontconfig)

ZEND_EXTERN_MODULE_GLOBALS(fontconfig)
#define PHPFC_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(fontconfig, v)

typedef struct {
	void *ptr;                     /* the native object; NULL once destroyed, or from fromPointer(0) */
	zval children;                 /* handles whose native object goes with this one: a set's patterns, a pattern's charset */
	uint32_t owners;               /* parents holding this handle in their children: two sorted sets share the config's patterns */
	uint32_t refs;                 /* the references PHP holds: 1 from a call that returns one to the caller, one more for each reference call */
	zend_object std;
} phpfc_handle;

static zend_always_inline phpfc_handle *phpfc_handle_from(zend_object *obj)
{
	return (phpfc_handle *) ((char *) obj - offsetof(phpfc_handle, std));
}

/* Handle class setup: object layout, no clone, not serializable, final. read is the class's
 * read_property handler for the C record fields it exposes, or NULL. Each call site keeps its own
 * static handler table, so there is no limit on the number of handle classes. */
void phpfc_handle_setup_in(zend_object_handlers *h, zend_class_entry *ce, zend_object_read_property_t read);
#define phpfc_handle_setup(ce, read) do { static zend_object_handlers phpfc_h_; phpfc_handle_setup_in(&phpfc_h_, (ce), (read)); } while (0)
/* The PHP object holding ptr, or a new one of class ce; NULL ptr → null. The object becomes a child of
 * parent (NULL for none); it is released when its last parent is and PHP holds no reference to it, or by its
 * own destroy call. */
void phpfc_box(zval *rv, void *ptr, zend_class_entry *ce, zend_object *parent);
/* phpfc_box for a call that returns a reference the caller owns (a create, copy or reference call): PHP holds
 * one reference more. */
void phpfc_box_owned(zval *rv, void *ptr, zend_class_entry *ce);
/* After a reference call on a handle (FcPatternReference): PHP holds one reference more. */
void phpfc_referenced(zend_object *obj);
/* After a call that hands PHP's reference to parent (FcFontSetAdd): the handle becomes parent's child and PHP
 * holds one reference fewer. */
void phpfc_adopt(zend_object *child, zend_object *parent);
/* After a destroy call: PHP holds one reference fewer. The handle is released when PHP holds none and no
 * parent holds it. */
void phpfc_destroyed(zend_object *obj);
/* The native pointer a handle holds (NULL once destroyed, or from fromPointer(0)). */
void *phpfc_handle_ptr(zval *zv);
/* The native pointer of an optional handle parameter: NULL for a PHP null. */
static zend_always_inline void *phpfc_handle_ptr_or_null(zval *zv)
{
	return zv != NULL ? phpfc_handle_ptr(zv) : NULL;
}
/* The native object of handle parameter arg_num for a call that dereferences it: NULL, with a ValueError,
 * when the handle holds NULL or the parameter is a PHP null. */
void *phpfc_live(zval *zv, uint32_t arg_num);
/* The FT_Face of ext-freetype handle parameter arg_num, through its pointer() method, for a call that
 * dereferences it: NULL, with a ValueError, when the handle holds NULL. */
void *phpfc_live_ft_face(zval *face, uint32_t arg_num);
/* The FT_Face an ext-freetype handle holds, through its pointer() method; NULL for a PHP null. */
void *phpfc_ft_face_ptr(zval *face);
/* The ext-freetype FT_Face object for face; null for NULL or when ext-freetype is not loaded. */
void phpfc_ft_face_box(zval *rv, void *face);
/* The FcFontSet * array of an array of FcFontSet handles, parameter arg_num, for a call that reads nsets of
 * them: NULL, with an exception, when an element is not an FcFontSet or nsets is past the array's end.
 * Free it with efree(). */
FcFontSet **phpfc_font_sets(HashTable *sets, zend_long nsets, uint32_t arg_num);
/* An FcValue from FcValue object parameter arg_num, into out; matrix holds the FcMatrix its m points to.
 * refuse is the FcTypes (1 << type) whose NULL member the call dereferences: false, with a ValueError, when
 * the value is one of them holding NULL. owned gives the string and matrix as fontconfig's own allocations,
 * for a call that frees them. */
bool phpfc_value_in(zval *zv, uint32_t arg_num, FcValue *out, FcMatrix *matrix, uint32_t refuse, bool owned);
#define PHPFC_TYPE(t) (1u << (t))
/* An FcValue object for v. owned: v's string and matrix are freed after they are copied, and its charset,
 * langset and range are references the caller owns. Otherwise they belong to parent. */
void phpfc_value_out(zval *rv, const FcValue *v, zend_object *parent, bool owned);
/* An FcMatrix from FcMatrix object zv. */
void phpfc_matrix_in(zval *zv, FcMatrix *out);
/* The FcMatrix object zv takes the four fields of m. */
void phpfc_matrix_write(zval *zv, const FcMatrix *m);
/* A new FcMatrix object holding the fields of m; null for NULL. */
void phpfc_matrix_out(zval *rv, const FcMatrix *m);
/* The records of an array of FcObjectType or FcConstant objects (ce), parameter arg_num: *count records,
 * NULL with a TypeError when an element is another class. Free it with efree(). */
void *phpfc_records_in(HashTable *records, zend_class_entry *ce, uint32_t arg_num, int *count);
/* An FcObjectType or FcConstant object for a record fontconfig keeps; null for NULL. */
void phpfc_object_type_out(zval *rv, const FcObjectType *t);
void phpfc_constant_out(zval *rv, const FcConstant *c);
/* A copy of a string the caller owns, which is then freed (FcStrFree); null for NULL. */
void phpfc_owned_string(zval *rv, FcChar8 *s);
/* len for a call that reads len bytes of string parameter arg_num: false, with a ValueError, when len is past
 * the string's end. */
bool phpfc_utf_length(zend_string *s, zend_long len, uint32_t arg_num);
/* An FcPatternIter or FcConfigFileInfoIter object's fields into a C iterator of n pointers, and back. */
void phpfc_iter_in(zval *zv, void **fields, int n);
void phpfc_iter_write(zval *zv, void *const *fields, int n);
/* The native object is gone: pointer cleared, identity entry dropped, children released. */
void phpfc_release(zend_object *obj);

#ifdef PHPFC_PROBES
bool phpfc_probe_off(const char *id);
# define PHPFC_PROBE_OFF(id) phpfc_probe_off(id)
#else
# define PHPFC_PROBE_OFF(id) 0
#endif

/* __construct (private, empty), pointer() and fromPointer() for a handle class. fromPointer(0) answers a
 * handle that holds NULL. Any other address is trusted. */
#define PHPFC_HANDLE_METHODS(cls) \
	ZEND_METHOD(cls, __construct) { ZEND_PARSE_PARAMETERS_NONE(); } \
	ZEND_METHOD(cls, pointer) { ZEND_PARSE_PARAMETERS_NONE(); RETURN_LONG((zend_long) (uintptr_t) phpfc_handle_ptr(ZEND_THIS)); } \
	ZEND_METHOD(cls, fromPointer) { zend_long p; ZEND_PARSE_PARAMETERS_START(1, 1) Z_PARAM_LONG(p) ZEND_PARSE_PARAMETERS_END(); \
		zend_class_entry *scope = zend_get_called_scope(execute_data); \
		if (p == 0) { object_init_ex(return_value, scope); return; } \
		phpfc_box(return_value, (void *) (uintptr_t) p, scope, NULL); }

extern zend_class_entry *phpfc_ce_FcConfig;
extern zend_class_entry *phpfc_ce_FcPattern;
extern zend_class_entry *phpfc_ce_FcFontSet;
extern zend_class_entry *phpfc_ce_FcCharSet;
extern zend_class_entry *phpfc_ce_FcObjectSet;
extern zend_class_entry *phpfc_ce_FcBlanks;
extern zend_class_entry *phpfc_ce_FcConfigFileInfoIter;
extern zend_class_entry *phpfc_ce_FcLangSet;
extern zend_class_entry *phpfc_ce_FcRange;
extern zend_class_entry *phpfc_ce_FcValue;
extern zend_class_entry *phpfc_ce_FcMatrix;
extern zend_class_entry *phpfc_ce_FcPatternIter;
extern zend_class_entry *phpfc_ce_FcObjectType;
extern zend_class_entry *phpfc_ce_FcConstant;
extern zend_class_entry *phpfc_ce_FcStrSet;
extern zend_class_entry *phpfc_ce_FcStrList;
extern zend_class_entry *phpfc_ce_FcCache;
extern zend_class_entry *phpfc_ce_FcAtomic;
extern zend_class_entry *phpfc_ce_FcFileCache;
/* ext-freetype's FT_Face, or NULL when ext-freetype is not loaded. */
extern zend_class_entry *phpfc_ce_FT_Face;

void phpfc_register_FcConfig(int module_number);
void phpfc_register_FcPattern(int module_number);
void phpfc_register_FcStr(int module_number);
void phpfc_register_FcCache(int module_number);
void phpfc_register_FcFreeType(int module_number);

#endif
