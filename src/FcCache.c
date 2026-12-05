#include "runtime.h"
/* FcFreeTypeQuery and FcFreeTypeQueryAll take a file, not an FT_Face; fontconfig.h declares them at 2.15.0,
 * fcfreetype.h from 2.18.0. */
#include <fontconfig/fcfreetype.h>
#include <sys/stat.h>
#include "../stubs/FcCache_arginfo.h"

zend_class_entry *phpfc_ce_FcCache;
zend_class_entry *phpfc_ce_FcAtomic;
zend_class_entry *phpfc_ce_FcFileCache;

PHPFC_HANDLE_METHODS(FcCache)
PHPFC_HANDLE_METHODS(FcAtomic)
PHPFC_HANDLE_METHODS(FcFileCache)

/* A struct stat as an array keyed by its field names. */
static void phpfc_stat_out(zval *rv, const struct stat *st)
{
	array_init_size(rv, 13);
	add_assoc_long(rv, "st_dev", (zend_long) st->st_dev);
	add_assoc_long(rv, "st_ino", (zend_long) st->st_ino);
	add_assoc_long(rv, "st_mode", (zend_long) st->st_mode);
	add_assoc_long(rv, "st_nlink", (zend_long) st->st_nlink);
	add_assoc_long(rv, "st_uid", (zend_long) st->st_uid);
	add_assoc_long(rv, "st_gid", (zend_long) st->st_gid);
	add_assoc_long(rv, "st_rdev", (zend_long) st->st_rdev);
	add_assoc_long(rv, "st_size", (zend_long) st->st_size);
	add_assoc_long(rv, "st_blksize", (zend_long) st->st_blksize);
	add_assoc_long(rv, "st_blocks", (zend_long) st->st_blocks);
	add_assoc_long(rv, "st_atime", (zend_long) st->st_atime);
	add_assoc_long(rv, "st_mtime", (zend_long) st->st_mtime);
	add_assoc_long(rv, "st_ctime", (zend_long) st->st_ctime);
}

/* A string fontconfig keeps, copied, or null. */
static void phpfc_kept_string(zval *rv, const FcChar8 *s)
{
	if (s == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	ZVAL_STRING(rv, (const char *) s);
}

ZEND_FUNCTION(FcCacheDir)
{
	zval *c;
	FcCache *cache;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(c, phpfc_ce_FcCache)
	ZEND_PARSE_PARAMETERS_END();

	cache = phpfc_live(c, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpfc_kept_string(return_value, FcCacheDir(cache));
}

ZEND_FUNCTION(FcCacheCopySet)
{
	zval *c;
	FcCache *cache;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(c, phpfc_ce_FcCache)
	ZEND_PARSE_PARAMETERS_END();

	cache = phpfc_live(c, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpfc_box_owned(return_value, FcCacheCopySet(cache), phpfc_ce_FcFontSet);
}

ZEND_FUNCTION(FcCacheSubdir)
{
	zval *c;
	zend_long i;
	FcCache *cache;
	int count;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(c, phpfc_ce_FcCache)
		Z_PARAM_LONG(i)
	ZEND_PARSE_PARAMETERS_END();

	cache = phpfc_live(c, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	/* fontconfig answers the cache's directory i with no check of i. */
	count = FcCacheNumSubdir(cache);
	if (!PHPFC_PROBE_OFF("fontconfig-cache-subdir") && (i < 0 || i >= count)) {
		zend_argument_value_error(2, "must be below FcCacheNumSubdir($c), which is %d", count); /* binding:fontconfig-cache-subdir */
		RETURN_THROWS();
	}
	phpfc_kept_string(return_value, FcCacheSubdir(cache, (int) i));
}

ZEND_FUNCTION(FcCacheNumSubdir)
{
	zval *c;
	FcCache *cache;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(c, phpfc_ce_FcCache)
	ZEND_PARSE_PARAMETERS_END();

	cache = phpfc_live(c, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(FcCacheNumSubdir(cache));
}

ZEND_FUNCTION(FcCacheNumFont)
{
	zval *c;
	FcCache *cache;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(c, phpfc_ce_FcCache)
	ZEND_PARSE_PARAMETERS_END();

	cache = phpfc_live(c, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(FcCacheNumFont(cache));
}

ZEND_FUNCTION(FcDirCacheUnlink)
{
	zend_string *dir;
	zval *config;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(dir)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcDirCacheUnlink((const FcChar8 *) ZSTR_VAL(dir), phpfc_handle_ptr_or_null(config)));
}

ZEND_FUNCTION(FcDirCacheValid)
{
	zend_string *cache_file;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(cache_file)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcDirCacheValid((const FcChar8 *) ZSTR_VAL(cache_file)));
}

ZEND_FUNCTION(FcDirCacheClean)
{
	zend_string *cache_dir;
	bool verbose;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(cache_dir)
		Z_PARAM_BOOL(verbose)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcDirCacheClean((const FcChar8 *) ZSTR_VAL(cache_dir), verbose ? FcTrue : FcFalse));
}

ZEND_FUNCTION(FcCacheCreateTagFile)
{
	zval *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	FcCacheCreateTagFile(phpfc_handle_ptr_or_null(config));
}

ZEND_FUNCTION(FcDirCacheCreateUUID)
{
	zend_string *dir;
	bool force;
	zval *config;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_PATH_STR(dir)
		Z_PARAM_BOOL(force)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcDirCacheCreateUUID((FcChar8 *) ZSTR_VAL(dir), force ? FcTrue : FcFalse, phpfc_handle_ptr_or_null(config)));
}

ZEND_FUNCTION(FcDirCacheDeleteUUID)
{
	zend_string *dir;
	zval *config;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(dir)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcDirCacheDeleteUUID((const FcChar8 *) ZSTR_VAL(dir), phpfc_handle_ptr_or_null(config)));
}

ZEND_FUNCTION(FcFileIsDir)
{
	zend_string *file;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(file)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcFileIsDir((const FcChar8 *) ZSTR_VAL(file)));
}

