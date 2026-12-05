#include "runtime.h"
#include "../stubs/FcConfig_arginfo.h"

zend_class_entry *phpfc_ce_FcConfig;
zend_class_entry *phpfc_ce_FcFontSet;
zend_class_entry *phpfc_ce_FcObjectSet;
zend_class_entry *phpfc_ce_FcBlanks;
zend_class_entry *phpfc_ce_FcConfigFileInfoIter;

PHPFC_HANDLE_METHODS(FcConfig)
PHPFC_HANDLE_METHODS(FcFontSet)
PHPFC_HANDLE_METHODS(FcObjectSet)
PHPFC_HANDLE_METHODS(FcBlanks)

ZEND_STATIC_ASSERT(sizeof(FcConfigFileInfoIter) == 3 * sizeof(void *), "FcConfigFileInfoIter is three pointers");

/* FcFontSet fields, read from the native set each time PHP reads them. */
static zval *phpfc_font_set_read(zend_object *obj, zend_string *name, int type, void **cache_slot, zval *rv)
{
	FcFontSet *set = phpfc_handle_from(obj)->ptr;

	if (!PHPFC_PROBE_OFF("fontconfig-null-record") && set == NULL) {
		zend_value_error("FcFontSet holds NULL: it was destroyed, or made from address 0"); /* binding:fontconfig-null-record */
		return &EG(uninitialized_zval);
	}

	if (zend_string_equals_literal(name, "nfont")) {
		ZVAL_LONG(rv, set->nfont);
		return rv;
	}
	if (zend_string_equals_literal(name, "sfont")) {
		ZVAL_LONG(rv, set->sfont);
		return rv;
	}
	if (zend_string_equals_literal(name, "fonts")) {
		zval pattern;

		array_init_size(rv, set->nfont);
		for (int i = 0; i < set->nfont; i++) {
			phpfc_box(&pattern, set->fonts[i], phpfc_ce_FcPattern, obj);
			add_next_index_zval(rv, &pattern);
		}
		return rv;
	}
	return zend_std_read_property(obj, name, type, cache_slot, rv);
}

static void phpfc_string_or_null(zval *rv, const FcChar8 *s)
{
	if (s != NULL) {
		ZVAL_STRING(rv, (const char *) s);
	} else {
		ZVAL_NULL(rv);
	}
}

static void phpfc_file_info_iter_in(zval *iter, FcConfigFileInfoIter *out)
{
	void *fields[3];

	phpfc_iter_in(iter, fields, 3);
	memcpy(out, fields, sizeof(*out));
}

static void phpfc_file_info_iter_write(zval *iter, const FcConfigFileInfoIter *it)
{
	void *fields[3];

	memcpy(fields, it, sizeof(fields));
	phpfc_iter_write(iter, fields, 3);
}

ZEND_FUNCTION(FcBlanksCreate)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpfc_box_owned(return_value, FcBlanksCreate(), phpfc_ce_FcBlanks);
}

ZEND_FUNCTION(FcBlanksDestroy)
{
	zval *b;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(b, phpfc_ce_FcBlanks)
	ZEND_PARSE_PARAMETERS_END();

	FcBlanksDestroy(phpfc_handle_ptr(b));
	phpfc_destroyed(Z_OBJ_P(b));
}

ZEND_FUNCTION(FcBlanksAdd)
{
	zval *b;
	zend_long ucs4;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(b, phpfc_ce_FcBlanks)
		Z_PARAM_LONG(ucs4)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcBlanksAdd(phpfc_handle_ptr(b), (FcChar32) ucs4));
}

ZEND_FUNCTION(FcBlanksIsMember)
{
	zval *b;
	zend_long ucs4;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(b, phpfc_ce_FcBlanks)
		Z_PARAM_LONG(ucs4)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcBlanksIsMember(phpfc_handle_ptr(b), (FcChar32) ucs4));
}

