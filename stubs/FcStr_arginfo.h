/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: ec6f1c318f2db71c1ce3bf0b472d033867b64f30 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcStrCopy, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcStrCopyFilename arginfo_FcStrCopy

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcStrPlus, 0, 2, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, s1, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, s2, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcStrFree, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcStrDowncase arginfo_FcStrCopy

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcStrCmpIgnoreCase, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, s1, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, s2, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcStrCmp arginfo_FcStrCmpIgnoreCase

#define arginfo_FcStrStrIgnoreCase arginfo_FcStrPlus

#define arginfo_FcStrStr arginfo_FcStrPlus

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcStrDirname, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, file, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcStrBasename arginfo_FcStrDirname

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcUtf8ToUcs4, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, src_orig, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(1, dst, IS_LONG, 1)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcUtf8Len, 0, 4, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, string, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, nchar, IS_LONG, 1)
	ZEND_ARG_TYPE_INFO(1, wchar, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcUcs4ToUtf8, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, ucs4, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, dest, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcUtf16ToUcs4, 0, 4, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, src_orig, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, endian, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, dst, IS_LONG, 1)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcUtf16Len, 0, 5, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, string, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, endian, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, nchar, IS_LONG, 1)
	ZEND_ARG_TYPE_INFO(1, wchar, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcStrSetCreate, 0, 0, FcStrSet, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcStrSetMember, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, set, FcStrSet, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcStrSetEqual, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, sa, FcStrSet, 0)
	ZEND_ARG_OBJ_INFO(0, sb, FcStrSet, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcStrSetAdd arginfo_FcStrSetMember

#define arginfo_FcStrSetAddFilename arginfo_FcStrSetMember

#define arginfo_FcStrSetDel arginfo_FcStrSetMember

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcStrSetDestroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, set, FcStrSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcStrListCreate, 0, 1, FcStrList, 1)
	ZEND_ARG_OBJ_INFO(0, set, FcStrSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcStrListFirst, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, list, FcStrList, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcStrListNext, 0, 1, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, list, FcStrList, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcStrListDone arginfo_FcStrListFirst

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_FcStrSet___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FcStrSet_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FcStrSet_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FcStrList___construct arginfo_class_FcStrSet___construct

#define arginfo_class_FcStrList_pointer arginfo_class_FcStrSet_pointer

#define arginfo_class_FcStrList_fromPointer arginfo_class_FcStrSet_fromPointer

ZEND_FUNCTION(FcStrCopy);
ZEND_FUNCTION(FcStrCopyFilename);
ZEND_FUNCTION(FcStrPlus);
ZEND_FUNCTION(FcStrFree);
ZEND_FUNCTION(FcStrDowncase);
ZEND_FUNCTION(FcStrCmpIgnoreCase);
ZEND_FUNCTION(FcStrCmp);
ZEND_FUNCTION(FcStrStrIgnoreCase);
ZEND_FUNCTION(FcStrStr);
ZEND_FUNCTION(FcStrDirname);
ZEND_FUNCTION(FcStrBasename);
ZEND_FUNCTION(FcUtf8ToUcs4);
ZEND_FUNCTION(FcUtf8Len);
ZEND_FUNCTION(FcUcs4ToUtf8);
ZEND_FUNCTION(FcUtf16ToUcs4);
ZEND_FUNCTION(FcUtf16Len);
ZEND_FUNCTION(FcStrSetCreate);
ZEND_FUNCTION(FcStrSetMember);
ZEND_FUNCTION(FcStrSetEqual);
ZEND_FUNCTION(FcStrSetAdd);
ZEND_FUNCTION(FcStrSetAddFilename);
ZEND_FUNCTION(FcStrSetDel);
ZEND_FUNCTION(FcStrSetDestroy);
ZEND_FUNCTION(FcStrListCreate);
ZEND_FUNCTION(FcStrListFirst);
ZEND_FUNCTION(FcStrListNext);
ZEND_FUNCTION(FcStrListDone);
ZEND_METHOD(FcStrSet, __construct);
ZEND_METHOD(FcStrSet, pointer);
ZEND_METHOD(FcStrSet, fromPointer);
ZEND_METHOD(FcStrList, __construct);
ZEND_METHOD(FcStrList, pointer);
ZEND_METHOD(FcStrList, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(FcStrCopy, arginfo_FcStrCopy)
	ZEND_FE(FcStrCopyFilename, arginfo_FcStrCopyFilename)
	ZEND_FE(FcStrPlus, arginfo_FcStrPlus)
	ZEND_FE(FcStrFree, arginfo_FcStrFree)
	ZEND_FE(FcStrDowncase, arginfo_FcStrDowncase)
	ZEND_FE(FcStrCmpIgnoreCase, arginfo_FcStrCmpIgnoreCase)
	ZEND_FE(FcStrCmp, arginfo_FcStrCmp)
	ZEND_FE(FcStrStrIgnoreCase, arginfo_FcStrStrIgnoreCase)
	ZEND_FE(FcStrStr, arginfo_FcStrStr)
	ZEND_FE(FcStrDirname, arginfo_FcStrDirname)
	ZEND_FE(FcStrBasename, arginfo_FcStrBasename)
	ZEND_FE(FcUtf8ToUcs4, arginfo_FcUtf8ToUcs4)
	ZEND_FE(FcUtf8Len, arginfo_FcUtf8Len)
	ZEND_FE(FcUcs4ToUtf8, arginfo_FcUcs4ToUtf8)
	ZEND_FE(FcUtf16ToUcs4, arginfo_FcUtf16ToUcs4)
	ZEND_FE(FcUtf16Len, arginfo_FcUtf16Len)
	ZEND_FE(FcStrSetCreate, arginfo_FcStrSetCreate)
	ZEND_FE(FcStrSetMember, arginfo_FcStrSetMember)
	ZEND_FE(FcStrSetEqual, arginfo_FcStrSetEqual)
	ZEND_FE(FcStrSetAdd, arginfo_FcStrSetAdd)
	ZEND_FE(FcStrSetAddFilename, arginfo_FcStrSetAddFilename)
	ZEND_FE(FcStrSetDel, arginfo_FcStrSetDel)
	ZEND_FE(FcStrSetDestroy, arginfo_FcStrSetDestroy)
	ZEND_FE(FcStrListCreate, arginfo_FcStrListCreate)
	ZEND_FE(FcStrListFirst, arginfo_FcStrListFirst)
	ZEND_FE(FcStrListNext, arginfo_FcStrListNext)
	ZEND_FE(FcStrListDone, arginfo_FcStrListDone)
	ZEND_FE_END
};

static const zend_function_entry class_FcStrSet_methods[] = {
	ZEND_ME(FcStrSet, __construct, arginfo_class_FcStrSet___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FcStrSet, pointer, arginfo_class_FcStrSet_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(FcStrSet, fromPointer, arginfo_class_FcStrSet_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_FcStrList_methods[] = {
	ZEND_ME(FcStrList, __construct, arginfo_class_FcStrList___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FcStrList, pointer, arginfo_class_FcStrList_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(FcStrList, fromPointer, arginfo_class_FcStrList_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_FcStrSet(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcStrSet", class_FcStrSet_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_FcStrList(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcStrList", class_FcStrList_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}
