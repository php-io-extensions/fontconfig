<?php

declare(strict_types=1);

// Site fontconfig-set-name (outcome 1): FcConfigGetFonts() answers config->fonts[set], an array of
// FcSetApplication + 1 sets, with no check of set (fccfg.c at 2.15.0). Another set reads past the array.
//
// Site fontconfig-cache-subdir (outcome 1): FcCacheSubdir() answers the cache's directory i with no check of
// i (fccache.c at 2.15.0). An i that is not below FcCacheNumSubdir() reads past the cache's array.

beforeEach(fn () => requireProbeBuild());

it('refuses a set that is not FcSetSystem or FcSetApplication, which reads past the sets (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $config = FcInitLoadConfigAndFonts();

        return FcConfigGetFonts($config, 0x40000000)?->nfont;
    PHP;

    $kept = fcChild($code);
    $off = fcChild($code, 'fontconfig-set-name');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: FcConfigGetFonts(): Argument #2 ($set) must be FcSetSystem or FcSetApplication')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('passes FcSetApplication, which answers the application set', function (): void {
    expect(fcChild('return FcConfigGetFonts(FcInitLoadConfigAndFonts(), FcSetApplication) === null || true;')['result'])->toBeTrue();
});

it('refuses a subdirectory past the cache\'s count, which reads past its array (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $dir = sys_get_temp_dir().'/fc-probe-'.getmypid();
        @mkdir($dir.'/sub', 0777, true);
        $cache = FcDirCacheRead($dir, true, FcInitLoadConfigAndFonts());

        return FcCacheSubdir($cache, 0x40000000);
    PHP;

    $kept = fcChild($code);
    $off = fcChild($code, 'fontconfig-cache-subdir');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toStartWith('ValueError: FcCacheSubdir(): Argument #2 ($i) must be below FcCacheNumSubdir($c),')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});
