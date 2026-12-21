<div align="center" id="header">

<h1>ext-fontconfig</h1>

<h3>fontconfig bound 1:1 into PHP 8.4+, at the 2.15.0 API</h3>


[![CI](https://img.shields.io/github/actions/workflow/status/php-io-extensions/fontconfig/ci.yml?style=flat-square&label=CI)](https://github.com/php-io-extensions/fontconfig/actions/workflows/ci.yml)
[![fontconfig API](https://img.shields.io/badge/fontconfig_API-97.8%25_%28227%2F232%29-blue?style=flat-square)](SUPPORT.md)
[![Packagist](https://img.shields.io/packagist/v/php-io-extensions/fontconfig?style=flat-square)](https://packagist.org/packages/php-io-extensions/fontconfig)
[![PHP](https://img.shields.io/packagist/dependency-v/php-io-extensions/fontconfig/php?style=flat-square&label=PHP)](https://packagist.org/packages/php-io-extensions/fontconfig)
[![License](https://img.shields.io/github/license/php-io-extensions/fontconfig?style=flat-square)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-linux_%7C_macos-blue?style=flat-square&logo=linux&logoColor=white)](#requirements)
[![OKF](https://img.shields.io/badge/OKF-0.2-6f42c1?style=flat-square&label=knowledge%20bundle)](.okf/index.md)
[![PIE](https://img.shields.io/badge/PIE-installable-4f5b93?style=flat-square&logo=php&logoColor=white)](https://github.com/php/pie)

</div>

Text that names a font by family, "monospace" or "Inter Bold", needs a file before anything can be drawn. Which file depends on the machine: what is installed, where, what the user and the distribution configured as the default sans or monospace, and which installed font has a character the first choice lacks, such as 中 in a Latin monospace. Hard-coding paths breaks on the next machine, and scanning font directories yourself means parsing every font to learn its family, style and coverage.

<b>fontconfig</b> answers that question on Linux and BSD desktops, and Homebrew's build answers it on macOS from the system fonts: parse a name into a pattern, let the configuration fill in the defaults, and ask for the best match, or for the whole list in order of preference with the characters each font covers. It is written in C, and its documentation covers every call.

<b>The only problem?</b> PHP can't reach it. This extension binds fontconfig one to one under the C names, at the fontconfig 2.15.0 API: the configuration and its files, patterns and names, substitution, matching, sorting and listing, values, matrices, character sets, language sets and ranges, string sets, directory caches and scanning, and, with [ext-freetype](https://github.com/php-io-extensions/freetype) loaded, the calls that read an `FT_Face`. Handles are one PHP object per native pointer, a font set's patterns are read from the native set as a list, C structs are classes with public fields, and `FcResult` comes back through a by-reference argument, as in C. No defaults, no composites, no opinions: what fontconfig documents is what you call.

## Basic usage

Most ways you will interface with ext-fontconfig are in two parts -

Build a pattern and match it. `FcNameParse()` turns a name into a pattern, `FcConfigSubstitute()` and `FcDefaultSubstitute()` fill in what the configuration and the defaults say, and `FcFontMatch()` answers the best font with its file and face index:

```php
$config = FcInitLoadConfigAndFonts();
$pattern = FcNameParse('monospace');
FcConfigSubstitute($config, $pattern, FcMatchPattern);
FcDefaultSubstitute($pattern);

$match = FcFontMatch($config, $pattern, $result);
FcPatternGetString($match, FC_FAMILY, 0, $family);
FcPatternGetString($match, FC_STYLE, 0, $style);
FcPatternGetString($match, FC_FILE, 0, $file);
FcPatternGetInteger($match, FC_INDEX, 0, $index);
echo "{$family} {$style}: {$file} #{$index}\n";
```

Find a fallback. `FcFontSort()` answers every font in order of preference and the characters they cover together; the first one whose charset has the character is the one to draw it with. Destroy what fontconfig handed you when you're done:

```php
$set = FcFontSort($config, $pattern, true, $coverage, $result);
foreach ($set->fonts as $font) {
    FcPatternGetCharSet($font, FC_CHARSET, 0, $charset);
    if (FcCharSetHasChar($charset, 0x4E2D)) {
        FcPatternGetString($font, FC_FILE, 0, $fallback);
        echo "中: {$fallback}\n";
        break;
    }
}

FcCharSetDestroy($coverage);
FcFontSetDestroy($set);
FcPatternDestroy($match);
FcPatternDestroy($pattern);
FcConfigDestroy($config);
```

```console
$ php match.php
Andale Mono Regular: /System/Library/Fonts/Supplemental/Andale Mono.ttf #0
中: /System/Library/Fonts/ヒラギノ丸ゴ ProN W4.ttc
```

The file and index go straight to ext-freetype's `FT_New_Face()`. The answers depend on the machine's fonts and configuration: this is a Mac.

## Requirements

| | |
|---|---|
| OS | Linux or macOS. `composer.json` lists those two families. On macOS, Homebrew's fontconfig reads the system fonts. |
| PHP | 8.4 or newer, NTS or ZTS. |
| Extensions | None. [ext-freetype](https://github.com/php-io-extensions/freetype) is optional: when it is loaded, it starts first and the six `fcfreetype.h` calls are registered; without it those six functions do not exist. |
| Libraries | fontconfig 2.15.0 or newer, with its headers, found through `pkg-config` (`fontconfig`). 2.15.0 is the floor: nothing newer is bound. |

To build it you need a C compiler, `pkg-config`, fontconfig's development files, and the development files of the PHP you intend to load it into:

```bash
# Debian, Ubuntu, Raspberry Pi OS
sudo apt install build-essential pkg-config libfontconfig-dev php8.4-dev

# macOS: Xcode Command Line Tools, and Homebrew's PHP ships phpize and php-config
xcode-select --install
brew install pkgconf fontconfig freetype php@8.4
```

## Installation

### Prebuilt packages

After adding the [APT repository](https://github.com/php-io-extensions/apt#install) or [Homebrew tap](https://github.com/php-io-extensions/homebrew-tap#install), install the package for your PHP version. The package manager installs the fontconfig library and enables the extension.

```bash
# Debian or Ubuntu
sudo apt install php8.4-fontconfig

# macOS on Apple silicon
brew install php-io-extensions/tap/php8.4-fontconfig
```

For thread-safe PHP, use `php8.4-zts-fontconfig`. Replace `8.4` with `8.5` or `8.6` as needed.

### With PHP PIE

[PIE](https://github.com/php/pie) is the PHP Foundation's installer for extensions. It downloads the tagged source from Packagist, builds it against the PHP on your `PATH`, installs the module and enables it. `sudo` where your PHP's extension directory is root-owned, as on Debian; not on a Homebrew Mac. Install fontconfig first:

```bash
pie install php-io-extensions/fontconfig
```

### Manually (install script)

The repository ships two installers, one per platform. Each one builds for each PHP it targets, installs `fontconfig.so` into that PHP's `extension_dir`, writes `30-fontconfig.ini` into its `conf.d` scan directory, and checks the module loads. The macOS one builds in a temporary copy of the checkout and ad-hoc signs the module so the system loads it on first use; the Debian one builds in the checkout, writes the ini into the CLI, FPM and Apache `conf.d` of that PHP, and cleans the build products out afterwards.

```bash
git clone https://github.com/php-io-extensions/fontconfig.git
cd fontconfig

./install-debian-trixie.sh             # Debian Trixie, Ubuntu 24.04+, Raspberry Pi OS: the php on PATH
./install-macos.sh                     # Homebrew php@8.4 and php@8.4-zts
./install-macos.sh /path/to/bin/php    # the macOS script takes specific PHP binaries
```

### Manually (phpize)

```bash
git clone https://github.com/php-io-extensions/fontconfig.git
cd fontconfig
phpize
./configure --enable-fontconfig
make -j"$(nproc 2>/dev/null || sysctl -n hw.ncpu)"
sudo make install
```

Then enable it: add `extension=fontconfig.so` to your `php.ini`, or drop that line into a file in the scan directory that `php --ini` reports.

### Verify

`php --ri fontconfig` also names the fontconfig headers it was built against and the library it runs with:

```console
$ php --ri fontconfig

fontconfig

fontconfig support => enabled
Version => 0.12.1
fontconfig headers => 2.18.4
fontconfig library => 2.18.4
```

## API

Function, handle and constant names are the C names, so [fontconfig's developer reference](https://www.freedesktop.org/software/fontconfig/fontconfig-devel/) is the reference: 227 functions, one stub per group in [`stubs/`](stubs), each declared with its PHP types. [SUPPORT.md](SUPPORT.md) lists every function fontconfig 2.15.0 declares in `fontconfig.h` and `fcfreetype.h`, bound or not; the API badge is computed from it.

| Stub | Functions | What it covers |
|---|---|---|
| `FcConfig` | 59 | Initialization and `FcGetVersion()`; the configuration, its files, directories, caches, sysroot and application fonts, and `FcConfigFileInfoIter`; substitution, `FcFontMatch()`, `FcFontSort()`, `FcFontList()`, `FcFontRenderPrepare()` and their `FcFontSet*` forms over several sets; font sets, object sets and blanks. The `FcConfig`, `FcFontSet`, `FcObjectSet` and `FcBlanks` handles. |
| `FcPattern` | 105 | Names, object types and constants; patterns, their typed getters and adders, `FcPatternGet()` and `FcPatternAdd()` with an `FcValue`, and the `FcPatternIter` calls; values, matrices, charsets and their pages, langsets, ranges, and the weight conversions. The `FcPattern`, `FcCharSet`, `FcLangSet` and `FcRange` handles. |
| `FcStr` | 27 | String copies, comparison, search, case folding and paths; UTF-8 and UTF-16 decoding; string sets and lists. The `FcStrSet` and `FcStrList` handles. |
| `FcCache` | 30 | Directory caches, file and directory scanning, `FcFreeTypeQuery()`, `FcFreeTypeQueryAll()`, and atomic file replacement. The `FcCache`, `FcAtomic` and `FcFileCache` handles. |
| `FcFreeType` | 6 | `FcFreeTypeCharIndex()`, `FcFreeTypeCharSet()`, `FcFreeTypeCharSetAndSpacing()`, `FcFreeTypeQueryFace()`, `FcPatternGetFTFace()`, `FcPatternAddFTFace()`. Registered only when ext-freetype is loaded. |
| `fontconfig` | — | 155 constants: the `FC_*` property names and file names, the weight, slant, width, spacing, RGBA, hinting and LCD values, `FcFalse`, `FcTrue`, `FcDontCare`, and the `FcType*`, `FcMatch*`, `FcResult*`, `FcValueBinding*`, `FcLang*`, `FcSet*` and `FcEndian*` values. |

Five functions are not bound: `FcPatternBuild()`, `FcObjectSetBuild()` and `FcStrBuildFilename()` are variadic, and `FcPatternVaBuild()` and `FcObjectSetVaBuild()` take a `va_list`. C fixes a call's argument count when it is compiled, so no binding can make them with a count it learns at run time. Build the pattern with `FcPatternCreate()` and `FcPatternAdd*()`, or the object set with `FcObjectSetCreate()` and `FcObjectSetAdd()`.

### Translations

Every C parameter is its own PHP parameter, in C order. The only differences from C:

- `const FcChar8 *` and `const char *` are a `string`. A property name is one of the `FC_*` string constants (`FC_FILE`, `FC_FAMILY`, `FC_CHARSET`, …). A string fontconfig makes comes back as a copy, and fontconfig's own is freed. `FcStrFree()` takes an address, for a string you got from fontconfig by address.
- An out-parameter is a by-reference parameter: `FcFontMatch($config, $pattern, $result)` writes the `FcResult` to `$result`. The `FcPatternGet*()` calls write the value, or `null` when the result is not `FcResultMatch`.
- A `null` `FcConfig` is NULL: fontconfig uses the current configuration. So is an `FcConfig` that holds NULL (destroyed with `FcConfigDestroy()`, or made from address 0): a call with it works on the current configuration, not on the destroyed one. This is not refused, because NULL is a valid argument and nothing crashes. `FcConfigParseAndLoad()` and `FcConfigParseAndLoadFromMemory()` are the exception: fontconfig 2.15.0 reads the configuration without a check, so their `$config` is not nullable; pass `FcConfigGetCurrent()`.
- `FcBool` is `bool`. The enums and `FcChar32` are `int`, against the constants of the same names. On 32-bit PHP, charset words with bit 31 set are negative. Compare the end of a page walk with `FC_CHARSET_DONE` on either architecture.
- A C array is a PHP array, with its count kept as its own argument where C has one: `FcFontSetList()`, `FcFontSetMatch()` and `FcFontSetSort()` take an array of `FcFontSet` and `$nsets`; `FcNameRegisterObjectTypes()` and `FcNameRegisterConstants()` take an array of `FcObjectType` or `FcConstant`. A charset page is an array of `FC_CHARSET_MAP_SIZE` ints, and `FcDirCacheLoadFile()` writes the cache file's `struct stat` as an array keyed by field name (`st_dev`, `st_ino`, …).
- `FcValue`, `FcMatrix`, `FcObjectType`, `FcConstant`, `FcPatternIter` and `FcConfigFileInfoIter` are classes with public fields, copied in before the call and written back after it. `FcValue::$type` names the member `$u` holds: an int, float, bool, string, `FcMatrix`, `FcCharSet`, `FcLangSet`, `FcRange` or ext-freetype `FT_Face`, or `null` for `FcTypeVoid`. The iterators hold fontconfig's own state; make one with `new` and pass it to the `*IterStart()` or `*IterInit()` call.
- An `FT_Face` is ext-freetype's handle, read through its `pointer()` method; `FcPatternGetFTFace()` answers one through `FT_Face::fromPointer()`.
- The print calls, `FcPatternPrint()`, `FcFontSetPrint()` and `FcValuePrint()`, write with C stdio to the process's standard output, not through PHP's output buffer.
- The handles (`FcConfig`, `FcPattern`, `FcFontSet`, `FcCharSet`, `FcObjectSet`, `FcLangSet`, `FcRange`, `FcStrSet`, `FcStrList`, `FcCache`, `FcAtomic`, `FcBlanks`, `FcFileCache`) are `final` with a private constructor, not cloneable or serializable, with `pointer(): int` and `static fromPointer(int $pointer): static`. `fromPointer()` trusts any address. The same native pointer and class in one thread is the same PHP object. `FcFontSet::$nfont`, `$sfont` and `$fonts` read the native set each time PHP reads them, and so do `isset()`, `empty()`, `var_dump()` and `print_r()`. fontconfig 2.15.0 makes no `FcBlanks` or `FcFileCache`, so those only ever hold NULL.

### Lifetime

Dropping the last PHP reference does not destroy the native object. What a call hands you (a create, copy, duplicate, match, sort or list) is yours: destroy it with its destroy call. Each reference call, `FcPatternReference()`, `FcConfigReference()` or `FcCharSetCopy()`, is one more destroy call before the handle holds NULL. `FcFontSetAdd()` hands your pattern to the set, and `FcFontSetDestroy()` destroys it.

The patterns in `$fonts` belong to the set, and `FcFontSetDestroy()` releases them; two sets sorted from one configuration share its patterns, and a shared pattern is released with the last set that holds it. A charset, langset or range read from a pattern, through a getter or an `FcValue`, belongs to the pattern, and `FcPatternDestroy()` releases it. `FcValueDestroy()` destroys the charset, langset and range the value holds. `FcFini()` frees everything fontconfig keeps, and a handle to any of it then holds a freed address.

### Refusals

The extension refuses a call only when fontconfig 2.15.0 would crash on it ([`tests/Probes`](tests/Probes) shows each crash on a probe build). Each refusal is a `ValueError`:

- A handle that holds NULL (destroyed, or made from address 0) where fontconfig dereferences it without a check: `FcConfigSubstitute()`, `FcDefaultSubstitute()`, `FcFontMatch()`, `FcFontSort()`, `FcObjectSetAdd()`, the string set, string list, cache and atomic calls, `FcConfigParseAndLoad()` and `FcConfigParseAndLoadFromMemory()`, among others.
- Reading `nfont`, `sfont` or `fonts` of an `FcFontSet` that holds NULL.
- An `FcValue` whose pointer member is `null` in `FcPatternAdd()` and `FcPatternAddWeak()` (a string or range), `FcValueSave()` (a string or range), `FcValueEqual()` (two strings, langsets or ranges) and `FcValuePrint()` (a matrix, charset, langset or range).
- An `FT_Face` that holds NULL in `FcFreeTypeCharSetAndSpacing()` and `FcFreeTypeQueryFace()`.
- An `$nsets` past the end of `$sets` in `FcFontSetList()`, `FcFontSetMatch()` and `FcFontSetSort()`.
- A `$len` past the end of the string in `FcUtf8Len()` and `FcUtf16Len()`.
- A set other than `FcSetSystem` or `FcSetApplication` in `FcConfigGetFonts()`, and an `$i` not below `FcCacheNumSubdir()` in `FcCacheSubdir()`.

NULL passes through where fontconfig checks it: a NULL pattern to `FcPatternGet*()`, which answers `FcResultNoMatch`, and to `FcFontList()`, which answers an empty set; a NULL charset to `FcCharSetHasChar()`, which answers `false`; a NULL face to `FcFreeTypeCharIndex()` and `FcFreeTypeCharSet()`; and NULL to every destroy call except `FcStrListDone()`. `FcUtf8ToUcs4()` and `FcUtf16ToUcs4()` take a `$len` past the end, since neither reads outside the string.

## Extensions you might use with this one

* [ext-freetype](https://github.com/php-io-extensions/freetype): opens the file and face index fontconfig answers, and renders its glyphs.
* [ext-harfbuzz](https://github.com/php-io-extensions/harfbuzz): shapes each run of text with the font fontconfig picked for it.

## AI-assisted development

This codebase was built with LLM assistance under human direction. Prompts, reviews, and architectural decisions were owned by a professional software engineer — the model accelerates drafting and exploration; it does not replace judgment on APIs, dependency direction, or what ships.

## Agentic Documentation

This repository carries an [Open Knowledge Format](https://github.com/GoogleCloudPlatform/knowledge-catalog/blob/main/okf/SPEC.md) bundle at [`.okf/`](.okf/): Markdown with YAML frontmatter, readable by you and loadable by a coding agent. It records what the README doesn't: every function, class and constant by stub, how handles keep one PHP object per native pointer, who owns a font set's patterns and a pattern's charset, which NULL handles pass through and which are refused, how to build release and probe builds, how to add a binding, and a log of every change that altered behaviour.

Start at [`.okf/index.md`](.okf/index.md). [`AGENTS.md`](AGENTS.md) is the short rule sheet an agent reads before touching the C, the stubs, or packaging; each rule points into the bundle for the reason behind it.

Point your agent at the repo and it has the same context the maintainer has. Point yourself at it when the README's answer is "it does X" and you want "because".

## Resources

* [fontconfig developer reference](https://www.freedesktop.org/software/fontconfig/fontconfig-devel/): the manual for every call this extension binds; this README only adds what PHP changes.
* [fontconfig 2.15.0](https://gitlab.freedesktop.org/fontconfig/fontconfig/-/tree/2.15.0): the upstream tag the stubs and [SUPPORT.md](SUPPORT.md) are checked against.
* [PIE](https://github.com/php/pie): the PHP Foundation's extension installer.
* [`gen_stub.php`](https://github.com/php/php-src/blob/master/build/gen_stub.php): the php-src stub format. [`stubs/`](stubs) holds the API declarations; each `*_arginfo.h` is generated from its stub.
* [Open Knowledge Format](https://github.com/GoogleCloudPlatform/knowledge-catalog/blob/main/okf/SPEC.md): the spec the [`.okf/`](.okf/) bundle follows.

## Running the test suite

The Pest 5 suite covers matching monospace to a font file, finding a fallback font for U+4E2D, sets that share patterns, missing properties, the current configuration, handle identity and references, patterns and their iterator, values, matrices, charsets, langsets, ranges, names, strings, caches and atomic files, the FreeType calls, and the coverage script. It runs on Linux and macOS against the machine's own fonts; the fallback test needs an installed font with CJK coverage (`fonts-noto-cjk` on Debian), and the FreeType tests skip unless ext-freetype is loaded. Build the module, then enable it through an ini scan directory rather than `-d`, so the child processes the tests start load it too:

```bash
git clone https://github.com/php-io-extensions/fontconfig.git
cd fontconfig
phpize && ./configure --enable-fontconfig && make -j"$(nproc 2>/dev/null || sysctl -n hw.ncpu)"
composer install
mkdir -p /tmp/fontconfig-ini && echo "extension=$PWD/modules/fontconfig.so" > /tmp/fontconfig-ini/fontconfig.ini
PHP_INI_SCAN_DIR=":/tmp/fontconfig-ini" php -d memory_limit=128M vendor/bin/pest
```

The default suite excludes [crash probes](tests/Probes). Run them explicitly with `vendor/bin/pest tests/Probes` against a build configured with `--enable-fontconfig --enable-fontconfig-probes`. Only a probe build can turn off a safety check to demonstrate the crash it prevents. Never ship a probe build.

The leading `:` keeps your PHP's own scan directory and adds the second one. If that PHP already loads an installed `fontconfig.so`, the suite warns `Module "fontconfig" is already loaded` and tests the installed one instead; copy the scan directory somewhere, replace its fontconfig ini with the line above, and point `PHP_INI_SCAN_DIR` at the copy without the colon. A module only loads in the PHP whose `phpize` built it: for Homebrew's ZTS build, run `phpize` and pass `--with-php-config` from `/opt/homebrew/opt/php@8.4-zts/bin`.

## Contributing

Open an issue first for anything beyond a typo. Pull requests change a stub in `stubs/` and the C under `src/` together, regenerate the `*_arginfo.h` files with gen_stub, regenerate [SUPPORT.md](SUPPORT.md) and the API badge with `php scripts/support.php`, and add a Pest test for the behaviour. A new refusal needs a probe test that shows the crash it prevents. CI must be green on every cell of the matrix, NTS and ZTS alike. Read [`AGENTS.md`](AGENTS.md) for the rules the code follows.

## Security

ext-fontconfig hands names and patterns to fontconfig, which reads the system's font configuration and font files. See [SECURITY.md](SECURITY.md) for what it guards against and how to report a vulnerability.

## License

MIT. See [LICENSE](LICENSE). fontconfig is under its own MIT-style license; it is linked, not shipped.
