# Log

## 2026-12-20

* **0.12.1** declares FreeType as a direct Homebrew build dependency so the compiler can find `ft2build.h` when compiling `FcFreeType.c`.
* **0.12.0** uses standard C `offsetof` for [handles](architecture/handles.md) on PHP 8.4–8.6. The Pest 5 suite checks the high bit of a charset word on both integer widths. Crash probes run separately.
* **[Packaging](runbooks/build.md)** dispatches APT and Homebrew builds on version tags. Both package managers install the linked fontconfig library.

## 2026-12-04

* **The rest of the API**: 202 functions, for 227 of the 232 that `fontconfig.h` and `fcfreetype.h` declare at 2.15.0. Three new stubs, `FcStr`, `FcCache` and `FcFreeType`, each with its own C file; the config, pattern, value, matrix, charset, langset, range, name, string, cache, atomic and FreeType calls; 155 constants. Built and tested on Homebrew PHP 8.4 NTS and ZTS against fontconfig 2.18.3, and on Ubuntu 24.04 against 2.15.0. [bindings](api/bindings.md), [handles](architecture/handles.md).
* **Not bound**: `FcPatternBuild`, `FcObjectSetBuild`, `FcStrBuildFilename` (variadic) and `FcPatternVaBuild`, `FcObjectSetVaBuild` (`va_list`): C cannot pass an argument count learned at run time. [bindings](api/bindings.md).
* **References**: a handle counts the references PHP holds (`refs`). A create, copy or reference call adds one, a destroy call drops one, and the handle holds NULL once the last is gone; `FcFontSetAdd` hands the caller's pattern to the set. [handles](architecture/handles.md).
* **Records**: `FcValue` (`$type` and the member it names in `$u`), `FcMatrix`, `FcObjectType`, `FcConstant`, `FcPatternIter` and `FcConfigFileInfoIter` are classes with public fields, copied in and written back at each call. A charset page is an array of `FC_CHARSET_MAP_SIZE` ints; the `struct stat` of `FcDirCacheLoadFile` an array keyed by field name. [handles](architecture/handles.md).
* **FreeType**: the six `fcfreetype.h` calls take ext-freetype's `FT_Face` through its `pointer()` method, and are registered only when ext-freetype is loaded. [handles](architecture/handles.md).
* **Refusals**: site `fontconfig-null-handle` (`phpfc_live`) takes over `fontconfig-null-pattern` and `fontconfig-null-object-set`, and covers every call that dereferences a handle holding NULL without a check at 2.15.0, the already bound `FcConfigParseAndLoadFromMemory` among them: at 2.15.0 it reads `config->availConfigFiles` with no check, even for NULL meaning the current configuration, so its `$config` is no longer nullable (pass `FcConfigGetCurrent()`), as `FcConfigParseAndLoad`'s is. New sites `fontconfig-value-null`, `fontconfig-ft-face-null`, `fontconfig-nsets`, `fontconfig-utf-length`, `fontconfig-set-name` and `fontconfig-cache-subdir`, each with its probe. `FcUtf8ToUcs4` and `FcUtf16ToUcs4` pass a `$len` past the end through: neither reads outside the string's allocation. [handles](architecture/handles.md).
* **`FcConfigParseAndLoadFromMemory`**: a configuration's XML, parsed into the config (null for the current one). fontconfig returns its result or'd with `!complain`, so a buffer that does not parse answers false only with `$complain` true; it writes its own warning to stderr either way. Measured on fontconfig 2.18.3: a `<match>` rule loaded so is applied by `FcConfigSubstitute`; a `<selectfont><rejectfont>` rule, by `<glob>` or by `<pattern>`, does not keep out a file `FcConfigAppFontAddFile` adds afterwards. 25 functions. [bindings](api/bindings.md).
* **`FcPatternGetBool`**: the value as a `bool`, false for `FcFalse` and true for any other `FcBool`, or null when the result is not `FcResultMatch`. [bindings](api/bindings.md).

* **Listing**: `FcObjectSetCreate`, `FcObjectSetAdd`, `FcObjectSetDestroy` and `FcFontList` in `FcConfig.stub.php`, with the `FcObjectSet` handle. `FcFontList` compares each object of the pattern for equality, so a pattern of file and index lists that one face; the set and its patterns belong to the caller. `FcObjectSetAdd` does not check for NULL (`src/fclist.c` line 49 at 2.15.0), so a released set is refused (site `fontconfig-null-object-set`, probe `tests/Probes/NullObjectSetTest.php`). [bindings](api/bindings.md), [handles](architecture/handles.md).

