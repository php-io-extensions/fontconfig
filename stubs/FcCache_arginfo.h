/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: eccf1a0663f482dba6d139ec25506c776007da67 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcCacheDir, 0, 1, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, c, FcCache, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcCacheCopySet, 0, 1, FcFontSet, 1)
	ZEND_ARG_OBJ_INFO(0, c, FcCache, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcCacheSubdir, 0, 2, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, c, FcCache, 0)
	ZEND_ARG_TYPE_INFO(0, i, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcCacheNumSubdir, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, c, FcCache, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcCacheNumFont arginfo_FcCacheNumSubdir

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcDirCacheUnlink, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, dir, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcDirCacheValid, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, cache_file, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcDirCacheClean, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, cache_dir, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, verbose, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcCacheCreateTagFile, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcDirCacheCreateUUID, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, dir, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, force, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
ZEND_END_ARG_INFO()

#define arginfo_FcDirCacheDeleteUUID arginfo_FcDirCacheUnlink

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcFileIsDir, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, file, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcFileScan, 0, 6, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, set, FcFontSet, 0)
	ZEND_ARG_OBJ_INFO(0, dirs, FcStrSet, 0)
	ZEND_ARG_OBJ_INFO(0, cache, FcFileCache, 1)
	ZEND_ARG_OBJ_INFO(0, blanks, FcBlanks, 1)
	ZEND_ARG_TYPE_INFO(0, file, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, force, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcDirScan, 0, 6, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, set, FcFontSet, 0)
	ZEND_ARG_OBJ_INFO(0, dirs, FcStrSet, 0)
	ZEND_ARG_OBJ_INFO(0, cache, FcFileCache, 1)
	ZEND_ARG_OBJ_INFO(0, blanks, FcBlanks, 1)
	ZEND_ARG_TYPE_INFO(0, dir, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, force, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcDirSave, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, set, FcFontSet, 0)
	ZEND_ARG_OBJ_INFO(0, dirs, FcStrSet, 0)
	ZEND_ARG_TYPE_INFO(0, dir, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcDirCacheLoad, 0, 3, FcCache, 1)
	ZEND_ARG_TYPE_INFO(0, dir, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_TYPE_INFO(1, cache_file, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcDirCacheRescan, 0, 2, FcCache, 1)
	ZEND_ARG_TYPE_INFO(0, dir, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcDirCacheRead, 0, 3, FcCache, 1)
	ZEND_ARG_TYPE_INFO(0, dir, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, force, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcDirCacheLoadFile, 0, 2, FcCache, 1)
	ZEND_ARG_TYPE_INFO(0, cache_file, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(1, file_stat, IS_ARRAY, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcDirCacheUnload, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cache, FcCache, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcFreeTypeQuery, 0, 4, FcPattern, 1)
	ZEND_ARG_TYPE_INFO(0, file, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, blanks, FcBlanks, 1)
	ZEND_ARG_TYPE_INFO(1, count, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcFreeTypeQueryAll, 0, 5, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, file, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, blanks, FcBlanks, 1)
	ZEND_ARG_TYPE_INFO(1, count, IS_LONG, 1)
	ZEND_ARG_OBJ_INFO(0, set, FcFontSet, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcAtomicCreate, 0, 1, FcAtomic, 1)
	ZEND_ARG_TYPE_INFO(0, file, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcAtomicLock, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, atomic, FcAtomic, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcAtomicNewFile, 0, 1, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, atomic, FcAtomic, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcAtomicOrigFile arginfo_FcAtomicNewFile

#define arginfo_FcAtomicReplaceOrig arginfo_FcAtomicLock

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcAtomicDeleteNew, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, atomic, FcAtomic, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcAtomicUnlock arginfo_FcAtomicDeleteNew

#define arginfo_FcAtomicDestroy arginfo_FcAtomicDeleteNew

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_FcCache___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FcCache_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FcCache_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FcAtomic___construct arginfo_class_FcCache___construct

#define arginfo_class_FcAtomic_pointer arginfo_class_FcCache_pointer

#define arginfo_class_FcAtomic_fromPointer arginfo_class_FcCache_fromPointer

#define arginfo_class_FcFileCache___construct arginfo_class_FcCache___construct

#define arginfo_class_FcFileCache_pointer arginfo_class_FcCache_pointer

#define arginfo_class_FcFileCache_fromPointer arginfo_class_FcCache_fromPointer

ZEND_FUNCTION(FcCacheDir);
ZEND_FUNCTION(FcCacheCopySet);
ZEND_FUNCTION(FcCacheSubdir);
ZEND_FUNCTION(FcCacheNumSubdir);
ZEND_FUNCTION(FcCacheNumFont);
ZEND_FUNCTION(FcDirCacheUnlink);
ZEND_FUNCTION(FcDirCacheValid);
ZEND_FUNCTION(FcDirCacheClean);
ZEND_FUNCTION(FcCacheCreateTagFile);
ZEND_FUNCTION(FcDirCacheCreateUUID);
ZEND_FUNCTION(FcDirCacheDeleteUUID);
ZEND_FUNCTION(FcFileIsDir);
ZEND_FUNCTION(FcFileScan);
ZEND_FUNCTION(FcDirScan);
ZEND_FUNCTION(FcDirSave);
ZEND_FUNCTION(FcDirCacheLoad);
ZEND_FUNCTION(FcDirCacheRescan);
ZEND_FUNCTION(FcDirCacheRead);
ZEND_FUNCTION(FcDirCacheLoadFile);
ZEND_FUNCTION(FcDirCacheUnload);
ZEND_FUNCTION(FcFreeTypeQuery);
ZEND_FUNCTION(FcFreeTypeQueryAll);
ZEND_FUNCTION(FcAtomicCreate);
ZEND_FUNCTION(FcAtomicLock);
ZEND_FUNCTION(FcAtomicNewFile);
ZEND_FUNCTION(FcAtomicOrigFile);
ZEND_FUNCTION(FcAtomicReplaceOrig);
ZEND_FUNCTION(FcAtomicDeleteNew);
ZEND_FUNCTION(FcAtomicUnlock);
ZEND_FUNCTION(FcAtomicDestroy);
ZEND_METHOD(FcCache, __construct);
ZEND_METHOD(FcCache, pointer);
ZEND_METHOD(FcCache, fromPointer);
ZEND_METHOD(FcAtomic, __construct);
ZEND_METHOD(FcAtomic, pointer);
ZEND_METHOD(FcAtomic, fromPointer);
ZEND_METHOD(FcFileCache, __construct);
ZEND_METHOD(FcFileCache, pointer);
ZEND_METHOD(FcFileCache, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(FcCacheDir, arginfo_FcCacheDir)
	ZEND_FE(FcCacheCopySet, arginfo_FcCacheCopySet)
	ZEND_FE(FcCacheSubdir, arginfo_FcCacheSubdir)
	ZEND_FE(FcCacheNumSubdir, arginfo_FcCacheNumSubdir)
	ZEND_FE(FcCacheNumFont, arginfo_FcCacheNumFont)
	ZEND_FE(FcDirCacheUnlink, arginfo_FcDirCacheUnlink)
	ZEND_FE(FcDirCacheValid, arginfo_FcDirCacheValid)
	ZEND_FE(FcDirCacheClean, arginfo_FcDirCacheClean)
	ZEND_FE(FcCacheCreateTagFile, arginfo_FcCacheCreateTagFile)
	ZEND_FE(FcDirCacheCreateUUID, arginfo_FcDirCacheCreateUUID)
	ZEND_FE(FcDirCacheDeleteUUID, arginfo_FcDirCacheDeleteUUID)
	ZEND_FE(FcFileIsDir, arginfo_FcFileIsDir)
	ZEND_FE(FcFileScan, arginfo_FcFileScan)
	ZEND_FE(FcDirScan, arginfo_FcDirScan)
	ZEND_FE(FcDirSave, arginfo_FcDirSave)
	ZEND_FE(FcDirCacheLoad, arginfo_FcDirCacheLoad)
	ZEND_FE(FcDirCacheRescan, arginfo_FcDirCacheRescan)
	ZEND_FE(FcDirCacheRead, arginfo_FcDirCacheRead)
	ZEND_FE(FcDirCacheLoadFile, arginfo_FcDirCacheLoadFile)
	ZEND_FE(FcDirCacheUnload, arginfo_FcDirCacheUnload)
	ZEND_FE(FcFreeTypeQuery, arginfo_FcFreeTypeQuery)
	ZEND_FE(FcFreeTypeQueryAll, arginfo_FcFreeTypeQueryAll)
	ZEND_FE(FcAtomicCreate, arginfo_FcAtomicCreate)
	ZEND_FE(FcAtomicLock, arginfo_FcAtomicLock)
	ZEND_FE(FcAtomicNewFile, arginfo_FcAtomicNewFile)
	ZEND_FE(FcAtomicOrigFile, arginfo_FcAtomicOrigFile)
	ZEND_FE(FcAtomicReplaceOrig, arginfo_FcAtomicReplaceOrig)
	ZEND_FE(FcAtomicDeleteNew, arginfo_FcAtomicDeleteNew)
	ZEND_FE(FcAtomicUnlock, arginfo_FcAtomicUnlock)
	ZEND_FE(FcAtomicDestroy, arginfo_FcAtomicDestroy)
	ZEND_FE_END
};

static const zend_function_entry class_FcCache_methods[] = {
	ZEND_ME(FcCache, __construct, arginfo_class_FcCache___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FcCache, pointer, arginfo_class_FcCache_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(FcCache, fromPointer, arginfo_class_FcCache_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_FcAtomic_methods[] = {
	ZEND_ME(FcAtomic, __construct, arginfo_class_FcAtomic___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FcAtomic, pointer, arginfo_class_FcAtomic_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(FcAtomic, fromPointer, arginfo_class_FcAtomic_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_FcFileCache_methods[] = {
	ZEND_ME(FcFileCache, __construct, arginfo_class_FcFileCache___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FcFileCache, pointer, arginfo_class_FcFileCache_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(FcFileCache, fromPointer, arginfo_class_FcFileCache_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_FcCache(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcCache", class_FcCache_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_FcAtomic(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcAtomic", class_FcAtomic_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_FcFileCache(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcFileCache", class_FcFileCache_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}