ZEND_FUNCTION(FcConfigHome)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpfc_string_or_null(return_value, FcConfigHome());
}

ZEND_FUNCTION(FcConfigEnableHome)
{
	bool enable;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(enable)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcConfigEnableHome(enable ? FcTrue : FcFalse));
}

ZEND_FUNCTION(FcConfigGetFilename)
{
	zval *config;
	zend_string *url;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_PATH_STR_OR_NULL(url)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_owned_string(return_value, FcConfigGetFilename(phpfc_handle_ptr_or_null(config), url != NULL ? (const FcChar8 *) ZSTR_VAL(url) : NULL));
}

ZEND_FUNCTION(FcConfigFilename)
{
	zend_string *url;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR_OR_NULL(url)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_owned_string(return_value, FcConfigFilename(url != NULL ? (const FcChar8 *) ZSTR_VAL(url) : NULL));
}

ZEND_FUNCTION(FcConfigCreate)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpfc_box_owned(return_value, FcConfigCreate(), phpfc_ce_FcConfig);
}

ZEND_FUNCTION(FcConfigReference)
{
	zval *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcConfigReference(phpfc_handle_ptr_or_null(config)), phpfc_ce_FcConfig);
}

ZEND_FUNCTION(FcConfigSetCurrent)
{
	zval *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcConfigSetCurrent(phpfc_handle_ptr_or_null(config)));
}

ZEND_FUNCTION(FcConfigGetCurrent)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpfc_box(return_value, FcConfigGetCurrent(), phpfc_ce_FcConfig, NULL);
}

ZEND_FUNCTION(FcConfigUptoDate)
{
	zval *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcConfigUptoDate(phpfc_handle_ptr_or_null(config)));
}

ZEND_FUNCTION(FcConfigBuildFonts)
{
	zval *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcConfigBuildFonts(phpfc_handle_ptr_or_null(config)));
}

ZEND_FUNCTION(FcConfigGetFontDirs)
{
	zval *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcConfigGetFontDirs(phpfc_handle_ptr_or_null(config)), phpfc_ce_FcStrList);
}

ZEND_FUNCTION(FcConfigGetConfigDirs)
{
	zval *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcConfigGetConfigDirs(phpfc_handle_ptr_or_null(config)), phpfc_ce_FcStrList);
}

ZEND_FUNCTION(FcConfigGetConfigFiles)
{
	zval *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcConfigGetConfigFiles(phpfc_handle_ptr_or_null(config)), phpfc_ce_FcStrList);
}

ZEND_FUNCTION(FcConfigGetCache)
{
	zval *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_string_or_null(return_value, FcConfigGetCache(phpfc_handle_ptr_or_null(config)));
}

ZEND_FUNCTION(FcConfigGetBlanks)
{
	zval *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box(return_value, FcConfigGetBlanks(phpfc_handle_ptr_or_null(config)), phpfc_ce_FcBlanks, config != NULL ? Z_OBJ_P(config) : NULL);
}

ZEND_FUNCTION(FcConfigGetCacheDirs)
{
	zval *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcConfigGetCacheDirs(phpfc_handle_ptr_or_null(config)), phpfc_ce_FcStrList);
}

ZEND_FUNCTION(FcConfigGetRescanInterval)
{
	zval *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(FcConfigGetRescanInterval(phpfc_handle_ptr_or_null(config)));
}

ZEND_FUNCTION(FcConfigSetRescanInterval)
{
	zval *config;
	zend_long interval;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_LONG(interval)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcConfigSetRescanInterval(phpfc_handle_ptr_or_null(config), (int) interval));
}