ZEND_FUNCTION(FcFileScan)
{
	zval *set, *dirs, *cache, *blanks;
	zend_string *file;
	bool force;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJECT_OF_CLASS(set, phpfc_ce_FcFontSet)
		Z_PARAM_OBJECT_OF_CLASS(dirs, phpfc_ce_FcStrSet)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(cache, phpfc_ce_FcFileCache)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(blanks, phpfc_ce_FcBlanks)
		Z_PARAM_PATH_STR(file)
		Z_PARAM_BOOL(force)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcFileScan(phpfc_handle_ptr(set), phpfc_handle_ptr(dirs), phpfc_handle_ptr_or_null(cache),
		phpfc_handle_ptr_or_null(blanks), (const FcChar8 *) ZSTR_VAL(file), force ? FcTrue : FcFalse));
}

ZEND_FUNCTION(FcDirScan)
{
	zval *set, *dirs, *cache, *blanks;
	zend_string *dir;
	bool force;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJECT_OF_CLASS(set, phpfc_ce_FcFontSet)
		Z_PARAM_OBJECT_OF_CLASS(dirs, phpfc_ce_FcStrSet)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(cache, phpfc_ce_FcFileCache)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(blanks, phpfc_ce_FcBlanks)
		Z_PARAM_PATH_STR(dir)
		Z_PARAM_BOOL(force)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcDirScan(phpfc_handle_ptr(set), phpfc_handle_ptr(dirs), phpfc_handle_ptr_or_null(cache),
		phpfc_handle_ptr_or_null(blanks), (const FcChar8 *) ZSTR_VAL(dir), force ? FcTrue : FcFalse));
}

ZEND_FUNCTION(FcDirSave)
{
	zval *set, *dirs;
	zend_string *dir;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(set, phpfc_ce_FcFontSet)
		Z_PARAM_OBJECT_OF_CLASS(dirs, phpfc_ce_FcStrSet)
		Z_PARAM_PATH_STR(dir)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(FcDirSave(phpfc_handle_ptr(set), phpfc_handle_ptr(dirs), (const FcChar8 *) ZSTR_VAL(dir)));
}

ZEND_FUNCTION(FcDirCacheLoad)
{
	zend_string *dir;
	zval *config, *cache_file, name;
	FcChar8 *file = NULL;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_PATH_STR(dir)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
		Z_PARAM_ZVAL(cache_file)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcDirCacheLoad((const FcChar8 *) ZSTR_VAL(dir), phpfc_handle_ptr_or_null(config), &file), phpfc_ce_FcCache);
	phpfc_owned_string(&name, file);
	ZEND_TRY_ASSIGN_REF_TMP(cache_file, &name);
}

ZEND_FUNCTION(FcDirCacheRescan)
{
	zend_string *dir;
	zval *config;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(dir)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcDirCacheRescan((const FcChar8 *) ZSTR_VAL(dir), phpfc_handle_ptr_or_null(config)), phpfc_ce_FcCache);
}

ZEND_FUNCTION(FcDirCacheRead)
{
	zend_string *dir;
	bool force;
	zval *config;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_PATH_STR(dir)
		Z_PARAM_BOOL(force)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config, phpfc_ce_FcConfig)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcDirCacheRead((const FcChar8 *) ZSTR_VAL(dir), force ? FcTrue : FcFalse,
		phpfc_handle_ptr_or_null(config)), phpfc_ce_FcCache);
}

