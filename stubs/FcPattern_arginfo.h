/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: dfe2a97e4ec1855e819b7c3bad31768fc0690b44 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcNameParse, 0, 1, FcPattern, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcNameUnparse, 0, 1, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, pat, FcPattern, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcNameRegisterObjectTypes, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, types, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, ntype, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcNameUnregisterObjectTypes arginfo_FcNameRegisterObjectTypes

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcNameGetObjectType, 0, 1, FcObjectType, 1)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcNameRegisterConstants, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, consts, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, nconsts, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcNameUnregisterConstants arginfo_FcNameRegisterConstants

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcNameGetConstant, 0, 1, FcConstant, 1)
	ZEND_ARG_TYPE_INFO(0, string, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcNameGetConstantFor, 0, 2, FcConstant, 1)
	ZEND_ARG_TYPE_INFO(0, string, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcNameConstant, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, string, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(1, result, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcPatternCreate, 0, 0, FcPattern, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcPatternDuplicate, 0, 1, FcPattern, 1)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternReference, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcPatternFilter, 0, 2, FcPattern, 1)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, os, FcObjectSet, 1)
ZEND_END_ARG_INFO()

#define arginfo_FcPatternDestroy arginfo_FcPatternReference

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternEqual, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, pa, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, pb, FcPattern, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternEqualSubset, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, pa, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, pb, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, os, FcObjectSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternHash, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcPatternPrint arginfo_FcPatternReference

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternFormat, 0, 2, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, pat, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, format, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternAdd, 0, 4, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, value, FcValue, 0)
	ZEND_ARG_TYPE_INFO(0, append, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcPatternAddWeak arginfo_FcPatternAdd

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternGet, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, v, FcValue, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternGetWithBinding, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, v, FcValue, 1)
	ZEND_ARG_TYPE_INFO(1, b, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternIterStart, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pat, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, iter, FcPatternIter, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternIterNext, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, pat, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, iter, FcPatternIter, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternIterEqual, 0, 4, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, p1, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, i1, FcPatternIter, 0)
	ZEND_ARG_OBJ_INFO(0, p2, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, i2, FcPatternIter, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternFindIter, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, pat, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, iter, FcPatternIter, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcPatternIterIsValid arginfo_FcPatternIterNext

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternIterGetObject, 0, 2, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, pat, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, iter, FcPatternIter, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternIterValueCount, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, pat, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, iter, FcPatternIter, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternIterGetValue, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, pat, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, iter, FcPatternIter, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, v, FcValue, 1)
	ZEND_ARG_TYPE_INFO(1, b, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternDel, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternRemove, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternAddInteger, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, i, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternAddDouble, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, d, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternAddString, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternAddMatrix, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, s, FcMatrix, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternAddCharSet, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, c, FcCharSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternAddBool, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, b, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternAddLangSet, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, ls, FcLangSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternAddRange, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, r, FcRange, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternGetString, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, s, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternGetInteger, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, i, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternGetDouble, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, d, IS_DOUBLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternGetBool, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, b, _IS_BOOL, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternGetCharSet, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, c, FcCharSet, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternGetMatrix, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, s, FcMatrix, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternGetLangSet, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, ls, FcLangSet, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternGetRange, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, r, FcRange, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcValueDestroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, v, FcValue, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcValueEqual, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, va, FcValue, 0)
	ZEND_ARG_OBJ_INFO(0, vb, FcValue, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcValueSave, 0, 1, FcValue, 0)
	ZEND_ARG_OBJ_INFO(0, v, FcValue, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcValuePrint arginfo_FcValueDestroy

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcMatrixCopy, 0, 1, FcMatrix, 1)
	ZEND_ARG_OBJ_INFO(0, mat, FcMatrix, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcMatrixEqual, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, mat1, FcMatrix, 0)
	ZEND_ARG_OBJ_INFO(0, mat2, FcMatrix, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcMatrixMultiply, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, result, FcMatrix, 0)
	ZEND_ARG_OBJ_INFO(0, a, FcMatrix, 0)
	ZEND_ARG_OBJ_INFO(0, b, FcMatrix, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcMatrixRotate, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, m, FcMatrix, 0)
	ZEND_ARG_TYPE_INFO(0, c, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcMatrixScale, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, m, FcMatrix, 0)
	ZEND_ARG_TYPE_INFO(0, sx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, sy, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcMatrixShear, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, m, FcMatrix, 0)
	ZEND_ARG_TYPE_INFO(0, sh, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, sv, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcCharSetCreate, 0, 0, FcCharSet, 1)
