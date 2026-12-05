/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: e6f43d86cc1ac68dbb286080d230d03066ff6843 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcBlanksCreate, 0, 0, FcBlanks, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcBlanksDestroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, b, FcBlanks, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcBlanksAdd, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, b, FcBlanks, 0)
	ZEND_ARG_TYPE_INFO(0, ucs4, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcBlanksIsMember arginfo_FcBlanksAdd

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigHome, 0, 0, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigEnableHome, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, enable, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigGetFilename, 0, 2, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_TYPE_INFO(0, url, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigFilename, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, url, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcConfigCreate, 0, 0, FcConfig, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcConfigReference, 0, 1, FcConfig, 1)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigSetCurrent, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
ZEND_END_ARG_INFO()

#define arginfo_FcConfigGetCurrent arginfo_FcConfigCreate

#define arginfo_FcConfigUptoDate arginfo_FcConfigSetCurrent

#define arginfo_FcConfigBuildFonts arginfo_FcConfigSetCurrent

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcConfigGetFontDirs, 0, 1, FcStrList, 1)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
ZEND_END_ARG_INFO()

#define arginfo_FcConfigGetConfigDirs arginfo_FcConfigGetFontDirs

#define arginfo_FcConfigGetConfigFiles arginfo_FcConfigGetFontDirs

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigGetCache, 0, 1, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcConfigGetBlanks, 0, 1, FcBlanks, 1)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
ZEND_END_ARG_INFO()

