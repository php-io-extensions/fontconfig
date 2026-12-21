---
type: Module
title: Handles
description: One PHP object per native pointer and class, the references PHP holds, parents owning their children, the records copied in and out, and the refusals.
resource: src/runtime.c
tags: [fontconfig, zend, lifetime]
status: draft
generated: { by: Codex, at: 2026-12-20T19:27:19-05:00 }
sources:
  - id: runtime
    resource: src/runtime.h
    title: phpfc_handle and the identity table
  - id: probes
    resource: tests/Probes/
    title: The probe tests
---

# Overview

A handle is `phpfc_handle { void *ptr; zval children; uint32_t owners; uint32_t refs; zend_object std; }`. The object handlers and the conversion back to the handle both use `offsetof(phpfc_handle, std)` for the target architecture. `ptr` is the native object, or NULL once destroyed or when made by `fromPointer(0)`. `free_obj` drops the identity entry and the children; it never calls a destroy function. The handle classes are `FcConfig`, `FcPattern`, `FcFontSet`, `FcCharSet`, `FcObjectSet`, `FcLangSet`, `FcRange`, `FcStrSet`, `FcStrList`, `FcCache`, `FcAtomic`, `FcBlanks` and `FcFileCache`. fontconfig 2.15.0 makes no `FcBlanks` and no `FcFileCache`, so those two only ever hold NULL.[^runtime]

# Identity and children

`phpfc_box(rv, ptr, ce, parent)` returns the PHP object already stored for that address and class, or a new one. The identity table is module global `boxes`, keyed by (address, class), one per ZTS thread, so a `fromPointer()` of another class at the same address does not disturb a live handle. With a parent, the object goes into the parent's `children`, keyed by object handle so a parent owns it once, and its `owners` count goes up: the patterns of an `FcFontSet` (boxed when `$set->fonts` is read), and the charset, langset or range a pattern getter or an `FcValue` reads. Two `FcFontSort` sets from one config share its patterns, so one pattern can have two owners. Before a parent takes a new child it drops the children already destroyed, and `get_gc` reports its children.[^runtime]

# References

`refs` counts the references PHP holds. `phpfc_box_owned` adds one for a handle a call hands the caller: a create, copy, duplicate, filter, match, sort or list call, and `FcConfigReference`. `phpfc_referenced` adds one after `FcPatternReference`. `phpfc_adopt` moves the caller's reference to a parent: after `FcFontSetAdd` the pattern is the set's child and PHP holds one fewer. `phpfc_destroyed` runs after each destroy call: with more than one reference it drops one and the handle stays live; with the last one it releases the handle, unless a parent still holds the native object, so a charset PHP copied from a pattern and destroyed leaves the pattern's own charset usable. `phpfc_release` clears `ptr` and, for each child, lowers `owners` and releases the child when it reaches 0 and PHP holds no reference to it.[^runtime]

`FcValueDestroy` frees the value's string and matrix and destroys its charset, langset and range, so it reads the value with `owned` true (fontconfig's own copies of the string and matrix) and counts each handle in it as destroyed. `FcFini` frees every object fontconfig keeps; a handle to one of them then holds a freed address.[^runtime]

# Records

The C structs PHP fills or reads are plain classes with public fields, copied at each call. `FcValue` holds `$type` and `$u`, the member `$type` names: an int, float, bool, string, `FcMatrix`, `FcCharSet`, `FcLangSet`, `FcRange` or ext-freetype `FT_Face`, or null for NULL and `FcTypeVoid`. `phpfc_value_in` and `phpfc_value_out` copy it; a string or matrix fontconfig hands back is copied, and a charset, langset or range is boxed as a child of the pattern it came from. `FcMatrix`, `FcObjectType` and `FcConstant` copy field for field; `FcObjectType` and `FcConstant` arrays go in through `phpfc_records_in`. `FcPatternIter` and `FcConfigFileInfoIter` hold fontconfig's own state as integers, read into a C iterator before each call and written back after it (`phpfc_iter_in`, `phpfc_iter_write`). A charset page is an array of `FC_CHARSET_MAP_SIZE` ints, and the `struct stat` of `FcDirCacheLoadFile` is an array keyed by its field names.[^runtime]

The fcfreetype calls take an ext-freetype `FT_Face` and read its address through its `pointer()` method (`phpfc_ft_face_ptr`); `FcPatternGetFTFace` and an `FcTypeFTFace` value answer one through `FT_Face::fromPointer()`. They are registered only when ext-freetype is loaded (`ZEND_MOD_OPTIONAL`, so it starts first).[^runtime]

# Refusals

fontconfig checks NULL in its getters, `FcCharSetHasChar` and most destroy calls, so a handle holding NULL passes through there. A NULL config is the current configuration, so a destroyed `FcConfig` passes through and the call works on the current configuration. Every other call that dereferences a handle without a check refuses one holding NULL through `phpfc_live`, a `helpers.marshal` function (site `fontconfig-null-handle`): among them `FcConfigSubstitute` and `FcDefaultSubstitute`, which dereference the pattern, `FcFontMatch` and `FcFontSort`, which assert it, `FcObjectSetAdd`, the string set and list calls (`FcStrListDone` too), the cache and atomic calls, and `FcConfigParseAndLoad` and `FcConfigParseAndLoadFromMemory`, which read the configuration's file sets with no check at 2.15.0.[^probes]

The other sites:

| Site | Call | Refused | Without it |
|---|---|---|---|
| `fontconfig-null-record` | the `FcFontSet` field reader | a set holding NULL | SIGSEGV |
| `fontconfig-value-null` | `FcPatternAdd`, `FcPatternAddWeak`, `FcValueSave` (a string or range), `FcValueEqual` (two strings, langsets or ranges), `FcValuePrint` (a matrix, charset, langset or range) | an `FcValue` whose pointer member holds NULL | SIGSEGV |
| `fontconfig-ft-face-null` | `FcFreeTypeCharSetAndSpacing`, `FcFreeTypeQueryFace` | an `FT_Face` holding NULL | SIGSEGV |
| `fontconfig-nsets` | `FcFontSetList`, `FcFontSetMatch`, `FcFontSetSort` | `$nsets` past the end of `$sets` | SIGSEGV |
| `fontconfig-utf-length` | `FcUtf8Len`, `FcUtf16Len` | `$len` past the end of `$string` | SIGSEGV or SIGBUS |
| `fontconfig-set-name` | `FcConfigGetFonts` | a set other than `FcSetSystem` or `FcSetApplication` | SIGSEGV |
| `fontconfig-cache-subdir` | `FcCacheSubdir` | `$i` not below `FcCacheNumSubdir()` | SIGSEGV |

`FcUtf8ToUcs4` and `FcUtf16ToUcs4` decode one character and stop at the string's NUL, or read at most two bytes past it inside its allocation, so a `$len` past the end passes through. `FcFreeTypeCharIndex` and `FcFreeTypeCharSet` take a NULL face. Each site has a probe in `tests/Probes` that shows the crash with its check off, with the pass-through cases beside it.[^probes]

`isset()`, `empty()` and `var_dump()` read an `FcFontSet`'s fields the same way as the field reader, and answer from the standard handlers, without throwing, for a set holding NULL. `phpfc_handle_setup` is a macro that gives each call site its own static handler table, so there is no limit on the number of handle classes.[^runtime]

[^runtime]: phpfc_handle and the identity table
[^probes]: The probe tests
