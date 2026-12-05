<?php

/** @generate-class-entries */

/**
 * An FcConfig. One PHP object per native pointer; dropping it does not call FcConfigDestroy(). Each
 * FcConfigReference() is one more FcConfigDestroy() before the handle holds NULL. fromPointer() trusts any
 * address other than 0.
 */
final class FcConfig
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An FcFontSet. One PHP object per native pointer; dropping it does not call FcFontSetDestroy().
 * nfont and fonts read the FcFontSet fields each time PHP reads them; the patterns in fonts belong to the
 * set. fromPointer() trusts any address other than 0.
 */
final class FcFontSet
{
    public readonly int $nfont;
    public readonly int $sfont;
    public readonly array $fonts;

    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An FcObjectSet. One PHP object per native pointer; dropping it does not call FcObjectSetDestroy().
 * fromPointer() trusts any address other than 0.
 */
final class FcObjectSet
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An FcBlanks. fontconfig 2.15.0 makes none: FcBlanksCreate() and FcConfigGetBlanks() answer NULL. One PHP
 * object per native pointer; dropping it does not call FcBlanksDestroy(). fromPointer() trusts any address
 * other than 0.
 */
final class FcBlanks
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** The caller's FcConfigFileInfoIter: fontconfig's own state, read in and written back on each call. */
final class FcConfigFileInfoIter
{
    public int $dummy1 = 0;
    public int $dummy2 = 0;
    public int $dummy3 = 0;
}

function FcBlanksCreate(): ?FcBlanks {}

function FcBlanksDestroy(FcBlanks $b): void {}

function FcBlanksAdd(FcBlanks $b, int $ucs4): bool {}

function FcBlanksIsMember(FcBlanks $b, int $ucs4): bool {}

/** The HOME fontconfig reads, or null when FcConfigEnableHome(false) turned it off. */
function FcConfigHome(): ?string {}

function FcConfigEnableHome(bool $enable): bool {}

function FcConfigGetFilename(?FcConfig $config, ?string $url): ?string {}

function FcConfigFilename(?string $url): ?string {}

function FcConfigCreate(): ?FcConfig {}

/** A null $config references the current configuration, loading it when there is none. */
function FcConfigReference(?FcConfig $config): ?FcConfig {}

function FcConfigSetCurrent(?FcConfig $config): bool {}

/** The current configuration, which belongs to fontconfig. */
function FcConfigGetCurrent(): ?FcConfig {}

function FcConfigUptoDate(?FcConfig $config): bool {}

function FcConfigBuildFonts(?FcConfig $config): bool {}

/** The list belongs to the caller (FcStrListDone). */
function FcConfigGetFontDirs(?FcConfig $config): ?FcStrList {}

/** The list belongs to the caller (FcStrListDone). */
function FcConfigGetConfigDirs(?FcConfig $config): ?FcStrList {}

/** The list belongs to the caller (FcStrListDone). */
function FcConfigGetConfigFiles(?FcConfig $config): ?FcStrList {}

function FcConfigGetCache(?FcConfig $config): ?string {}

function FcConfigGetBlanks(?FcConfig $config): ?FcBlanks {}

/** The list belongs to the caller (FcStrListDone). */
function FcConfigGetCacheDirs(?FcConfig $config): ?FcStrList {}

function FcConfigGetRescanInterval(?FcConfig $config): int {}

function FcConfigSetRescanInterval(?FcConfig $config, int $rescanInterval): bool {}

/**
 * The set belongs to the configuration: FcConfigDestroy() releases it.
 *
 * @throws ValueError When $set is not FcSetSystem or FcSetApplication: fontconfig indexes its two sets with it.
 */
function FcConfigGetFonts(?FcConfig $config, int $set): ?FcFontSet {}

function FcConfigAppFontClear(?FcConfig $config): void {}

function FcConfigSubstituteWithPat(?FcConfig $config, FcPattern $p, ?FcPattern $p_pat, int $kind): bool {}

function FcConfigGetSysRoot(?FcConfig $config): ?string {}

function FcConfigSetSysRoot(?FcConfig $config, ?string $sysroot): void {}

function FcConfigFileInfoIterInit(?FcConfig $config, FcConfigFileInfoIter $iter): void {}

function FcConfigFileInfoIterNext(?FcConfig $config, FcConfigFileInfoIter $iter): bool {}

/** $name and $description are copies; each is null when the result is false. */
function FcConfigFileInfoIterGet(?FcConfig $config, FcConfigFileInfoIter $iter, ?string &$name, ?string &$description, ?bool &$enabled): bool {}

/** @throws ValueError When $config holds NULL: fontconfig reads the configuration's file sets with no check. */
function FcConfigParseAndLoad(FcConfig $config, string $file, bool $complain): bool {}

function FcInitLoadConfigAndFonts(): ?FcConfig {}

function FcInitLoadConfig(): ?FcConfig {}

function FcInit(): bool {}

/** Frees every object fontconfig keeps; a handle to one of them then holds a freed address. */
function FcFini(): void {}

function FcGetVersion(): int {}

function FcInitReinitialize(): bool {}

function FcInitBringUptoDate(): bool {}

function FcConfigDestroy(FcConfig $config): void {}

function FcConfigAppFontAddFile(?FcConfig $config, string $file): bool {}

function FcConfigAppFontAddDir(?FcConfig $config, string $dir): bool {}

/**
 * $buffer is a configuration file's XML, read up to its end.
 *
 * @throws ValueError When $config holds NULL: fontconfig reads the configuration's file sets with no check.
 */
function FcConfigParseAndLoadFromMemory(FcConfig $config, string $buffer, bool $complain): bool {}

function FcConfigSubstitute(?FcConfig $config, FcPattern $p, int $kind): bool {}

function FcDefaultSubstitute(FcPattern $pattern): void {}

function FcFontMatch(?FcConfig $config, FcPattern $p, ?int &$result): ?FcPattern {}

/** $csp is the coverage FcCharSet, which the caller owns (FcCharSetDestroy). */
function FcFontSort(?FcConfig $config, FcPattern $p, bool $trim, ?FcCharSet &$csp, ?int &$result): ?FcFontSet {}

function FcFontSetCreate(): ?FcFontSet {}

/** On success the set takes the caller's pattern: FcFontSetDestroy() destroys it. */
function FcFontSetAdd(FcFontSet $s, FcPattern $font): bool {}

/** Prints with C stdio to the process's standard output, not through PHP's output. */
function FcFontSetPrint(FcFontSet $s): void {}

function FcFontSetDestroy(FcFontSet $s): void {}

/**
 * $sets is an array of FcFontSet, of which fontconfig reads the first $nsets.
 *
 * @throws ValueError When $nsets is past the end of $sets.
 */
function FcFontSetList(?FcConfig $config, array $sets, int $nsets, FcPattern $p, ?FcObjectSet $os): ?FcFontSet {}

/**
 * $sets is an array of FcFontSet, of which fontconfig reads the first $nsets.
 *
 * @throws ValueError When $nsets is past the end of $sets.
 */
function FcFontSetMatch(?FcConfig $config, array $sets, int $nsets, FcPattern $p, ?int &$result): ?FcPattern {}

function FcFontRenderPrepare(?FcConfig $config, FcPattern $pat, FcPattern $font): ?FcPattern {}

/**
 * $sets is an array of FcFontSet, of which fontconfig reads the first $nsets. $csp is the coverage FcCharSet,
 * which the caller owns (FcCharSetDestroy).
 *
 * @throws ValueError When $nsets is past the end of $sets.
 */
function FcFontSetSort(?FcConfig $config, array $sets, int $nsets, FcPattern $p, bool $trim, ?FcCharSet &$csp, ?int &$result): ?FcFontSet {}

function FcFontSetSortDestroy(FcFontSet $fs): void {}

function FcObjectSetCreate(): ?FcObjectSet {}

/** @throws ValueError When $os holds NULL: FcObjectSetAdd() does not check for it. */
function FcObjectSetAdd(FcObjectSet $os, string $object): bool {}

function FcObjectSetDestroy(FcObjectSet $os): void {}

/** The set and its patterns belong to the caller (FcFontSetDestroy). A null $os lists every object. */
function FcFontList(?FcConfig $config, FcPattern $p, ?FcObjectSet $os): ?FcFontSet {}
