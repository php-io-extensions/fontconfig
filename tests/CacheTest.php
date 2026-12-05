<?php

declare(strict_types=1);

/** A fresh font directory with one outline font and one subdirectory, and a config that caches into $dir.'-cache'. */
function cachedDir(): array
{
    $dir = sys_get_temp_dir().'/fc-cache-'.getmypid().'-'.bin2hex(random_bytes(4));
    mkdir($dir.'/sub', 0777, true);
    outlineFont($dir.'/FcCacheFace.ttf');
    $config = FcConfigCreate();
    $file = tempnam(sys_get_temp_dir(), 'fc-conf').'.conf';
    file_put_contents($file, "<?xml version=\"1.0\"?>\n<fontconfig><cachedir>{$dir}-cache</cachedir></fontconfig>\n");
    FcConfigParseAndLoad($config, $file, true);
    @unlink($file);

    return [$dir, $config];
}

it('reads a directory into a cache, and answers its directory, fonts and subdirectories', function (): void {
    [$dir, $config] = cachedDir();
    $cache = FcDirCacheRead($dir, true, $config);

    expect($cache)->toBeInstanceOf(FcCache::class)
        ->and(FcCacheDir($cache))->toBe($dir)
        ->and(FcCacheNumFont($cache))->toBe(1)
        ->and(FcCacheNumSubdir($cache))->toBe(1)
        ->and(FcCacheSubdir($cache, 0))->toBe($dir.'/sub');

    $set = FcCacheCopySet($cache);
    expect($set->nfont)->toBe(1);
    FcFontSetDestroy($set);

    FcDirCacheUnload($cache);
    expect($cache->pointer())->toBe(0);
});

it('refuses a subdirectory index that is not below the count', function (): void {
    [$dir, $config] = cachedDir();
    $cache = FcDirCacheRead($dir, true, $config);

    expect(fn () => FcCacheSubdir($cache, 1))
        ->toThrow(ValueError::class, 'FcCacheSubdir(): Argument #2 ($i) must be below FcCacheNumSubdir($c), which is 1');
});

it('loads, rescans and validates the cache file of a directory, and unlinks it', function (): void {
    [$dir, $config] = cachedDir();
    FcDirCacheUnload(FcDirCacheRead($dir, true, $config));
    $cache = FcDirCacheLoad($dir, $config, $cacheFile);

    expect($cache)->toBeInstanceOf(FcCache::class)
        ->and(is_file($cacheFile))->toBeTrue()
        ->and(FcDirCacheValid($dir))->toBeBool();

    $loaded = FcDirCacheLoadFile($cacheFile, $stat);
    expect($loaded)->toBeInstanceOf(FcCache::class)
        ->and($stat['st_size'])->toBe(filesize($cacheFile))
        ->and($stat['st_ino'])->toBe(fileinode($cacheFile));

    $rescanned = FcDirCacheRescan($dir, $config);
    expect($rescanned)->toBeInstanceOf(FcCache::class);
    FcDirCacheUnload($rescanned);
    FcDirCacheUnload($loaded);
    FcDirCacheUnload($cache);

    expect(FcDirCacheUnlink($dir, $config))->toBeTrue();
    clearstatcache();
    expect(is_file($cacheFile))->toBeFalse()
        ->and(FcDirCacheLoadFile($cacheFile, $stat))->toBeNull()
        ->and($stat)->toBeNull()
        ->and(FcDirCacheLoad($dir.'/missing', $config, $none))->toBeNull()
        ->and($none)->toBeNull();
});

it('cleans a cache directory, and tags it', function (): void {
    [$dir, $config] = cachedDir();
    FcDirCacheUnload(FcDirCacheRead($dir, true, $config));
    FcCacheCreateTagFile($config);

    expect(is_file($dir.'-cache/CACHEDIR.TAG'))->toBeTrue()
        ->and(FcDirCacheClean($dir.'-cache', false))->toBeTrue();
});