ZEND_FUNCTION(FcConfigGetFonts)
{
	zval *config;
	zend_long set;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_LONG(set)
	ZEND_PARSE_PARAMETERS_END();

	/* fontconfig answers config->fonts[set], an array of FcSetApplication + 1 sets. */
	if (!PHPFC_PROBE_OFF("fontconfig-set-name") && (set < FcSetSystem || set > FcSetApplication)) {
		zend_argument_value_error(2, "must be FcSetSystem or FcSetApplication"); /* binding:fontconfig-set-name */
		RETURN_THROWS();
	}
	phpfc_box(return_value, FcConfigGetFonts(phpfc_handle_ptr_or_null(config), (FcSetName) set), phpfc_ce_FcFontSet, config != NULL ? Z_OBJ_P(config) : NULL);
}

ZEND_FUNCTION(FcConfigAppFontClear)
{
	zval *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	FcConfigAppFontClear(phpfc_handle_ptr_or_null(config));
}

ZEND_FUNCTION(FcConfigSubstituteWithPat)
{
	zval *config, *p, *p_pat;
	zend_long kind;
	FcPattern *pattern;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(p_pat, phpfc_ce_FcPattern)
		Z_PARAM_LONG(kind)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 2);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcConfigSubstituteWithPat(phpfc_handle_ptr_or_null(config), pattern, phpfc_handle_ptr_or_null(p_pat), (FcMatchKind) kind));
}

ZEND_FUNCTION(FcConfigGetSysRoot)
{
	zval *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_string_or_null(return_value, FcConfigGetSysRoot(phpfc_handle_ptr_or_null(config)));
}

ZEND_FUNCTION(FcConfigSetSysRoot)
{
	zval *config;
	zend_string *sysroot;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_PATH_STR_OR_NULL(sysroot)
	ZEND_PARSE_PARAMETERS_END();

	FcConfigSetSysRoot(phpfc_handle_ptr_or_null(config), sysroot != NULL ? (const FcChar8 *) ZSTR_VAL(sysroot) : NULL);
}

ZEND_FUNCTION(FcConfigFileInfoIterInit)
{
	zval *config, *iter;
	FcConfigFileInfoIter it;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_OBJECT_OF_CLASS(iter, phpfc_ce_FcConfigFileInfoIter)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_file_info_iter_in(iter, &it);
	FcConfigFileInfoIterInit(phpfc_handle_ptr_or_null(config), &it);
	phpfc_file_info_iter_write(iter, &it);
}

ZEND_FUNCTION(FcConfigFileInfoIterNext)
{
	zval *config, *iter;
	FcConfigFileInfoIter it;
	FcBool more;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_OBJECT_OF_CLASS(iter, phpfc_ce_FcConfigFileInfoIter)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_file_info_iter_in(iter, &it);
	more = FcConfigFileInfoIterNext(phpfc_handle_ptr_or_null(config), &it);
	phpfc_file_info_iter_write(iter, &it);
	RETURN_BOOL(more);
}

ZEND_FUNCTION(FcConfigFileInfoIterGet)
{
	zval *config, *iter, *name, *description, *enabled, copied;
	FcConfigFileInfoIter it;
	FcChar8 *n = NULL, *d = NULL;
	FcBool e = FcFalse, found;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_OBJECT_OF_CLASS(iter, phpfc_ce_FcConfigFileInfoIter)
		Z_PARAM_ZVAL(name)
		Z_PARAM_ZVAL(description)
		Z_PARAM_ZVAL(enabled)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_file_info_iter_in(iter, &it);
	found = FcConfigFileInfoIterGet(phpfc_handle_ptr_or_null(config), &it, &n, &d, &e);
	phpfc_owned_string(&copied, found ? n : NULL);
	ZEND_TRY_ASSIGN_REF_TMP(name, &copied);
	phpfc_owned_string(&copied, found ? d : NULL);
	ZEND_TRY_ASSIGN_REF_TMP(description, &copied);
	if (found) {
		ZEND_TRY_ASSIGN_REF_BOOL(enabled, e != FcFalse);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(enabled);
	}
	RETURN_BOOL(found);
}

