#include "runtime.h"
#include "../stubs/FcStr_arginfo.h"

zend_class_entry *phpfc_ce_FcStrSet;
zend_class_entry *phpfc_ce_FcStrList;

PHPFC_HANDLE_METHODS(FcStrSet)
PHPFC_HANDLE_METHODS(FcStrList)

/* The part of s1 from the FcChar8 pointer fontconfig found into it, or null for none. */
static void phpfc_found_in(zval *rv, const zend_string *s1, const FcChar8 *found)
{
	if (found == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	ZVAL_STRINGL(rv, (const char *) found, ZSTR_LEN(s1) - (size_t) ((const char *) found - ZSTR_VAL(s1)));
}

ZEND_FUNCTION(FcStrCopy)
{
	zend_string *s;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(s)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_owned_string(return_value, FcStrCopy((const FcChar8 *) ZSTR_VAL(s)));
}

ZEND_FUNCTION(FcStrCopyFilename)
{
	zend_string *s;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(s)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_owned_string(return_value, FcStrCopyFilename((const FcChar8 *) ZSTR_VAL(s)));
}

ZEND_FUNCTION(FcStrPlus)
{
	zend_string *s1, *s2;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(s1)
		Z_PARAM_PATH_STR(s2)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_owned_string(return_value, FcStrPlus((const FcChar8 *) ZSTR_VAL(s1), (const FcChar8 *) ZSTR_VAL(s2)));
}

ZEND_FUNCTION(FcStrFree)
{
	zend_long s;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(s)
	ZEND_PARSE_PARAMETERS_END();

	FcStrFree((FcChar8 *) (uintptr_t) s);
}

ZEND_FUNCTION(FcStrDowncase)
{
	zend_string *s;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(s)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_owned_string(return_value, FcStrDowncase((const FcChar8 *) ZSTR_VAL(s)));
}

ZEND_FUNCTION(FcStrCmpIgnoreCase)
{
	zend_string *s1, *s2;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(s1)
		Z_PARAM_PATH_STR(s2)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(FcStrCmpIgnoreCase((const FcChar8 *) ZSTR_VAL(s1), (const FcChar8 *) ZSTR_VAL(s2)));
}

ZEND_FUNCTION(FcStrCmp)
{
	zend_string *s1, *s2;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(s1)
		Z_PARAM_PATH_STR(s2)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(FcStrCmp((const FcChar8 *) ZSTR_VAL(s1), (const FcChar8 *) ZSTR_VAL(s2)));
}

ZEND_FUNCTION(FcStrStrIgnoreCase)
{
	zend_string *s1, *s2;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(s1)
		Z_PARAM_PATH_STR(s2)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_found_in(return_value, s1, FcStrStrIgnoreCase((const FcChar8 *) ZSTR_VAL(s1), (const FcChar8 *) ZSTR_VAL(s2)));
}

ZEND_FUNCTION(FcStrStr)
{
	zend_string *s1, *s2;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(s1)
		Z_PARAM_PATH_STR(s2)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_found_in(return_value, s1, FcStrStr((const FcChar8 *) ZSTR_VAL(s1), (const FcChar8 *) ZSTR_VAL(s2)));
}

ZEND_FUNCTION(FcStrDirname)
{
	zend_string *file;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(file)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_owned_string(return_value, FcStrDirname((const FcChar8 *) ZSTR_VAL(file)));
}

ZEND_FUNCTION(FcStrBasename)
{
	zend_string *file;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(file)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_owned_string(return_value, FcStrBasename((const FcChar8 *) ZSTR_VAL(file)));
}

ZEND_FUNCTION(FcUtf8ToUcs4)
{
	zend_string *src_orig;
	zval *dst;
	zend_long len;
	FcChar32 ucs4 = 0;
	int read;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(src_orig)
		Z_PARAM_ZVAL(dst)
		Z_PARAM_LONG(len)
	ZEND_PARSE_PARAMETERS_END();

	read = FcUtf8ToUcs4((const FcChar8 *) ZSTR_VAL(src_orig), &ucs4, (int) len);
	if (read > 0) {
		ZEND_TRY_ASSIGN_REF_LONG(dst, ucs4);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(dst);
	}
	RETURN_LONG(read);
}

ZEND_FUNCTION(FcUtf8Len)
{
	zend_string *string;
	zend_long len;
	zval *nchar, *wchar;
	int n = 0, w = 0;
	FcBool valid;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_STR(string)
		Z_PARAM_LONG(len)
		Z_PARAM_ZVAL(nchar)
		Z_PARAM_ZVAL(wchar)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpfc_utf_length(string, len, 2)) {
		RETURN_THROWS();
	}
	valid = FcUtf8Len((const FcChar8 *) ZSTR_VAL(string), (int) len, &n, &w);
	if (valid) {
		ZEND_TRY_ASSIGN_REF_LONG(nchar, n);
		ZEND_TRY_ASSIGN_REF_LONG(wchar, w);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(nchar);
		ZEND_TRY_ASSIGN_REF_NULL(wchar);
	}
	RETURN_BOOL(valid);
}

ZEND_FUNCTION(FcUcs4ToUtf8)
{
	zend_long ucs4;
	zval *dest;
	FcChar8 bytes[FC_UTF8_MAX_LEN];
	int count;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(ucs4)
		Z_PARAM_ZVAL(dest)
	ZEND_PARSE_PARAMETERS_END();

	count = FcUcs4ToUtf8((FcChar32) ucs4, bytes);
	ZEND_TRY_ASSIGN_REF_STRINGL(dest, (const char *) bytes, count);
	RETURN_LONG(count);
}