it('makes no UUID file, and deletes one that is there, as fontconfig 2.15.0 does', function (): void {
    [$dir, $config] = cachedDir();

    expect(FcDirCacheCreateUUID($dir, true, $config))->toBeTrue()
        ->and(is_file($dir.'/.uuid'))->toBeFalse()
        ->and(FcDirCacheDeleteUUID($dir, $config))->toBeFalse();

    file_put_contents($dir.'/.uuid', 'uuid');
    expect(FcDirCacheDeleteUUID($dir, $config))->toBeTrue();
    clearstatcache();
    expect(is_file($dir.'/.uuid'))->toBeFalse();
});

it('scans a file and a directory into a font set, and saves nothing for fontconfig 2.15.0', function (): void {
    [$dir] = cachedDir();
    $files = FcFontSetCreate();
    $dirs = FcStrSetCreate();

    expect(FcFileIsDir($dir))->toBeTrue()
        ->and(FcFileIsDir($dir.'/FcCacheFace.ttf'))->toBeFalse()
        ->and(FcFileScan($files, $dirs, null, null, $dir.'/FcCacheFace.ttf', false))->toBeTrue()
        ->and($files->nfont)->toBe(1);

    $scanned = FcFontSetCreate();
    expect(FcDirScan($scanned, $dirs, null, null, $dir, true))->toBeTrue()
        ->and($scanned->nfont)->toBe(1)
        ->and(FcStrSetMember($dirs, $dir.'/sub'))->toBeTrue()
        ->and(FcDirSave($scanned, $dirs, $dir))->toBeFalse();
});

it('queries a font file for its faces', function (): void {
    $file = outlineFont(sys_get_temp_dir().'/fc-query-'.getmypid().'.ttf');
    $pattern = FcFreeTypeQuery($file, 0, null, $count);
    $set = FcFontSetCreate();

    expect($pattern)->toBeInstanceOf(FcPattern::class)
        ->and($count)->toBe(1)
        ->and(FcPatternGetString($pattern, FC_FILE, 0, $queried))->toBe(FcResultMatch)
        ->and($queried)->toBe($file)
        ->and(FcFreeTypeQueryAll($file, -1, null, $count, $set))->toBe(1)
        ->and($set->nfont)->toBe(1)
        ->and(FcFreeTypeQuery($file.'.missing', 0, null, $count))->toBeNull();
});

it('replaces a file atomically', function (): void {
    $file = sys_get_temp_dir().'/fc-atomic-'.getmypid();
    file_put_contents($file, 'old');
    $atomic = FcAtomicCreate($file);

    expect(FcAtomicOrigFile($atomic))->toBe($file)
        ->and(FcAtomicLock($atomic))->toBeTrue()
        ->and(FcAtomicNewFile($atomic))->toBe($file.'.NEW');
    file_put_contents($file.'.NEW', 'new');
    expect(FcAtomicReplaceOrig($atomic))->toBeTrue();
    FcAtomicUnlock($atomic);
    FcAtomicDestroy($atomic);

    expect(file_get_contents($file))->toBe('new')
        ->and($atomic->pointer())->toBe(0);
    @unlink($file);
});

it('deletes the new file of an atomic replace it does not finish', function (): void {
    $file = sys_get_temp_dir().'/fc-atomic-del-'.getmypid();
    $atomic = FcAtomicCreate($file);
    FcAtomicLock($atomic);
    file_put_contents(FcAtomicNewFile($atomic), 'new');
    FcAtomicDeleteNew($atomic);

    expect(is_file($file.'.NEW'))->toBeFalse();
    FcAtomicUnlock($atomic);
    FcAtomicDestroy($atomic);
});

it('takes a file cache handle, which fontconfig 2.15.0 ignores', function (): void {
    expect(FcFileCache::fromPointer(0)->pointer())->toBe(0);
});