ZEND_END_ARG_INFO()

#define arginfo_FcCharSetNew arginfo_FcCharSetCreate

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcCharSetDestroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, fcs, FcCharSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcCharSetAddChar, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, fcs, FcCharSet, 0)
	ZEND_ARG_TYPE_INFO(0, ucs4, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcCharSetDelChar arginfo_FcCharSetAddChar

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcCharSetCopy, 0, 1, FcCharSet, 1)
	ZEND_ARG_OBJ_INFO(0, src, FcCharSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcCharSetEqual, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, a, FcCharSet, 0)
	ZEND_ARG_OBJ_INFO(0, b, FcCharSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcCharSetIntersect, 0, 2, FcCharSet, 1)
	ZEND_ARG_OBJ_INFO(0, a, FcCharSet, 0)
	ZEND_ARG_OBJ_INFO(0, b, FcCharSet, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcCharSetUnion arginfo_FcCharSetIntersect

#define arginfo_FcCharSetSubtract arginfo_FcCharSetIntersect

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcCharSetMerge, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, a, FcCharSet, 0)
	ZEND_ARG_OBJ_INFO(0, b, FcCharSet, 0)
	ZEND_ARG_TYPE_INFO(1, changed, _IS_BOOL, 1)
ZEND_END_ARG_INFO()

#define arginfo_FcCharSetHasChar arginfo_FcCharSetAddChar

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcCharSetCount, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, a, FcCharSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcCharSetIntersectCount, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, a, FcCharSet, 0)
	ZEND_ARG_OBJ_INFO(0, b, FcCharSet, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcCharSetSubtractCount arginfo_FcCharSetIntersectCount

#define arginfo_FcCharSetIsSubset arginfo_FcCharSetEqual

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcCharSetFirstPage, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, a, FcCharSet, 0)
	ZEND_ARG_TYPE_INFO(1, map, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, next, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcCharSetNextPage, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, a, FcCharSet, 0)
	ZEND_ARG_TYPE_INFO(1, map, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, next, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcCharSetCoverage, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, a, FcCharSet, 0)
	ZEND_ARG_TYPE_INFO(0, page, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, result, IS_ARRAY, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcLangSetCreate, 0, 0, FcLangSet, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcLangSetDestroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, ls, FcLangSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcLangSetCopy, 0, 1, FcLangSet, 1)
	ZEND_ARG_OBJ_INFO(0, ls, FcLangSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcLangSetAdd, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, ls, FcLangSet, 0)
	ZEND_ARG_TYPE_INFO(0, lang, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcLangSetDel arginfo_FcLangSetAdd

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcLangSetHasLang, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, ls, FcLangSet, 0)
	ZEND_ARG_TYPE_INFO(0, lang, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcLangSetCompare, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, lsa, FcLangSet, 0)
	ZEND_ARG_OBJ_INFO(0, lsb, FcLangSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcLangSetContains, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, lsa, FcLangSet, 0)
	ZEND_ARG_OBJ_INFO(0, lsb, FcLangSet, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcLangSetEqual arginfo_FcLangSetContains

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcLangSetHash, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, ls, FcLangSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcLangSetGetLangs, 0, 1, FcStrSet, 1)
	ZEND_ARG_OBJ_INFO(0, ls, FcLangSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcLangSetUnion, 0, 2, FcLangSet, 1)
	ZEND_ARG_OBJ_INFO(0, a, FcLangSet, 0)
	ZEND_ARG_OBJ_INFO(0, b, FcLangSet, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcLangSetSubtract arginfo_FcLangSetUnion

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcLangNormalize, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, lang, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcLangGetCharSet, 0, 1, FcCharSet, 1)
	ZEND_ARG_TYPE_INFO(0, lang, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcGetLangs, 0, 0, FcStrSet, 1)