ZEND_FUNCTION(FcUtf16ToUcs4)
{
	zend_string *src_orig;
	zend_long endian, len;
	zval *dst;
	FcChar32 ucs4 = 0;
	int read;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_STR(src_orig)
		Z_PARAM_LONG(endian)
		Z_PARAM_ZVAL(dst)
		Z_PARAM_LONG(len)
	ZEND_PARSE_PARAMETERS_END();

	read = FcUtf16ToUcs4((const FcChar8 *) ZSTR_VAL(src_orig), (FcEndian) endian, &ucs4, (int) len);
	if (read > 0) {
		ZEND_TRY_ASSIGN_REF_LONG(dst, ucs4);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(dst);
	}
	RETURN_LONG(read);
}

ZEND_FUNCTION(FcUtf16Len)
{
	zend_string *string;
	zend_long endian, len;
	zval *nchar, *wchar;
	int n = 0, w = 0;
	FcBool valid;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_STR(string)
		Z_PARAM_LONG(endian)
		Z_PARAM_LONG(len)
		Z_PARAM_ZVAL(nchar)
		Z_PARAM_ZVAL(wchar)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpfc_utf_length(string, len, 3)) {
		RETURN_THROWS();
	}
	valid = FcUtf16Len((const FcChar8 *) ZSTR_VAL(string), (FcEndian) endian, (int) len, &n, &w);
	if (valid) {
		ZEND_TRY_ASSIGN_REF_LONG(nchar, n);
		ZEND_TRY_ASSIGN_REF_LONG(wchar, w);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(nchar);
		ZEND_TRY_ASSIGN_REF_NULL(wchar);
	}
	RETURN_BOOL(valid);
}

ZEND_FUNCTION(FcStrSetCreate)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpfc_box_owned(return_value, FcStrSetCreate(), phpfc_ce_FcStrSet);
}

ZEND_FUNCTION(FcStrSetMember)
{
	zval *set;
	zend_string *s;
	FcStrSet *native;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(set, phpfc_ce_FcStrSet)
		Z_PARAM_PATH_STR(s)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live(set, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcStrSetMember(native, (const FcChar8 *) ZSTR_VAL(s)));
}

ZEND_FUNCTION(FcStrSetEqual)
{
	zval *sa, *sb;
	FcStrSet *a, *b;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(sa, phpfc_ce_FcStrSet)
		Z_PARAM_OBJECT_OF_CLASS(sb, phpfc_ce_FcStrSet)
	ZEND_PARSE_PARAMETERS_END();

	a = phpfc_live(sa, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	b = phpfc_live(sb, 2);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcStrSetEqual(a, b));
}

ZEND_FUNCTION(FcStrSetAdd)
{
	zval *set;
	zend_string *s;
	FcStrSet *native;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(set, phpfc_ce_FcStrSet)
		Z_PARAM_PATH_STR(s)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live(set, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcStrSetAdd(native, (const FcChar8 *) ZSTR_VAL(s)));
}

ZEND_FUNCTION(FcStrSetAddFilename)
{
	zval *set;
	zend_string *s;
	FcStrSet *native;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(set, phpfc_ce_FcStrSet)
		Z_PARAM_PATH_STR(s)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live(set, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcStrSetAddFilename(native, (const FcChar8 *) ZSTR_VAL(s)));
}

ZEND_FUNCTION(FcStrSetDel)
{
	zval *set;
	zend_string *s;
	FcStrSet *native;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(set, phpfc_ce_FcStrSet)
		Z_PARAM_PATH_STR(s)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live(set, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcStrSetDel(native, (const FcChar8 *) ZSTR_VAL(s)));
}

ZEND_FUNCTION(FcStrSetDestroy)
{
	zval *set;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(set, phpfc_ce_FcStrSet)
	ZEND_PARSE_PARAMETERS_END();

	FcStrSetDestroy(phpfc_handle_ptr(set));
	phpfc_destroyed(Z_OBJ_P(set));
}

ZEND_FUNCTION(FcStrListCreate)
{
	zval *set;
	FcStrSet *native;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(set, phpfc_ce_FcStrSet)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live(set, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpfc_box_owned(return_value, FcStrListCreate(native), phpfc_ce_FcStrList);
}

ZEND_FUNCTION(FcStrListFirst)
{
	zval *list;
	FcStrList *native;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(list, phpfc_ce_FcStrList)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live(list, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	FcStrListFirst(native);
}

ZEND_FUNCTION(FcStrListNext)
{
	zval *list;
	FcStrList *native;
	FcChar8 *next;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(list, phpfc_ce_FcStrList)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live(list, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	next = FcStrListNext(native);
	if (next == NULL) {
		RETURN_NULL();
	}
	RETURN_STRING((const char *) next);
}

ZEND_FUNCTION(FcStrListDone)
{
	zval *list;
	FcStrList *native;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(list, phpfc_ce_FcStrList)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live(list, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	FcStrListDone(native);
	phpfc_destroyed(Z_OBJ_P(list));
}

void phpfc_register_FcStr(int module_number)
{
	(void) module_number;
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	phpfc_ce_FcStrSet = register_class_FcStrSet();
	phpfc_handle_setup(phpfc_ce_FcStrSet, NULL);
	phpfc_ce_FcStrList = register_class_FcStrList();
	phpfc_handle_setup(phpfc_ce_FcStrList, NULL);
}
