---
type: API
title: Bindings
description: Every bound fontconfig function, class and constant group, by the stub that declares it, and the five calls that are not bound.
resource: stubs/
tags: [fontconfig, api]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-04T23:00:00-05:00 }
sources:
  - id: stubs
    resource: stubs/
    title: The stubs
  - id: support
    resource: SUPPORT.md
    title: Coverage against fontconfig 2.15.0
---

# Overview

227 of the 232 functions fontconfig 2.15.0 declares in `fontconfig.h` and `fcfreetype.h`, in six stubs, each registered by its own C file.[^support]

| Stub | C file | Functions | Classes |
|---|---|---|---|
| `fontconfig.stub.php` | `src/fontconfig.c` | — | — (155 constants) |
| `FcConfig.stub.php` | `src/FcConfig.c` | 59 | `FcConfig`, `FcFontSet`, `FcObjectSet`, `FcBlanks`, `FcConfigFileInfoIter` |
| `FcPattern.stub.php` | `src/FcPattern.c` | 105 | `FcPattern`, `FcCharSet`, `FcLangSet`, `FcRange`, `FcValue`, `FcMatrix`, `FcPatternIter`, `FcObjectType`, `FcConstant` |
| `FcStr.stub.php` | `src/FcStr.c` | 27 | `FcStrSet`, `FcStrList` |
| `FcCache.stub.php` | `src/FcCache.c` | 30 | `FcCache`, `FcAtomic`, `FcFileCache` |
| `FcFreeType.stub.php` | `src/FcFreeType.c` | 6 | — (takes ext-freetype's `FT_Face`) |

# By stub

**FcConfig**: initialization and version (`FcInit`, `FcFini`, `FcInitLoadConfig`, `FcInitLoadConfigAndFonts`, `FcInitReinitialize`, `FcInitBringUptoDate`, `FcGetVersion`); the configuration (`FcConfigCreate`, `FcConfigReference`, `FcConfigDestroy`, `FcConfigSetCurrent`, `FcConfigGetCurrent`, `FcConfigUptoDate`, `FcConfigBuildFonts`, `FcConfigHome`, `FcConfigEnableHome`, `FcConfigFilename`, `FcConfigGetFilename`, the `FcConfigGet*Dirs`, `FcConfigGetConfigFiles`, `FcConfigGetCache`, `FcConfigGetBlanks`, the rescan interval, `FcConfigGetFonts`, the sysroot, `FcConfigParseAndLoad`, `FcConfigParseAndLoadFromMemory`, the `FcConfigFileInfoIter*` calls, and the application fonts); substitution, matching, sorting and listing (`FcConfigSubstitute`, `FcConfigSubstituteWithPat`, `FcDefaultSubstitute`, `FcFontMatch`, `FcFontSort`, `FcFontRenderPrepare`, `FcFontList`, `FcFontSetList`, `FcFontSetMatch`, `FcFontSetSort`, `FcFontSetSortDestroy`); font sets (`FcFontSetCreate`, `FcFontSetAdd`, `FcFontSetPrint`, `FcFontSetDestroy`); object sets; and the `FcBlanks*` calls.[^stubs]

**FcPattern**: names (`FcNameParse`, `FcNameUnparse`, the object type and constant registries, `FcNameGetConstant`, `FcNameGetConstantFor`, `FcNameConstant`); patterns (create, duplicate, reference, filter, destroy, equality, hash, print, format, `FcPatternAdd`, `FcPatternAddWeak`, the typed `FcPatternAdd*` and `FcPatternGet*`, `FcPatternGet`, `FcPatternGetWithBinding`, `FcPatternDel`, `FcPatternRemove`, and the `FcPatternIter*` calls with `FcPatternFindIter`); values (`FcValueDestroy`, `FcValueEqual`, `FcValueSave`, `FcValuePrint`); matrices; charsets, with their pages; langsets, `FcLangNormalize`, `FcLangGetCharSet`, `FcGetLangs`, `FcGetDefaultLangs`; ranges; and the four weight conversions.[^stubs]

**FcStr**: string copies, comparison, search, case folding, `FcStrDirname`, `FcStrBasename`, `FcStrFree` (by address); UTF-8 and UTF-16 decoding and `FcUcs4ToUtf8`; string sets and string lists.[^stubs]

**FcCache**: caches (`FcCacheDir`, `FcCacheCopySet`, `FcCacheSubdir`, `FcCacheNumSubdir`, `FcCacheNumFont`, `FcDirCacheLoad`, `FcDirCacheRead`, `FcDirCacheRescan`, `FcDirCacheLoadFile`, `FcDirCacheUnload`, `FcDirCacheValid`, `FcDirCacheUnlink`, `FcDirCacheClean`, `FcCacheCreateTagFile`, the cache UUID calls); scanning (`FcFileIsDir`, `FcFileScan`, `FcDirScan`, `FcDirSave`, `FcFreeTypeQuery`, `FcFreeTypeQueryAll`); and the `FcAtomic*` calls. `FcFreeTypeQuery` and `FcFreeTypeQueryAll` are declared in `fontconfig.h` at 2.15.0, so they sit here, not with the FreeType calls.[^stubs]

**FcFreeType**: `FcFreeTypeCharIndex`, `FcFreeTypeCharSet`, `FcFreeTypeCharSetAndSpacing`, `FcFreeTypeQueryFace`, `FcPatternGetFTFace`, `FcPatternAddFTFace`. Registered only when ext-freetype is loaded.[^stubs]

**fontconfig** (constants): the version numbers; the `FC_*` property names, `FC_CACHE_SUFFIX`, `FC_DIR_CACHE_FILE`, `FC_USER_CACHE_FILE`, the cache version, `FC_CHARSET_MAP_SIZE`, `FC_CHARSET_DONE` and `FC_UTF8_MAX_LEN`; the `FC_WEIGHT_*` (19), `FC_SLANT_*`, `FC_WIDTH_*`, spacing, `FC_RGBA_*`, `FC_HINT_*` and `FC_LCD_*` values; `FcFalse`, `FcTrue`, `FcDontCare`; and the `FcType*`, `FcMatch*`, `FcResult*`, `FcValueBinding*`, `FcLang*`, `FcSet*` and `FcEndian*` enum values.[^stubs]

# Not bound

`FcPatternBuild`, `FcObjectSetBuild` and `FcStrBuildFilename` are variadic, and `FcPatternVaBuild` and `FcObjectSetVaBuild` take a `va_list`. C fixes a call's argument count when it is compiled, so no binding can pass them a count it learns at run time; building the result with `FcPatternAdd` or `FcObjectSetAdd` instead would be a composite under their names.[^support]

[^stubs]: The stubs
[^support]: Coverage against fontconfig 2.15.0
