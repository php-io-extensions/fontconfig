---
type: Runbook
title: Build, install, test
description: Release and probe builds on macOS and Linux, and the test runs that gate a commit.
resource: install-macos.sh
tags: [fontconfig, build]
status: draft
generated: { by: Codex, at: 2026-12-20T20:08:05-05:00 }
sources:
  - id: mac
    resource: install-macos.sh
    title: macOS installer
---

# Overview

macOS: `bash install-macos.sh` builds in a temp copy for Homebrew `php@8.4` and `php@8.4-zts`, installs, ad-hoc signs and enables `30-fontconfig.ini`. It fails on any warning from `src/`.[^mac]

Linux (Debian trixie, Ubuntu 24.04, whose fontconfig 2.15.0 is the floor): `bash install-debian-trixie.sh` in the checkout. It needs sudo to install the `.so` and the ini files.

Probe build: `FONTCONFIG_CONFIGURE=--enable-fontconfig-probes bash install-macos.sh /opt/homebrew/opt/php@8.4/bin/php`. Run `vendor/bin/pest tests/Probes` explicitly, then reinstall the release build. Never ship a probe build.

Pest 5 excludes crash probes from the default suite. Run `composer install`, then `XDEBUG_MODE=off php84 -d memory_limit=128M vendor/bin/pest` and the same with `zhp`. The fallback test needs a CJK font. Gate a commit on the exit code.

# Packaging

A pushed `v*` tag dispatches the APT and Homebrew workflows. Each builds and tests the extension for PHP 8.4–8.6 NTS and ZTS. APT uses `libfontconfig-dev` to build and installs DejaVu and Noto CJK for tests. Debian derives the dependency on `libfontconfig1` from the linked module. Homebrew needs a direct build dependency on `freetype` because `fcfreetype.h` includes `ft2build.h` even when the optional PHP extension is absent. The tap uses the same linkage to promote Homebrew’s `fontconfig` to a runtime dependency.

[^mac]: macOS installer