#define arginfo_FcConfigGetCacheDirs arginfo_FcConfigGetFontDirs

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigGetRescanInterval, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigSetRescanInterval, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_TYPE_INFO(0, rescanInterval, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcConfigGetFonts, 0, 2, FcFontSet, 1)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_TYPE_INFO(0, set, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigAppFontClear, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigSubstituteWithPat, 0, 4, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, p_pat, FcPattern, 1)
	ZEND_ARG_TYPE_INFO(0, kind, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcConfigGetSysRoot arginfo_FcConfigGetCache

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigSetSysRoot, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_TYPE_INFO(0, sysroot, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigFileInfoIterInit, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_OBJ_INFO(0, iter, FcConfigFileInfoIter, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigFileInfoIterNext, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_OBJ_INFO(0, iter, FcConfigFileInfoIter, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigFileInfoIterGet, 0, 5, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_OBJ_INFO(0, iter, FcConfigFileInfoIter, 0)
	ZEND_ARG_TYPE_INFO(1, name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(1, description, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(1, enabled, _IS_BOOL, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigParseAndLoad, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 0)
	ZEND_ARG_TYPE_INFO(0, file, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, complain, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcInitLoadConfigAndFonts arginfo_FcConfigCreate

#define arginfo_FcInitLoadConfig arginfo_FcConfigCreate

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcInit, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcFini, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcGetVersion, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcInitReinitialize arginfo_FcInit

#define arginfo_FcInitBringUptoDate arginfo_FcInit

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigDestroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigAppFontAddFile, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_TYPE_INFO(0, file, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigAppFontAddDir, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_TYPE_INFO(0, dir, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigParseAndLoadFromMemory, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 0)
	ZEND_ARG_TYPE_INFO(0, buffer, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, complain, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcConfigSubstitute, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, kind, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcDefaultSubstitute, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, pattern, FcPattern, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcFontMatch, 0, 3, FcPattern, 1)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(1, result, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcFontSort, 0, 5, FcFontSet, 1)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, trim, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(1, csp, FcCharSet, 1)
	ZEND_ARG_TYPE_INFO(1, result, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcFontSetCreate, 0, 0, FcFontSet, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcFontSetAdd, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, s, FcFontSet, 0)
	ZEND_ARG_OBJ_INFO(0, font, FcPattern, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcFontSetPrint, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, s, FcFontSet, 0)
ZEND_END_ARG_INFO()

#define arginfo_FcFontSetDestroy arginfo_FcFontSetPrint

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcFontSetList, 0, 5, FcFontSet, 1)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_TYPE_INFO(0, sets, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, nsets, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, os, FcObjectSet, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcFontSetMatch, 0, 5, FcPattern, 1)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_TYPE_INFO(0, sets, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, nsets, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(1, result, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcFontRenderPrepare, 0, 3, FcPattern, 1)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_OBJ_INFO(0, pat, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, font, FcPattern, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcFontSetSort, 0, 7, FcFontSet, 1)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_TYPE_INFO(0, sets, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, nsets, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_TYPE_INFO(0, trim, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(1, csp, FcCharSet, 1)
	ZEND_ARG_TYPE_INFO(1, result, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcFontSetSortDestroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, fs, FcFontSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcObjectSetCreate, 0, 0, FcObjectSet, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcObjectSetAdd, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, os, FcObjectSet, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FcObjectSetDestroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, os, FcObjectSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_FcFontList, 0, 3, FcFontSet, 1)
	ZEND_ARG_OBJ_INFO(0, config, FcConfig, 1)
	ZEND_ARG_OBJ_INFO(0, p, FcPattern, 0)
	ZEND_ARG_OBJ_INFO(0, os, FcObjectSet, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_FcConfig___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FcConfig_pointer arginfo_FcGetVersion

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FcConfig_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_FcFontSet___construct arginfo_class_FcConfig___construct

#define arginfo_class_FcFontSet_pointer arginfo_FcGetVersion

#define arginfo_class_FcFontSet_fromPointer arginfo_class_FcConfig_fromPointer

#define arginfo_class_FcObjectSet___construct arginfo_class_FcConfig___construct

#define arginfo_class_FcObjectSet_pointer arginfo_FcGetVersion

#define arginfo_class_FcObjectSet_fromPointer arginfo_class_FcConfig_fromPointer

#define arginfo_class_FcBlanks___construct arginfo_class_FcConfig___construct

#define arginfo_class_FcBlanks_pointer arginfo_FcGetVersion

#define arginfo_class_FcBlanks_fromPointer arginfo_class_FcConfig_fromPointer

ZEND_FUNCTION(FcBlanksCreate);
ZEND_FUNCTION(FcBlanksDestroy);
ZEND_FUNCTION(FcBlanksAdd);
ZEND_FUNCTION(FcBlanksIsMember);
ZEND_FUNCTION(FcConfigHome);
ZEND_FUNCTION(FcConfigEnableHome);
ZEND_FUNCTION(FcConfigGetFilename);
ZEND_FUNCTION(FcConfigFilename);
ZEND_FUNCTION(FcConfigCreate);
ZEND_FUNCTION(FcConfigReference);
ZEND_FUNCTION(FcConfigSetCurrent);
ZEND_FUNCTION(FcConfigGetCurrent);
ZEND_FUNCTION(FcConfigUptoDate);
ZEND_FUNCTION(FcConfigBuildFonts);
ZEND_FUNCTION(FcConfigGetFontDirs);
ZEND_FUNCTION(FcConfigGetConfigDirs);
ZEND_FUNCTION(FcConfigGetConfigFiles);
ZEND_FUNCTION(FcConfigGetCache);
ZEND_FUNCTION(FcConfigGetBlanks);
ZEND_FUNCTION(FcConfigGetCacheDirs);
ZEND_FUNCTION(FcConfigGetRescanInterval);
ZEND_FUNCTION(FcConfigSetRescanInterval);
ZEND_FUNCTION(FcConfigGetFonts);
ZEND_FUNCTION(FcConfigAppFontClear);
ZEND_FUNCTION(FcConfigSubstituteWithPat);
ZEND_FUNCTION(FcConfigGetSysRoot);
ZEND_FUNCTION(FcConfigSetSysRoot);
ZEND_FUNCTION(FcConfigFileInfoIterInit);
ZEND_FUNCTION(FcConfigFileInfoIterNext);
ZEND_FUNCTION(FcConfigFileInfoIterGet);
ZEND_FUNCTION(FcConfigParseAndLoad);
ZEND_FUNCTION(FcInitLoadConfigAndFonts);
ZEND_FUNCTION(FcInitLoadConfig);
ZEND_FUNCTION(FcInit);
ZEND_FUNCTION(FcFini);
ZEND_FUNCTION(FcGetVersion);
ZEND_FUNCTION(FcInitReinitialize);
ZEND_FUNCTION(FcInitBringUptoDate);
ZEND_FUNCTION(FcConfigDestroy);
ZEND_FUNCTION(FcConfigAppFontAddFile);
ZEND_FUNCTION(FcConfigAppFontAddDir);
ZEND_FUNCTION(FcConfigParseAndLoadFromMemory);
ZEND_FUNCTION(FcConfigSubstitute);
ZEND_FUNCTION(FcDefaultSubstitute);
ZEND_FUNCTION(FcFontMatch);
ZEND_FUNCTION(FcFontSort);
ZEND_FUNCTION(FcFontSetCreate);
ZEND_FUNCTION(FcFontSetAdd);
ZEND_FUNCTION(FcFontSetPrint);
ZEND_FUNCTION(FcFontSetDestroy);
ZEND_FUNCTION(FcFontSetList);
ZEND_FUNCTION(FcFontSetMatch);
ZEND_FUNCTION(FcFontRenderPrepare);
ZEND_FUNCTION(FcFontSetSort);
ZEND_FUNCTION(FcFontSetSortDestroy);
ZEND_FUNCTION(FcObjectSetCreate);
ZEND_FUNCTION(FcObjectSetAdd);
ZEND_FUNCTION(FcObjectSetDestroy);
ZEND_FUNCTION(FcFontList);
ZEND_METHOD(FcConfig, __construct);
ZEND_METHOD(FcConfig, pointer);
ZEND_METHOD(FcConfig, fromPointer);
ZEND_METHOD(FcFontSet, __construct);
ZEND_METHOD(FcFontSet, pointer);
ZEND_METHOD(FcFontSet, fromPointer);
ZEND_METHOD(FcObjectSet, __construct);
ZEND_METHOD(FcObjectSet, pointer);
ZEND_METHOD(FcObjectSet, fromPointer);
ZEND_METHOD(FcBlanks, __construct);
ZEND_METHOD(FcBlanks, pointer);
ZEND_METHOD(FcBlanks, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(FcBlanksCreate, arginfo_FcBlanksCreate)
	ZEND_FE(FcBlanksDestroy, arginfo_FcBlanksDestroy)
	ZEND_FE(FcBlanksAdd, arginfo_FcBlanksAdd)
	ZEND_FE(FcBlanksIsMember, arginfo_FcBlanksIsMember)
	ZEND_FE(FcConfigHome, arginfo_FcConfigHome)
	ZEND_FE(FcConfigEnableHome, arginfo_FcConfigEnableHome)
	ZEND_FE(FcConfigGetFilename, arginfo_FcConfigGetFilename)
	ZEND_FE(FcConfigFilename, arginfo_FcConfigFilename)
	ZEND_FE(FcConfigCreate, arginfo_FcConfigCreate)
	ZEND_FE(FcConfigReference, arginfo_FcConfigReference)
	ZEND_FE(FcConfigSetCurrent, arginfo_FcConfigSetCurrent)
	ZEND_FE(FcConfigGetCurrent, arginfo_FcConfigGetCurrent)
	ZEND_FE(FcConfigUptoDate, arginfo_FcConfigUptoDate)
	ZEND_FE(FcConfigBuildFonts, arginfo_FcConfigBuildFonts)
	ZEND_FE(FcConfigGetFontDirs, arginfo_FcConfigGetFontDirs)
	ZEND_FE(FcConfigGetConfigDirs, arginfo_FcConfigGetConfigDirs)
	ZEND_FE(FcConfigGetConfigFiles, arginfo_FcConfigGetConfigFiles)
	ZEND_FE(FcConfigGetCache, arginfo_FcConfigGetCache)
	ZEND_FE(FcConfigGetBlanks, arginfo_FcConfigGetBlanks)
	ZEND_FE(FcConfigGetCacheDirs, arginfo_FcConfigGetCacheDirs)
	ZEND_FE(FcConfigGetRescanInterval, arginfo_FcConfigGetRescanInterval)
	ZEND_FE(FcConfigSetRescanInterval, arginfo_FcConfigSetRescanInterval)
	ZEND_FE(FcConfigGetFonts, arginfo_FcConfigGetFonts)
	ZEND_FE(FcConfigAppFontClear, arginfo_FcConfigAppFontClear)
	ZEND_FE(FcConfigSubstituteWithPat, arginfo_FcConfigSubstituteWithPat)
	ZEND_FE(FcConfigGetSysRoot, arginfo_FcConfigGetSysRoot)
	ZEND_FE(FcConfigSetSysRoot, arginfo_FcConfigSetSysRoot)
	ZEND_FE(FcConfigFileInfoIterInit, arginfo_FcConfigFileInfoIterInit)
	ZEND_FE(FcConfigFileInfoIterNext, arginfo_FcConfigFileInfoIterNext)
	ZEND_FE(FcConfigFileInfoIterGet, arginfo_FcConfigFileInfoIterGet)
	ZEND_FE(FcConfigParseAndLoad, arginfo_FcConfigParseAndLoad)
	ZEND_FE(FcInitLoadConfigAndFonts, arginfo_FcInitLoadConfigAndFonts)
	ZEND_FE(FcInitLoadConfig, arginfo_FcInitLoadConfig)
	ZEND_FE(FcInit, arginfo_FcInit)
	ZEND_FE(FcFini, arginfo_FcFini)
	ZEND_FE(FcGetVersion, arginfo_FcGetVersion)
	ZEND_FE(FcInitReinitialize, arginfo_FcInitReinitialize)
	ZEND_FE(FcInitBringUptoDate, arginfo_FcInitBringUptoDate)
	ZEND_FE(FcConfigDestroy, arginfo_FcConfigDestroy)
	ZEND_FE(FcConfigAppFontAddFile, arginfo_FcConfigAppFontAddFile)
	ZEND_FE(FcConfigAppFontAddDir, arginfo_FcConfigAppFontAddDir)
	ZEND_FE(FcConfigParseAndLoadFromMemory, arginfo_FcConfigParseAndLoadFromMemory)
	ZEND_FE(FcConfigSubstitute, arginfo_FcConfigSubstitute)
	ZEND_FE(FcDefaultSubstitute, arginfo_FcDefaultSubstitute)
	ZEND_FE(FcFontMatch, arginfo_FcFontMatch)
	ZEND_FE(FcFontSort, arginfo_FcFontSort)
	ZEND_FE(FcFontSetCreate, arginfo_FcFontSetCreate)
	ZEND_FE(FcFontSetAdd, arginfo_FcFontSetAdd)
	ZEND_FE(FcFontSetPrint, arginfo_FcFontSetPrint)
	ZEND_FE(FcFontSetDestroy, arginfo_FcFontSetDestroy)
	ZEND_FE(FcFontSetList, arginfo_FcFontSetList)
	ZEND_FE(FcFontSetMatch, arginfo_FcFontSetMatch)
	ZEND_FE(FcFontRenderPrepare, arginfo_FcFontRenderPrepare)
	ZEND_FE(FcFontSetSort, arginfo_FcFontSetSort)
	ZEND_FE(FcFontSetSortDestroy, arginfo_FcFontSetSortDestroy)
	ZEND_FE(FcObjectSetCreate, arginfo_FcObjectSetCreate)
	ZEND_FE(FcObjectSetAdd, arginfo_FcObjectSetAdd)
	ZEND_FE(FcObjectSetDestroy, arginfo_FcObjectSetDestroy)
	ZEND_FE(FcFontList, arginfo_FcFontList)
	ZEND_FE_END
};

static const zend_function_entry class_FcConfig_methods[] = {
	ZEND_ME(FcConfig, __construct, arginfo_class_FcConfig___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FcConfig, pointer, arginfo_class_FcConfig_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(FcConfig, fromPointer, arginfo_class_FcConfig_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_FcFontSet_methods[] = {
	ZEND_ME(FcFontSet, __construct, arginfo_class_FcFontSet___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FcFontSet, pointer, arginfo_class_FcFontSet_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(FcFontSet, fromPointer, arginfo_class_FcFontSet_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_FcObjectSet_methods[] = {
	ZEND_ME(FcObjectSet, __construct, arginfo_class_FcObjectSet___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FcObjectSet, pointer, arginfo_class_FcObjectSet_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(FcObjectSet, fromPointer, arginfo_class_FcObjectSet_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_FcBlanks_methods[] = {
	ZEND_ME(FcBlanks, __construct, arginfo_class_FcBlanks___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FcBlanks, pointer, arginfo_class_FcBlanks_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(FcBlanks, fromPointer, arginfo_class_FcBlanks_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_FcConfig(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcConfig", class_FcConfig_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_FcFontSet(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcFontSet", class_FcFontSet_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_nfont_default_value;
	ZVAL_UNDEF(&property_nfont_default_value);
	zend_string *property_nfont_name = zend_string_init("nfont", sizeof("nfont") - 1, 1);
	zend_declare_typed_property(class_entry, property_nfont_name, &property_nfont_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_nfont_name);

	zval property_sfont_default_value;
	ZVAL_UNDEF(&property_sfont_default_value);
	zend_string *property_sfont_name = zend_string_init("sfont", sizeof("sfont") - 1, 1);
	zend_declare_typed_property(class_entry, property_sfont_name, &property_sfont_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_sfont_name);

	zval property_fonts_default_value;
	ZVAL_UNDEF(&property_fonts_default_value);
	zend_string *property_fonts_name = zend_string_init("fonts", sizeof("fonts") - 1, 1);
	zend_declare_typed_property(class_entry, property_fonts_name, &property_fonts_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release(property_fonts_name);

	return class_entry;
}

static zend_class_entry *register_class_FcObjectSet(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcObjectSet", class_FcObjectSet_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_FcBlanks(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcBlanks", class_FcBlanks_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_FcConfigFileInfoIter(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FcConfigFileInfoIter", NULL);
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

	zval property_dummy3_default_value;
	ZVAL_LONG(&property_dummy3_default_value, 0);
	zend_string *property_dummy3_name = zend_string_init("dummy3", sizeof("dummy3") - 1, 1);
	zend_declare_typed_property(class_entry, property_dummy3_name, &property_dummy3_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_dummy3_name);

	return class_entry;
}