ZEND_FUNCTION(FcConfigParseAndLoad)
{
	zval *config;
	zend_string *file;
	bool complain;
	FcConfig *c;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(config, phpfc_ce_FcConfig)
		Z_PARAM_PATH_STR(file)
		Z_PARAM_BOOL(complain)
	ZEND_PARSE_PARAMETERS_END();

	c = phpfc_live(config, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcConfigParseAndLoad(c, (const FcChar8 *) ZSTR_VAL(file), complain ? FcTrue : FcFalse));
}

ZEND_FUNCTION(FcInitLoadConfigAndFonts)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpfc_box_owned(return_value, FcInitLoadConfigAndFonts(), phpfc_ce_FcConfig);
}

ZEND_FUNCTION(FcInitLoadConfig)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpfc_box_owned(return_value, FcInitLoadConfig(), phpfc_ce_FcConfig);
}

ZEND_FUNCTION(FcInit)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_BOOL(FcInit());
}

ZEND_FUNCTION(FcFini)
{
	ZEND_PARSE_PARAMETERS_NONE();

	FcFini();
}

ZEND_FUNCTION(FcGetVersion)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(FcGetVersion());
}

ZEND_FUNCTION(FcInitReinitialize)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_BOOL(FcInitReinitialize());
}

ZEND_FUNCTION(FcInitBringUptoDate)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_BOOL(FcInitBringUptoDate());
}

ZEND_FUNCTION(FcConfigDestroy)
{
	zval *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	FcConfigDestroy(phpfc_handle_ptr(config));
	phpfc_destroyed(Z_OBJ_P(config));
}

ZEND_FUNCTION(FcConfigAppFontAddFile)
{
	zval *config;
	zend_string *file;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_PATH_STR(file)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcConfigAppFontAddFile(phpfc_handle_ptr_or_null(config), (const FcChar8 *) ZSTR_VAL(file)));
}

ZEND_FUNCTION(FcConfigAppFontAddDir)
{
	zval *config;
	zend_string *dir;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_PATH_STR(dir)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcConfigAppFontAddDir(phpfc_handle_ptr_or_null(config), (const FcChar8 *) ZSTR_VAL(dir)));
}

ZEND_FUNCTION(FcConfigParseAndLoadFromMemory)
{
	zval *config;
	zend_string *buffer;
	bool complain;
	FcConfig *c;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(config, phpfc_ce_FcConfig)
		Z_PARAM_STR(buffer)
		Z_PARAM_BOOL(complain)
	ZEND_PARSE_PARAMETERS_END();

	c = phpfc_live(config, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcConfigParseAndLoadFromMemory(c, (const FcChar8 *) ZSTR_VAL(buffer), complain ? FcTrue : FcFalse));
}

ZEND_FUNCTION(FcConfigSubstitute)
{
	zval *config, *p;
	zend_long kind;
	FcPattern *pattern;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_LONG(kind)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 2);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcConfigSubstitute(phpfc_handle_ptr_or_null(config), pattern, (FcMatchKind) kind));
}

ZEND_FUNCTION(FcDefaultSubstitute)
{
	zval *pattern;
	FcPattern *p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(pattern, phpfc_ce_FcPattern)
	ZEND_PARSE_PARAMETERS_END();

	p = phpfc_live(pattern, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	FcDefaultSubstitute(p);
}

ZEND_FUNCTION(FcFontMatch)
{
	zval *config, *p, *result;
	FcResult r = FcResultNoMatch;
	FcPattern *pattern, *match;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_ZVAL(result)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 2);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	match = FcFontMatch(phpfc_handle_ptr_or_null(config), pattern, &r);
	ZEND_TRY_ASSIGN_REF_LONG(result, r);
	phpfc_box_owned(return_value, match, phpfc_ce_FcPattern);
}