ZEND_FUNCTION(FcDirCacheLoadFile)
{
	zend_string *cache_file;
	zval *file_stat, fields;
	struct stat st;
	FcCache *cache;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(cache_file)
		Z_PARAM_ZVAL(file_stat)
	ZEND_PARSE_PARAMETERS_END();

	memset(&st, 0, sizeof(st));
	cache = FcDirCacheLoadFile((const FcChar8 *) ZSTR_VAL(cache_file), &st);
	if (cache != NULL) {
		phpfc_stat_out(&fields, &st);
		ZEND_TRY_ASSIGN_REF_TMP(file_stat, &fields);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(file_stat);
	}
	phpfc_box_owned(return_value, cache, phpfc_ce_FcCache);
}

ZEND_FUNCTION(FcDirCacheUnload)
{
	zval *cache;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(cache, phpfc_ce_FcCache)
	ZEND_PARSE_PARAMETERS_END();

	FcDirCacheUnload(phpfc_handle_ptr(cache));
	phpfc_destroyed(Z_OBJ_P(cache));
}

ZEND_FUNCTION(FcFreeTypeQuery)
{
	zend_string *file;
	zend_long id;
	zval *blanks, *count;
	int faces = 0;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_PATH_STR(file)
		Z_PARAM_LONG(id)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(blanks, phpfc_ce_FcBlanks)
		Z_PARAM_ZVAL(count)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcFreeTypeQuery((const FcChar8 *) ZSTR_VAL(file), (unsigned int) id,
		phpfc_handle_ptr_or_null(blanks), &faces), phpfc_ce_FcPattern);
	ZEND_TRY_ASSIGN_REF_LONG(count, faces);
}

ZEND_FUNCTION(FcFreeTypeQueryAll)
{
	zend_string *file;
	zend_long id;
	zval *blanks, *count, *set;
	int faces = 0;
	unsigned int made;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_PATH_STR(file)
		Z_PARAM_LONG(id)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(blanks, phpfc_ce_FcBlanks)
		Z_PARAM_ZVAL(count)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(set, phpfc_ce_FcFontSet)
	ZEND_PARSE_PARAMETERS_END();

	made = FcFreeTypeQueryAll((const FcChar8 *) ZSTR_VAL(file), (unsigned int) id, phpfc_handle_ptr_or_null(blanks),
		&faces, phpfc_handle_ptr_or_null(set));
	ZEND_TRY_ASSIGN_REF_LONG(count, faces);
	RETURN_LONG(made);
}

ZEND_FUNCTION(FcAtomicCreate)
{
	zend_string *file;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(file)
	ZEND_PARSE_PARAMETERS_END();

	phpfc_box_owned(return_value, FcAtomicCreate((const FcChar8 *) ZSTR_VAL(file)), phpfc_ce_FcAtomic);
}

ZEND_FUNCTION(FcAtomicLock)
{
	zval *atomic;
	FcAtomic *native;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(atomic, phpfc_ce_FcAtomic)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live(atomic, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcAtomicLock(native));
}

ZEND_FUNCTION(FcAtomicNewFile)
{
	zval *atomic;
	FcAtomic *native;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(atomic, phpfc_ce_FcAtomic)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live(atomic, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpfc_kept_string(return_value, FcAtomicNewFile(native));
}

ZEND_FUNCTION(FcAtomicOrigFile)
{
	zval *atomic;
	FcAtomic *native;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(atomic, phpfc_ce_FcAtomic)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live(atomic, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpfc_kept_string(return_value, FcAtomicOrigFile(native));
}

ZEND_FUNCTION(FcAtomicReplaceOrig)
{
	zval *atomic;
	FcAtomic *native;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(atomic, phpfc_ce_FcAtomic)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live(atomic, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(FcAtomicReplaceOrig(native));
}

ZEND_FUNCTION(FcAtomicDeleteNew)
{
	zval *atomic;
	FcAtomic *native;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(atomic, phpfc_ce_FcAtomic)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live(atomic, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	FcAtomicDeleteNew(native);
}

ZEND_FUNCTION(FcAtomicUnlock)
{
	zval *atomic;
	FcAtomic *native;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(atomic, phpfc_ce_FcAtomic)
	ZEND_PARSE_PARAMETERS_END();

	native = phpfc_live(atomic, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	FcAtomicUnlock(native);
}

ZEND_FUNCTION(FcAtomicDestroy)
{
	zval *atomic;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(atomic, phpfc_ce_FcAtomic)
	ZEND_PARSE_PARAMETERS_END();

	FcAtomicDestroy(phpfc_handle_ptr(atomic));
	phpfc_destroyed(Z_OBJ_P(atomic));
}

void phpfc_register_FcCache(int module_number)
{
	(void) module_number;
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	phpfc_ce_FcCache = register_class_FcCache();
	phpfc_handle_setup(phpfc_ce_FcCache, NULL);
	phpfc_ce_FcAtomic = register_class_FcAtomic();
	phpfc_handle_setup(phpfc_ce_FcAtomic, NULL);
	phpfc_ce_FcFileCache = register_class_FcFileCache();
	phpfc_handle_setup(phpfc_ce_FcFileCache, NULL);
}
