<?php

/** @generate-class-entries */

/**
 * An FcCache. Each FcDirCacheLoad(), FcDirCacheRead(), FcDirCacheRescan() or FcDirCacheLoadFile() that answers
 * it is one more FcDirCacheUnload() before the handle holds NULL. One PHP object per native pointer; dropping
 * it does not call FcDirCacheUnload(). fromPointer() trusts any address other than 0.
 */
final class FcCache
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An FcAtomic. One PHP object per native pointer; dropping it does not call FcAtomicDestroy().
 * fromPointer() trusts any address other than 0.
 */
final class FcAtomic
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An FcFileCache. fontconfig 2.15.0 makes none and ignores the one FcFileScan() and FcDirScan() take.
 * fromPointer() trusts any address other than 0.
 */
final class FcFileCache
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** A copy of the directory the cache holds. */
function FcCacheDir(FcCache $c): ?string {}

/** The set and its patterns belong to the caller (FcFontSetDestroy). */
function FcCacheCopySet(FcCache $c): ?FcFontSet {}

/**
 * A copy of the cache's subdirectory $i.
 *
 * @throws ValueError When $i is not below FcCacheNumSubdir($c): fontconfig indexes the cache's array with it.
 */
function FcCacheSubdir(FcCache $c, int $i): ?string {}

function FcCacheNumSubdir(FcCache $c): int {}

function FcCacheNumFont(FcCache $c): int {}

function FcDirCacheUnlink(string $dir, ?FcConfig $config): bool {}

function FcDirCacheValid(string $cache_file): bool {}

function FcDirCacheClean(string $cache_dir, bool $verbose): bool {}

function FcCacheCreateTagFile(?FcConfig $config): void {}

function FcDirCacheCreateUUID(string $dir, bool $force, ?FcConfig $config): bool {}

function FcDirCacheDeleteUUID(string $dir, ?FcConfig $config): bool {}

function FcFileIsDir(string $file): bool {}

function FcFileScan(FcFontSet $set, FcStrSet $dirs, ?FcFileCache $cache, ?FcBlanks $blanks, string $file, bool $force): bool {}

function FcDirScan(FcFontSet $set, FcStrSet $dirs, ?FcFileCache $cache, ?FcBlanks $blanks, string $dir, bool $force): bool {}

function FcDirSave(FcFontSet $set, FcStrSet $dirs, string $dir): bool {}

/** $cache_file takes a copy of the cache file's name, or null when there is none. */
function FcDirCacheLoad(string $dir, ?FcConfig $config, ?string &$cache_file): ?FcCache {}

function FcDirCacheRescan(string $dir, ?FcConfig $config): ?FcCache {}

function FcDirCacheRead(string $dir, bool $force, ?FcConfig $config): ?FcCache {}

/** $file_stat takes the cache file's struct stat, keyed by its field names (st_dev, st_ino, ...). */
function FcDirCacheLoadFile(string $cache_file, ?array &$file_stat): ?FcCache {}

function FcDirCacheUnload(FcCache $cache): void {}

/** The pattern belongs to the caller (FcPatternDestroy); $count takes the faces in the file. */
function FcFreeTypeQuery(string $file, int $id, ?FcBlanks $blanks, ?int &$count): ?FcPattern {}

/** Adds the file's faces to $set; $count takes the faces in the file. Returns the number of patterns made. */
function FcFreeTypeQueryAll(string $file, int $id, ?FcBlanks $blanks, ?int &$count, ?FcFontSet $set): int {}

function FcAtomicCreate(string $file): ?FcAtomic {}

function FcAtomicLock(FcAtomic $atomic): bool {}

function FcAtomicNewFile(FcAtomic $atomic): ?string {}

function FcAtomicOrigFile(FcAtomic $atomic): ?string {}

function FcAtomicReplaceOrig(FcAtomic $atomic): bool {}

function FcAtomicDeleteNew(FcAtomic $atomic): void {}

function FcAtomicUnlock(FcAtomic $atomic): void {}

function FcAtomicDestroy(FcAtomic $atomic): void {}