ZEND_FUNCTION(FcFontSort)
{
	zval *config, *p, *csp, *result, coverage;
	bool trim;
	FcResult r = FcResultNoMatch;
	FcCharSet *cs = NULL;
	FcPattern *pattern;
	FcFontSet *set;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_BOOL(trim)
		Z_PARAM_ZVAL(csp)
		Z_PARAM_ZVAL(result)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 2);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	set = FcFontSort(phpfc_handle_ptr_or_null(config), pattern, trim, &cs, &r);
	phpfc_box_owned(&coverage, cs, phpfc_ce_FcCharSet);
	ZEND_TRY_ASSIGN_REF_TMP(csp, &coverage);
	ZEND_TRY_ASSIGN_REF_LONG(result, r);
	phpfc_box_owned(return_value, set, phpfc_ce_FcFontSet);
}

ZEND_FUNCTION(FcFontSetCreate)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpfc_box_owned(return_value, FcFontSetCreate(), phpfc_ce_FcFontSet);
}

ZEND_FUNCTION(FcFontSetAdd)
{
	zval *s, *font;
	FcFontSet *set;
	FcPattern *pattern;
	FcBool added;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(s, phpfc_ce_FcFontSet)
		Z_PARAM_OBJECT_OF_CLASS(font, phpfc_ce_FcPattern)
	ZEND_PARSE_PARAMETERS_END();

	set = phpfc_live(s, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	pattern = phpfc_handle_ptr(font);
	added = FcFontSetAdd(set, pattern);
	if (added && pattern != NULL) {
		phpfc_adopt(Z_OBJ_P(font), Z_OBJ_P(s));
	}
	RETURN_BOOL(added);
}

ZEND_FUNCTION(FcFontSetPrint)
{
	zval *s;
	FcFontSet *set;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(s, phpfc_ce_FcFontSet)
	ZEND_PARSE_PARAMETERS_END();

	set = phpfc_live(s, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	FcFontSetPrint(set);
}

ZEND_FUNCTION(FcFontSetDestroy)
{
	zval *s;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(s, phpfc_ce_FcFontSet)
	ZEND_PARSE_PARAMETERS_END();

	FcFontSetDestroy(phpfc_handle_ptr(s));
	phpfc_destroyed(Z_OBJ_P(s));
}

ZEND_FUNCTION(FcFontSetList)
{
	zval *config, *sets, *p, *os;
	zend_long nsets;
	FcFontSet **native;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_ARRAY(sets)
		Z_PARAM_LONG(nsets)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(os, phpfc_ce_FcObjectSet)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_font_sets(Z_ARRVAL_P(sets), nsets, 2);
	if (native == NULL) {
		RETURN_THROWS();
	}
	phpfc_box_owned(return_value,
		FcFontSetList(phpfc_handle_ptr_or_null(config), native, (int) nsets, phpfc_handle_ptr(p), phpfc_handle_ptr_or_null(os)),
		phpfc_ce_FcFontSet);
	efree(native);
}

ZEND_FUNCTION(FcFontSetMatch)
{
	zval *config, *sets, *p, *result;
	zend_long nsets;
	FcFontSet **native;
	FcPattern *pattern, *match;
	FcResult r = FcResultNoMatch;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_ARRAY(sets)
		Z_PARAM_LONG(nsets)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_ZVAL(result)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 4);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	native = phpfc_font_sets(Z_ARRVAL_P(sets), nsets, 2);
	if (native == NULL) {
		RETURN_THROWS();
	}
	match = FcFontSetMatch(phpfc_handle_ptr_or_null(config), native, (int) nsets, pattern, &r);
	efree(native);
	ZEND_TRY_ASSIGN_REF_LONG(result, r);
	phpfc_box_owned(return_value, match, phpfc_ce_FcPattern);
}

ZEND_FUNCTION(FcFontRenderPrepare)
{
	zval *config, *pat, *font;
	FcPattern *p, *f;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_OBJECT_OF_CLASS(pat, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS(font, phpfc_ce_FcPattern)
	ZEND_PARSE_PARAMETERS_END();

	p = phpfc_live(pat, 2);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	f = phpfc_live(font, 3);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpfc_box_owned(return_value, FcFontRenderPrepare(phpfc_handle_ptr_or_null(config), p, f), phpfc_ce_FcPattern);
}

ZEND_FUNCTION(FcFontSetSort)
{
	zval *config, *sets, *p, *csp, *result, coverage;
	zend_long nsets;
	bool trim;
	FcFontSet **native, *set;
	FcPattern *pattern;
	FcCharSet *cs = NULL;
	FcResult r = FcResultNoMatch;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_ARRAY(sets)
		Z_PARAM_LONG(nsets)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_BOOL(trim)
		Z_PARAM_ZVAL(csp)
		Z_PARAM_ZVAL(result)
	ZEND_PARSE_PARAMETERS_END();

	pattern = phpfc_live(p, 4);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	native = phpfc_font_sets(Z_ARRVAL_P(sets), nsets, 2);
	if (native == NULL) {
		RETURN_THROWS();
	}
	set = FcFontSetSort(phpfc_handle_ptr_or_null(config), native, (int) nsets, pattern, trim ? FcTrue : FcFalse, &cs, &r);
	efree(native);
	phpfc_box_owned(&coverage, cs, phpfc_ce_FcCharSet);
	ZEND_TRY_ASSIGN_REF_TMP(csp, &coverage);
	ZEND_TRY_ASSIGN_REF_LONG(result, r);
	phpfc_box_owned(return_value, set, phpfc_ce_FcFontSet);
}

ZEND_FUNCTION(FcFontSetSortDestroy)
{
	zval *fs;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(fs, phpfc_ce_FcFontSet)
	ZEND_PARSE_PARAMETERS_END();

	FcFontSetSortDestroy(phpfc_handle_ptr(fs));
	phpfc_destroyed(Z_OBJ_P(fs));
}

ZEND_FUNCTION(FcObjectSetCreate)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpfc_box_owned(return_value, FcObjectSetCreate(), phpfc_ce_FcObjectSet);
}

ZEND_FUNCTION(FcObjectSetAdd)
{
	zval *os;
	zend_string *object;
	FcObjectSet *set;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(os, phpfc_ce_FcObjectSet)
		Z_PARAM_PATH_STR(object)
	ZEND_PARSE_PARAMETERS_END();

	set = phpfc_live(os, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcObjectSetAdd(set, ZSTR_VAL(object)));
}

ZEND_FUNCTION(FcObjectSetDestroy)
{
	zval *os;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(os, phpfc_ce_FcObjectSet)
	ZEND_PARSE_PARAMETERS_END();

	FcObjectSetDestroy(phpfc_handle_ptr(os));
	phpfc_destroyed(Z_OBJ_P(os));
}

ZEND_FUNCTION(FcFontList)
{
	zval *config, *p, *os;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_OBJECT_OF_CLASS(p, phpfc_ce_FcPattern)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(os, phpfc_ce_FcObjectSet)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value,
		FcFontList(phpfc_handle_ptr_or_null(config), phpfc_handle_ptr(p), phpfc_handle_ptr_or_null(os)),
		phpfc_ce_FcFontSet);
}

void phpfc_register_FcConfig(int module_number)
{
	(void) module_number;
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	phpfc_ce_FcConfig = register_class_FcConfig();
	phpfc_handle_setup(phpfc_ce_FcConfig, NULL);
	phpfc_ce_FcFontSet = register_class_FcFontSet();
	phpfc_handle_setup(phpfc_ce_FcFontSet, phpfc_font_set_read);
	phpfc_ce_FcObjectSet = register_class_FcObjectSet();
	phpfc_handle_setup(phpfc_ce_FcObjectSet, NULL);
	phpfc_ce_FcBlanks = register_class_FcBlanks();
	phpfc_handle_setup(phpfc_ce_FcBlanks, NULL);
	phpfc_ce_FcConfigFileInfoIter = register_class_FcConfigFileInfoIter();
}
