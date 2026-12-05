/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 5d862a1daab9457cf24983551fa9dd77e714e465 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcFreeTypeCharIndex, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, face, FT_Face, 0)
	ZEND_ARG_TYPE_INFO(0, ucs4, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcFreeTypeCharSetAndSpacing, 0, 3, FcCharSet, 1)
	ZEND_ARG_OBJ_INFO(0, face, FT_Face, 0)
	ZEND_ARG_OBJ_INFO(0, blanks, FcBlanks, 1)
	ZEND_ARG_TYPE_INFO(1, spacing, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcFreeTypeCharSet, 0, 2, FcCharSet, 1)
	ZEND_ARG_OBJ_INFO(0, face, FT_Face, 0)
	ZEND_ARG_OBJ_INFO(0, blanks, FcBlanks, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternGetFTFace, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, f, FT_Face, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcPatternAddFTFace, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, f, FT_Face, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcFreeTypeQueryFace, 0, 4, FcPattern, 1)
	ZEND_ARG_OBJ_INFO(0, face, FT_Face, 0)
	ZEND_ARG_TYPE_INFO(0, file, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, blanks, FcBlanks, 1)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(FcFreeTypeCharIndex);
ZEND_FUNCTION(FcFreeTypeCharSetAndSpacing);
ZEND_FUNCTION(FcFreeTypeCharSet);
ZEND_FUNCTION(FcPatternGetFTFace);
ZEND_FUNCTION(FcPatternAddFTFace);
ZEND_FUNCTION(FcFreeTypeQueryFace);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(FcFreeTypeCharIndex, arginfo_FcFreeTypeCharIndex)
	ZEND_FE(FcFreeTypeCharSetAndSpacing, arginfo_FcFreeTypeCharSetAndSpacing)
	ZEND_FE(FcFreeTypeCharSet, arginfo_FcFreeTypeCharSet)
	ZEND_FE(FcPatternGetFTFace, arginfo_FcPatternGetFTFace)
	ZEND_FE(FcPatternAddFTFace, arginfo_FcPatternAddFTFace)
	ZEND_FE(FcFreeTypeQueryFace, arginfo_FcFreeTypeQueryFace)
	ZEND_FE_END
};
