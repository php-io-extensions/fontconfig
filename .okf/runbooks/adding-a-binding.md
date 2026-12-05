---
type: Runbook
title: Adding a binding
description: Declare it in the stub for its group, regenerate arginfo, implement it beside that group, test it, and refresh coverage.
resource: stubs/
tags: [fontconfig, contributing]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-04T23:00:00-05:00 }
sources:
  - id: build
    resource: runbooks/build.md
    title: Build runbook
---

# Overview

1. Check the function exists in fontconfig 2.15.0 (the floor). Add it, its class or its `@cvalue` constant to the stub of its group: `stubs/FcConfig.stub.php`, `FcPattern.stub.php`, `FcStr.stub.php`, `FcCache.stub.php`, `FcFreeType.stub.php` for the `fcfreetype.h` calls, or `fontconfig.stub.php` for constants. A new group is a new stub and a new `src/<Group>.c`, added to `config.m4` and registered from `PHP_MINIT_FUNCTION` in `src/fontconfig.c`. ext-guard checks the stub against the fontconfig headers.
2. `php84 /opt/homebrew/opt/php@8.4/lib/php/build/gen_stub.php stubs`. Commit the stub and the arginfo.
3. Implement it in the C file that includes that arginfo, one written-out `ZEND_FUNCTION` per stub function. Probe what fontconfig 2.15.0 does with a NULL handle, and with a length or index past the end, before choosing between pass-through and a refusal (`phpfc_live` for a handle); a pass-through case gets a probe test too. A C struct the caller fills is a record class copied at each call, as `FcValue` and the iterators are. A new handle class gets `phpfc_handle_setup` and `PHPFC_HANDLE_METHODS`, and `pointer`/`fromPointer` under `glue` in `bindings.json` (the maintainer adds those).
4. Write the test first, watch it fail, build per [build](/runbooks/build.md), watch it pass.
5. `php84 scripts/support.php` refreshes SUPPORT.md and the README badge.

[^build]: Build runbook