* **Application fonts**: `FcConfigAppFontAddFile` and `FcConfigAppFontAddDir` in `FcConfig.stub.php`. A null config, or a released one, is the current configuration: both take a reference through `FcConfigReference`. A file that is not there gives false. [bindings](api/bindings.md).
* **`FcPatternGetDouble`**: the value, or null when the result is not `FcResultMatch`; fontconfig answers an integer value as a double.
* **`FcWeightToOpenTypeDouble`**: the inverse of `FcWeightFromOpenTypeDouble`, over the same table; a weight below 0 or past 215 gives -1.
* **Not bound**: `FcConfigParseAndLoadFromMemory` and `FcPatternGetBool`. With a NULL config the former reaches `parse.config->rulesetList` after a successful parse (`src/fcxml.c` at 2.15.0, about line 3573), so a released `FcConfig` crashes there; it waits on a refusal site. The guard types `FcBool *` as `bool`, which would turn `FcDontCare` (2, which `FcNameBool` gives, `src/fcname.c` lines 303, 322) into true; it waits on the translation.
* **Tests**: `outlineFont()` in `tests/Pest.php` writes a TrueType font of one glyph and no name table, so fontconfig names the family after the file; `fileMatch()` matches on `:file=`, since before the first colon `FcNameParse` reads a family.

## 2026-11-16

* **Weight conversion**: `FcWeightFromOpenTypeDouble` bound in `FcPattern.stub.php`, beside the other pattern-value calls. It turns an OpenType or CSS weight (1..1000) into the value `FC_WEIGHT` holds (0..215), as fontconfig itself does for a face's `usWeightClass`. It passes through: a negative weight gives -1, and a weight past 1000 gives 215. [bindings](api/bindings.md).

## 2026-11-08

* **Version**: 0.11.1 in `PHP_FONTCONFIG_VERSION` (`php_fontconfig.h`) and the README's phpinfo block; nothing else changed.

## 2026-11-05

* Bundle created with ext-fontconfig 0.11.0: 14 functions at the fontconfig 2.15.0 API, the floor (Ubuntu 24.04's fontconfig): configuration, name parsing, substitution, matching, sorting, pattern getters for strings, integers and charsets, `FcCharSetHasChar`, and the destroy calls. `FcCharSetDestroy` is bound because `FcFontSort` hands the caller a charset. Built on Homebrew PHP 8.4 NTS and ZTS against fontconfig 2.18.3, and on Ubuntu against 2.15.0. [bindings](api/bindings.md), [handles](architecture/handles.md), [build](runbooks/build.md).
* **Refusals**: a pattern holding NULL in `FcConfigSubstitute`/`FcDefaultSubstitute` (SIGSEGV) and `FcFontMatch`/`FcFontSort` (assert, SIGABRT): site `fontconfig-null-pattern`; an `FcFontSet` field read holding NULL (SIGSEGV): site `fontconfig-null-record`. Pass through, probed: `FcPatternGet*` on NULL (`FcResultNoMatch`), `FcCharSetHasChar` on NULL (false), every destroy on NULL, a NULL or destroyed config (the current configuration).
* **Shared patterns**: two `FcFontSort` sets share the config's patterns; a pattern is released only when its last owning set is (`owners`), so destroying one set leaves the other's patterns usable.
* **Handle runtime**: identity is keyed by address and class, so a `fromPointer()` of another class does not clear a live handle. A parent drops destroyed children when it gains a new one, and `get_gc` reports its children. `FcFontSet` answers `isset()`, `empty()` and `var_dump()` from the set. Handler tables are static per class, with no fixed limit.
* **Coverage**: `scripts/support.php` counts every `FcPublic … name (` of `fontconfig.h` and `fcfreetype.h` at the 2.15.0 tag.
* **Weight and slant values**: the `FC_WEIGHT_*` (19) and `FC_SLANT_*` (3) constants of `fontconfig.h` (lines 145–167 at 2.15.0), as `@cvalue` ints. [bindings](api/bindings.md).