ZEND_END_ARG_INFO()

#define arginfo_FcGetDefaultLangs arginfo_FcGetLangs

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcRangeCreateDouble, 0, 2, FcRange, 1)
	ZEND_ARG_TYPE_INFO(0, begin, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, end, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcRangeCreateInteger, 0, 2, FcRange, 1)
	ZEND_ARG_TYPE_INFO(0, begin, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, end, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcRangeDestroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, range, FcRange, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcRangeCopy, 0, 1, FcRange, 1)
	ZEND_ARG_OBJ_INFO(0, r, FcRange, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcRangeGetDouble, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, range, FcRange, 0)
	ZEND_ARG_TYPE_INFO(1, begin, IS_DOUBLE, 1)
	ZEND_ARG_TYPE_INFO(1, end, IS_DOUBLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcWeightFromOpenType, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, ot_weight, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcWeightToOpenType, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fc_weight, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcWeightFromOpenTypeDouble, 0, 1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, ot_weight, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcWeightToOpenTypeDouble, 0, 1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, fc_weight, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_FcPattern___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FcPattern_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FcPattern_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FcCharSet___construct arginfo_class_FcPattern___construct

#define arginfo_class_FcCharSet_pointer arginfo_class_FcPattern_pointer

#define arginfo_class_FcCharSet_fromPointer arginfo_class_FcPattern_fromPointer

#define arginfo_class_FcLangSet___construct arginfo_class_FcPattern___construct

#define arginfo_class_FcLangSet_pointer arginfo_class_FcPattern_pointer

#define arginfo_class_FcLangSet_fromPointer arginfo_class_FcPattern_fromPointer

#define arginfo_class_FcRange___construct arginfo_class_FcPattern___construct

#define arginfo_class_FcRange_pointer arginfo_class_FcPattern_pointer

#define arginfo_class_FcRange_fromPointer arginfo_class_FcPattern_fromPointer

ZEND_FUNCTION(FcNameParse);
ZEND_FUNCTION(FcNameUnparse);
ZEND_FUNCTION(FcNameRegisterObjectTypes);
ZEND_FUNCTION(FcNameUnregisterObjectTypes);
ZEND_FUNCTION(FcNameGetObjectType);
ZEND_FUNCTION(FcNameRegisterConstants);
ZEND_FUNCTION(FcNameUnregisterConstants);
ZEND_FUNCTION(FcNameGetConstant);
ZEND_FUNCTION(FcNameGetConstantFor);
ZEND_FUNCTION(FcNameConstant);
ZEND_FUNCTION(FcPatternCreate);
ZEND_FUNCTION(FcPatternDuplicate);
ZEND_FUNCTION(FcPatternReference);
ZEND_FUNCTION(FcPatternFilter);
ZEND_FUNCTION(FcPatternDestroy);
ZEND_FUNCTION(FcPatternEqual);
ZEND_FUNCTION(FcPatternEqualSubset);
ZEND_FUNCTION(FcPatternHash);
ZEND_FUNCTION(FcPatternPrint);
ZEND_FUNCTION(FcPatternFormat);
ZEND_FUNCTION(FcPatternAdd);
ZEND_FUNCTION(FcPatternAddWeak);
ZEND_FUNCTION(FcPatternGet);
ZEND_FUNCTION(FcPatternGetWithBinding);
ZEND_FUNCTION(FcPatternIterStart);
ZEND_FUNCTION(FcPatternIterNext);
ZEND_FUNCTION(FcPatternIterEqual);
ZEND_FUNCTION(FcPatternFindIter);
ZEND_FUNCTION(FcPatternIterIsValid);
ZEND_FUNCTION(FcPatternIterGetObject);
ZEND_FUNCTION(FcPatternIterValueCount);
ZEND_FUNCTION(FcPatternIterGetValue);
ZEND_FUNCTION(FcPatternDel);
ZEND_FUNCTION(FcPatternRemove);
ZEND_FUNCTION(FcPatternAddInteger);
ZEND_FUNCTION(FcPatternAddDouble);
ZEND_FUNCTION(FcPatternAddString);
ZEND_FUNCTION(FcPatternAddMatrix);
ZEND_FUNCTION(FcPatternAddCharSet);
ZEND_FUNCTION(FcPatternAddBool);
ZEND_FUNCTION(FcPatternAddLangSet);
ZEND_FUNCTION(FcPatternAddRange);
ZEND_FUNCTION(FcPatternGetString);
ZEND_FUNCTION(FcPatternGetInteger);
ZEND_FUNCTION(FcPatternGetDouble);
ZEND_FUNCTION(FcPatternGetBool);
ZEND_FUNCTION(FcPatternGetCharSet);
ZEND_FUNCTION(FcPatternGetMatrix);
ZEND_FUNCTION(FcPatternGetLangSet);
ZEND_FUNCTION(FcPatternGetRange);
ZEND_FUNCTION(FcValueDestroy);
ZEND_FUNCTION(FcValueEqual);
ZEND_FUNCTION(FcValueSave);
ZEND_FUNCTION(FcValuePrint);
ZEND_FUNCTION(FcMatrixCopy);
ZEND_FUNCTION(FcMatrixEqual);
ZEND_FUNCTION(FcMatrixMultiply);
ZEND_FUNCTION(FcMatrixRotate);
ZEND_FUNCTION(FcMatrixScale);
ZEND_FUNCTION(FcMatrixShear);
ZEND_FUNCTION(FcCharSetCreate);
ZEND_FUNCTION(FcCharSetNew);
ZEND_FUNCTION(FcCharSetDestroy);
ZEND_FUNCTION(FcCharSetAddChar);
ZEND_FUNCTION(FcCharSetDelChar);
ZEND_FUNCTION(FcCharSetCopy);
ZEND_FUNCTION(FcCharSetEqual);
ZEND_FUNCTION(FcCharSetIntersect);
ZEND_FUNCTION(FcCharSetUnion);
ZEND_FUNCTION(FcCharSetSubtract);
ZEND_FUNCTION(FcCharSetMerge);
ZEND_FUNCTION(FcCharSetHasChar);
ZEND_FUNCTION(FcCharSetCount);
ZEND_FUNCTION(FcCharSetIntersectCount);
ZEND_FUNCTION(FcCharSetSubtractCount);
ZEND_FUNCTION(FcCharSetIsSubset);
ZEND_FUNCTION(FcCharSetFirstPage);
ZEND_FUNCTION(FcCharSetNextPage);
ZEND_FUNCTION(FcCharSetCoverage);
ZEND_FUNCTION(FcLangSetCreate);
ZEND_FUNCTION(FcLangSetDestroy);
ZEND_FUNCTION(FcLangSetCopy);
ZEND_FUNCTION(FcLangSetAdd);
ZEND_FUNCTION(FcLangSetDel);
ZEND_FUNCTION(FcLangSetHasLang);
ZEND_FUNCTION(FcLangSetCompare);
ZEND_FUNCTION(FcLangSetContains);
ZEND_FUNCTION(FcLangSetEqual);
ZEND_FUNCTION(FcLangSetHash);
ZEND_FUNCTION(FcLangSetGetLangs);
ZEND_FUNCTION(FcLangSetUnion);
ZEND_FUNCTION(FcLangSetSubtract);
ZEND_FUNCTION(FcLangNormalize);
ZEND_FUNCTION(FcLangGetCharSet);
ZEND_FUNCTION(FcGetLangs);
ZEND_FUNCTION(FcGetDefaultLangs);
ZEND_FUNCTION(FcRangeCreateDouble);
ZEND_FUNCTION(FcRangeCreateInteger);
ZEND_FUNCTION(FcRangeDestroy);
ZEND_FUNCTION(FcRangeCopy);
ZEND_FUNCTION(FcRangeGetDouble);
ZEND_FUNCTION(FcWeightFromOpenType);
ZEND_FUNCTION(FcWeightToOpenType);
ZEND_FUNCTION(FcWeightFromOpenTypeDouble);
ZEND_FUNCTION(FcWeightToOpenTypeDouble);
ZEND_METHOD(FcPattern, __construct);
ZEND_METHOD(FcPattern, pointer);
ZEND_METHOD(FcPattern, fromPointer);
ZEND_METHOD(FcCharSet, __construct);
ZEND_METHOD(FcCharSet, pointer);
ZEND_METHOD(FcCharSet, fromPointer);
ZEND_METHOD(FcLangSet, __construct);
ZEND_METHOD(FcLangSet, pointer);
ZEND_METHOD(FcLangSet, fromPointer);
ZEND_METHOD(FcRange, __construct);
ZEND_METHOD(FcRange, pointer);
ZEND_METHOD(FcRange, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(FcNameParse, arginfo_FcNameParse)
	ZEND_FE(FcNameUnparse, arginfo_FcNameUnparse)
	ZEND_FE(FcNameRegisterObjectTypes, arginfo_FcNameRegisterObjectTypes)
	ZEND_FE(FcNameUnregisterObjectTypes, arginfo_FcNameUnregisterObjectTypes)
	ZEND_FE(FcNameGetObjectType, arginfo_FcNameGetObjectType)
	ZEND_FE(FcNameRegisterConstants, arginfo_FcNameRegisterConstants)
	ZEND_FE(FcNameUnregisterConstants, arginfo_FcNameUnregisterConstants)
	ZEND_FE(FcNameGetConstant, arginfo_FcNameGetConstant)
	ZEND_FE(FcNameGetConstantFor, arginfo_FcNameGetConstantFor)
	ZEND_FE(FcNameConstant, arginfo_FcNameConstant)
	ZEND_FE(FcPatternCreate, arginfo_FcPatternCreate)
	ZEND_FE(FcPatternDuplicate, arginfo_FcPatternDuplicate)
	ZEND_FE(FcPatternReference, arginfo_FcPatternReference)
	ZEND_FE(FcPatternFilter, arginfo_FcPatternFilter)
	ZEND_FE(FcPatternDestroy, arginfo_FcPatternDestroy)
	ZEND_FE(FcPatternEqual, arginfo_FcPatternEqual)
	ZEND_FE(FcPatternEqualSubset, arginfo_FcPatternEqualSubset)
	ZEND_FE(FcPatternHash, arginfo_FcPatternHash)
	ZEND_FE(FcPatternPrint, arginfo_FcPatternPrint)
	ZEND_FE(FcPatternFormat, arginfo_FcPatternFormat)
	ZEND_FE(FcPatternAdd, arginfo_FcPatternAdd)
	ZEND_FE(FcPatternAddWeak, arginfo_FcPatternAddWeak)
	ZEND_FE(FcPatternGet, arginfo_FcPatternGet)
	ZEND_FE(FcPatternGetWithBinding, arginfo_FcPatternGetWithBinding)
	ZEND_FE(FcPatternIterStart, arginfo_FcPatternIterStart)
	ZEND_FE(FcPatternIterNext, arginfo_FcPatternIterNext)
	ZEND_FE(FcPatternIterEqual, arginfo_FcPatternIterEqual)
	ZEND_FE(FcPatternFindIter, arginfo_FcPatternFindIter)
	ZEND_FE(FcPatternIterIsValid, arginfo_FcPatternIterIsValid)
	ZEND_FE(FcPatternIterGetObject, arginfo_FcPatternIterGetObject)
	ZEND_FE(FcPatternIterValueCount, arginfo_FcPatternIterValueCount)
	ZEND_FE(FcPatternIterGetValue, arginfo_FcPatternIterGetValue)
	ZEND_FE(FcPatternDel, arginfo_FcPatternDel)
	ZEND_FE(FcPatternRemove, arginfo_FcPatternRemove)
	ZEND_FE(FcPatternAddInteger, arginfo_FcPatternAddInteger)
	ZEND_FE(FcPatternAddDouble, arginfo_FcPatternAddDouble)
	ZEND_FE(FcPatternAddString, arginfo_FcPatternAddString)
	ZEND_FE(FcPatternAddMatrix, arginfo_FcPatternAddMatrix)
	ZEND_FE(FcPatternAddCharSet, arginfo_FcPatternAddCharSet)
	ZEND_FE(FcPatternAddBool, arginfo_FcPatternAddBool)
	ZEND_FE(FcPatternAddLangSet, arginfo_FcPatternAddLangSet)
	ZEND_FE(FcPatternAddRange, arginfo_FcPatternAddRange)
	ZEND_FE(FcPatternGetString, arginfo_FcPatternGetString)
	ZEND_FE(FcPatternGetInteger, arginfo_FcPatternGetInteger)
	ZEND_FE(FcPatternGetDouble, arginfo_FcPatternGetDouble)
	ZEND_FE(FcPatternGetBool, arginfo_FcPatternGetBool)
	ZEND_FE(FcPatternGetCharSet, arginfo_FcPatternGetCharSet)
	ZEND_FE(FcPatternGetMatrix, arginfo_FcPatternGetMatrix)
	ZEND_FE(FcPatternGetLangSet, arginfo_FcPatternGetLangSet)
	ZEND_FE(FcPatternGetRange, arginfo_FcPatternGetRange)
	ZEND_FE(FcValueDestroy, arginfo_FcValueDestroy)
	ZEND_FE(FcValueEqual, arginfo_FcValueEqual)
	ZEND_FE(FcValueSave, arginfo_FcValueSave)
	ZEND_FE(FcValuePrint, arginfo_FcValuePrint)
	ZEND_FE(FcMatrixCopy, arginfo_FcMatrixCopy)
	ZEND_FE(FcMatrixEqual, arginfo_FcMatrixEqual)
	ZEND_FE(FcMatrixMultiply, arginfo_FcMatrixMultiply)
	ZEND_FE(FcMatrixRotate, arginfo_FcMatrixRotate)
	ZEND_FE(FcMatrixScale, arginfo_FcMatrixScale)
	ZEND_FE(FcMatrixShear, arginfo_FcMatrixShear)
	ZEND_FE(FcCharSetCreate, arginfo_FcCharSetCreate)
	ZEND_FE(FcCharSetNew, arginfo_FcCharSetNew)
	ZEND_FE(FcCharSetDestroy, arginfo_FcCharSetDestroy)
	ZEND_FE(FcCharSetAddChar, arginfo_FcCharSetAddChar)
	ZEND_FE(FcCharSetDelChar, arginfo_FcCharSetDelChar)
	ZEND_FE(FcCharSetCopy, arginfo_FcCharSetCopy)
	ZEND_FE(FcCharSetEqual, arginfo_FcCharSetEqual)
	ZEND_FE(FcCharSetIntersect, arginfo_FcCharSetIntersect)
	ZEND_FE(FcCharSetUnion, arginfo_FcCharSetUnion)
	ZEND_FE(FcCharSetSubtract, arginfo_FcCharSetSubtract)
	ZEND_FE(FcCharSetMerge, arginfo_FcCharSetMerge)
	ZEND_FE(FcCharSetHasChar, arginfo_FcCharSetHasChar)
	ZEND_FE(FcCharSetCount, arginfo_FcCharSetCount)
	ZEND_FE(FcCharSetIntersectCount, arginfo_FcCharSetIntersectCount)
	ZEND_FE(FcCharSetSubtractCount, arginfo_FcCharSetSubtractCount)
	ZEND_FE(FcCharSetIsSubset, arginfo_FcCharSetIsSubset)
	ZEND_FE(FcCharSetFirstPage, arginfo_FcCharSetFirstPage)
	ZEND_FE(FcCharSetNextPage, arginfo_FcCharSetNextPage)
	ZEND_FE(FcCharSetCoverage, arginfo_FcCharSetCoverage)
	ZEND_FE(FcLangSetCreate, arginfo_FcLangSetCreate)
	ZEND_FE(FcLangSetDestroy, arginfo_FcLangSetDestroy)
	ZEND_FE(FcLangSetCopy, arginfo_FcLangSetCopy)
	ZEND_FE(FcLangSetAdd, arginfo_FcLangSetAdd)
	ZEND_FE(FcLangSetDel, arginfo_FcLangSetDel)
	ZEND_FE(FcLangSetHasLang, arginfo_FcLangSetHasLang)
	ZEND_FE(FcLangSetCompare, arginfo_FcLangSetCompare)
	ZEND_FE(FcLangSetContains, arginfo_FcLangSetContains)
	ZEND_FE(FcLangSetEqual, arginfo_FcLangSetEqual)
	ZEND_FE(FcLangSetHash, arginfo_FcLangSetHash)
	ZEND_FE(FcLangSetGetLangs, arginfo_FcLangSetGetLangs)
	ZEND_FE(FcLangSetUnion, arginfo_FcLangSetUnion)
	ZEND_FE(FcLangSetSubtract, arginfo_FcLangSetSubtract)
	ZEND_FE(FcLangNormalize, arginfo_FcLangNormalize)
	ZEND_FE(FcLangGetCharSet, arginfo_FcLangGetCharSet)
	ZEND_FE(FcGetLangs, arginfo_FcGetLangs)
	ZEND_FE(FcGetDefaultLangs, arginfo_FcGetDefaultLangs)
	ZEND_FE(FcRangeCreateDouble, arginfo_FcRangeCreateDouble)
	ZEND_FE(FcRangeCreateInteger, arginfo_FcRangeCreateInteger)
	ZEND_FE(FcRangeDestroy, arginfo_FcRangeDestroy)
	ZEND_FE(FcRangeCopy, arginfo_FcRangeCopy)
	ZEND_FE(FcRangeGetDouble, arginfo_FcRangeGetDouble)
	ZEND_FE(FcWeightFromOpenType, arginfo_FcWeightFromOpenType)
	ZEND_FE(FcWeightToOpenType, arginfo_FcWeightToOpenType)
	ZEND_FE(FcWeightFromOpenTypeDouble, arginfo_FcWeightFromOpenTypeDouble)
	ZEND_FE(FcWeightToOpenTypeDouble, arginfo_FcWeightToOpenTypeDouble)
	ZEND_FE_END
};

static const zend_function_entry class_FcPattern_methods[] = {
	ZEND_ME(FcPattern, __construct, arginfo_class_FcPattern___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FcPattern, pointer, arginfo_class_FcPattern_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(FcPattern, fromPointer, arginfo_class_FcPattern_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_FcCharSet_methods[] = {
	ZEND_ME(FcCharSet, __construct, arginfo_class_FcCharSet___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FcCharSet, pointer, arginfo_class_FcCharSet_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(FcCharSet, fromPointer, arginfo_class_FcCharSet_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_FcLangSet_methods[] = {
	ZEND_ME(FcLangSet, __construct, arginfo_class_FcLangSet___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FcLangSet, pointer, arginfo_class_FcLangSet_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(FcLangSet, fromPointer, arginfo_class_FcLangSet_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_FcRange_methods[] = {
	ZEND_ME(FcRange, __construct, arginfo_class_FcRange___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FcRange, pointer, arginfo_class_FcRange_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(FcRange, fromPointer, arginfo_class_FcRange_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_FcPattern(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcPattern", class_FcPattern_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_FcCharSet(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcCharSet", class_FcCharSet_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_FcLangSet(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcLangSet", class_FcLangSet_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_FcRange(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcRange", class_FcRange_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_FcValue(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcValue", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_type_default_value;
	ZVAL_LONG(&property_type_default_value, 0);
	zend_string *property_type_name = zend_string_init("type", sizeof("type") - 1, 1);
	zend_declare_typed_property(class_entry, property_type_name, &property_type_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_type_name);

	zval property_u_default_value;
	ZVAL_NULL(&property_u_default_value);
	zend_string *property_u_name = zend_string_init("u", sizeof("u") - 1, 1);
	zend_declare_typed_property(class_entry, property_u_name, &property_u_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ANY));
	zend_string_release(property_u_name);

	return class_entry;
}

static zend_class_entry *register_class_FcMatrix(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcMatrix", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_xx_default_value;
	ZVAL_DOUBLE(&property_xx_default_value, 0.0);
	zend_string *property_xx_name = zend_string_init("xx", sizeof("xx") - 1, 1);
	zend_declare_typed_property(class_entry, property_xx_name, &property_xx_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_xx_name);

	zval property_xy_default_value;
	ZVAL_DOUBLE(&property_xy_default_value, 0.0);
	zend_string *property_xy_name = zend_string_init("xy", sizeof("xy") - 1, 1);
	zend_declare_typed_property(class_entry, property_xy_name, &property_xy_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_xy_name);

	zval property_yx_default_value;
	ZVAL_DOUBLE(&property_yx_default_value, 0.0);
	zend_string *property_yx_name = zend_string_init("yx", sizeof("yx") - 1, 1);
	zend_declare_typed_property(class_entry, property_yx_name, &property_yx_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_yx_name);

	zval property_yy_default_value;
	ZVAL_DOUBLE(&property_yy_default_value, 0.0);
	zend_string *property_yy_name = zend_string_init("yy", sizeof("yy") - 1, 1);
	zend_declare_typed_property(class_entry, property_yy_name, &property_yy_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_yy_name);

	return class_entry;
}

static zend_class_entry *register_class_FcPatternIter(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcPatternIter", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_dummy1_default_value;
	ZVAL_LONG(&property_dummy1_default_value, 0);
	zend_string *property_dummy1_name = zend_string_init("dummy1", sizeof("dummy1") - 1, 1);
	zend_declare_typed_property(class_entry, property_dummy1_name, &property_dummy1_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_dummy1_name);

	zval property_dummy2_default_value;
	ZVAL_LONG(&property_dummy2_default_value, 0);
	zend_string *property_dummy2_name = zend_string_init("dummy2", sizeof("dummy2") - 1, 1);
	zend_declare_typed_property(class_entry, property_dummy2_name, &property_dummy2_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_dummy2_name);

	return class_entry;
}

static zend_class_entry *register_class_FcObjectType(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcObjectType", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_object_default_value;
	ZVAL_NULL(&property_object_default_value);
	zend_string *property_object_name = zend_string_init("object", sizeof("object") - 1, 1);
	zend_declare_typed_property(class_entry, property_object_name, &property_object_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release(property_object_name);

	zval property_type_default_value;
	ZVAL_LONG(&property_type_default_value, 0);
	zend_string *property_type_name = zend_string_init("type", sizeof("type") - 1, 1);
	zend_declare_typed_property(class_entry, property_type_name, &property_type_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_type_name);

	return class_entry;
}

static zend_class_entry *register_class_FcConstant(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcConstant", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_name_default_value;
	ZVAL_NULL(&property_name_default_value);
	zend_string *property_name_name = zend_string_init("name", sizeof("name") - 1, 1);
	zend_declare_typed_property(class_entry, property_name_name, &property_name_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release(property_name_name);

	zval property_object_default_value;
	ZVAL_NULL(&property_object_default_value);
	zend_string *property_object_name = zend_string_init("object", sizeof("object") - 1, 1);
	zend_declare_typed_property(class_entry, property_object_name, &property_object_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release(property_object_name);

	zval property_value_default_value;
	ZVAL_LONG(&property_value_default_value, 0);
	zend_string *property_value_name = zend_string_init("value", sizeof("value") - 1, 1);
	zend_declare_typed_property(class_entry, property_value_name, &property_value_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_value_name);

	return class_entry;
}
