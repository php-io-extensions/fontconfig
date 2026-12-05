#include "runtime.h"
#include <fontconfig/fcfreetype.h>
#include "../stubs/FcFreeType_arginfo.h"

zend_class_entry *phpfc_ce_FT_Face;

ZEND_FUNCTION(FcFreeTypeCharIndex)
{
	zval *face;
	zend_long ucs4;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(face, phpfc_ce_FT_Face)
		Z_PARAM_LONG(ucs4)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(FcFreeTypeCharIndex(phpfc_ft_face_ptr(face), (FcChar32) ucs4));
}

ZEND_FUNCTION(FcFreeTypeCharSetAndSpacing)
{
	zval *face, *blanks, *spacing;
	FT_Face native;
	int s = 0;
	FcCharSet *charset;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(face, phpfc_ce_FT_Face)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(blanks, phpfc_ce_FcBlanks)
		Z_PARAM_ZVAL(spacing)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live_ft_face(face, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	charset = FcFreeTypeCharSetAndSpacing(native, phpfc_handle_ptr_or_null(blanks), &s);
	ZEND_TRY_ASSIGN_REF_LONG(spacing, s);
	phpfc_box_owned(return_value, charset, phpfc_ce_FcCharSet);
}

ZEND_FUNCTION(FcFreeTypeCharSet)
{
	zval *face, *blanks;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(face, phpfc_ce_FT_Face)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(blanks, phpfc_ce_FcBlanks)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcFreeTypeCharSet(phpfc_ft_face_ptr(face), phpfc_handle_ptr_or_null(blanks)), phpfc_ce_FcCharSet);
}

ZEND_FUNCTION(FcPatternGetFTFace)
{
	zval *p, *f, boxed;
	zend_string *object;
	zend_long n;
	FT_Face face = NULL;
	FcResult result;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_LONG(n)
		Z_PARAM_ZVAL(f)
	ZEND_PARSE_PARAMETERS_END();

	result = FcPatternGetFTFace(phpfc_handle_ptr(p), ZSTR_VAL(object), (int) n, &face);
	phpfc_ft_face_box(&boxed, result == FcResultMatch ? face : NULL);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	ZEND_TRY_ASSIGN_REF_TMP(f, &boxed);
	RETURN_LONG(result);
}

ZEND_FUNCTION(FcPatternAddFTFace)
{
	zval *p, *f;
	zend_string *object;
	FcPattern *pattern;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_PATH_STR(object)
		Z_PARAM_OBJECT_OF_CLASS(f, phpfc_ce_FT_Face)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcPatternAddFTFace(pattern, ZSTR_VAL(object), phpfc_ft_face_ptr(f)));
}

ZEND_FUNCTION(FcFreeTypeQueryFace)
{
	zval *face, *blanks;
	zend_string *file;
	zend_long id;
	FT_Face native;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(face, phpfc_ce_FT_Face)
		Z_PARAM_PATH_STR(file)
		Z_PARAM_LONG(id)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(blanks, phpfc_ce_FcBlanks)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live_ft_face(face, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpfc_box_owned(return_value, FcFreeTypeQueryFace(native, (const FcChar8 *) ZSTR_VAL(file), (unsigned int) id,
		phpfc_handle_ptr_or_null(blanks)), phpfc_ce_FcPattern);
}

void phpfc_register_FcFreeType(int module_number)
{
	(void) module_number;
	/* ZEND_MOD_OPTIONAL("freetype") starts ext-freetype first when it is loaded. Without it no FT_Face
	 * exists, so the fcfreetype calls are not registered. */
	phpfc_ce_FT_Face = zend_hash_str_find_ptr(CG(class_table), ZEND_STRL("ft_face"));
	if (phpfc_ce_FT_Face == NULL) {
		return;
	}
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}
