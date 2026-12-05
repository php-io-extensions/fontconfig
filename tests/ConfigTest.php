<?php

declare(strict_types=1);

/** A config file that adds $dir as a font directory, $cache as the cache directory and $dir.'-conf.d' as an included config directory. */
function configFile(string $dir, string $cache): string
{
    $file = tempnam(sys_get_temp_dir(), 'fc-conf').'.conf';
    @mkdir($dir.'-conf.d');
    file_put_contents($file, <<<XML
        <?xml version="1.0"?>
        <!DOCTYPE fontconfig SYSTEM "urn:fontconfig:fonts.dtd">
        <fontconfig>
          <description>a test config</description>
          <dir>{$dir}</dir>
          <cachedir>{$cache}</cachedir>
          <include>{$dir}-conf.d</include>
          <rescan><int>17</int></rescan>
        </fontconfig>
        XML);
    register_shutdown_function(static fn () => @unlink($file));

    return $file;
}

/** A fresh directory under the temp directory, holding one outline font. */
function fontDir(): string
{
    $dir = sys_get_temp_dir().'/fc-dir-'.getmypid().'-'.bin2hex(random_bytes(4));
    mkdir($dir);
    outlineFont($dir.'/FcTestFace.ttf');

    return $dir;
}

it('answers the version of the loaded library', function (): void {
    expect(FcGetVersion())->toBeGreaterThanOrEqual(21500);
});

it('initializes, and loads the default configuration', function (): void {
    expect(FcInit())->toBeTrue()
        ->and(FcInitBringUptoDate())->toBeTrue()
        ->and(FcInitLoadConfig())->toBeInstanceOf(FcConfig::class)
        ->and(FcConfigGetCurrent())->toBeInstanceOf(FcConfig::class)
        ->and(FcConfigUptoDate(null))->toBeTrue();
});

it('reinitializes and finalizes the library', function (): void {
    $run = fcChild('FcInit(); $again = FcInitReinitialize(); FcFini(); return [$again, FcInit()];');

    expect($run['result'])->toBe([true, true]);
});

it('loads a config file into a new configuration, and reads its directories back', function (): void {
    $dir = fontDir();
    $cache = $dir.'-cache';
    $file = configFile($dir, $cache);
    $config = FcConfigCreate();

    expect(FcConfigParseAndLoad($config, $file, true))->toBeTrue()
        ->and(FcConfigGetRescanInterval($config))->toBe(17)
        ->and(FcConfigSetRescanInterval($config, 30))->toBeTrue()
        ->and(FcConfigGetRescanInterval($config))->toBe(30)
        ->and(drained(FcConfigGetConfigDirs($config)))->toContain($dir.'-conf.d')
        ->and(drained(FcConfigGetCacheDirs($config)))->toContain($cache)
        ->and(drained(FcConfigGetConfigFiles($config)))->toContain(realpath($file) ?: $file)
        ->and(FcConfigBuildFonts($config))->toBeTrue()
        ->and(drained(FcConfigGetFontDirs($config)))->toContain($dir)
        ->and(FcConfigGetFonts($config, FcSetSystem)->nfont)->toBe(1);

    FcConfigDestroy($config);
});

it('walks the config files with their descriptions', function (): void {
    $config = FcConfigCreate();
    FcConfigParseAndLoad($config, configFile(fontDir(), sys_get_temp_dir().'/fc-unused'), true);
    $iter = new FcConfigFileInfoIter();
    FcConfigFileInfoIterInit($config, $iter);

    $seen = [];
    do {
        if (FcConfigFileInfoIterGet($config, $iter, $name, $description, $enabled)) {
            $seen[$description] = $enabled;
        }
    } while (FcConfigFileInfoIterNext($config, $iter));

    expect($seen)->toHaveKey('a test config')
        ->and($seen['a test config'])->toBeTrue();
    FcConfigDestroy($config);
});

it('adds one more reference with FcConfigReference, and makes a configuration current', function (): void {
    $run = fcChild(<<<'PHP'
        $config = FcConfigCreate();
        $same = FcConfigReference($config) === $config;
        FcConfigDestroy($config);
        $alive = $config->pointer() !== 0;
        $current = FcConfigSetCurrent($config) && FcConfigGetCurrent() === $config;

        return [$same, $alive, $current];
    PHP);

    expect($run['result'])->toBe([true, true, true]);
});

it('answers the sysroot it is given, and the home and file names fontconfig resolves', function (): void {
    $config = FcConfigCreate();
    FcConfigSetSysRoot($config, sys_get_temp_dir());

    expect(FcConfigGetSysRoot($config))->toBe(realpath(sys_get_temp_dir()) ?: sys_get_temp_dir())
        ->and(FcConfigEnableHome(true))->toBeBool()
        ->and(FcConfigHome())->toBe(getenv('HOME'))
        ->and(FcConfigFilename(null))->toBeString()
        ->and(FcConfigGetFilename(null, null))->toBe(FcConfigFilename(null));

    FcConfigSetSysRoot($config, null);
    FcConfigDestroy($config);
});

it('answers null for the cache fontconfig no longer keeps, and for its blanks', function (): void {
    $config = FcConfigCreate();

    expect(FcConfigGetCache($config))->toBeNull()
        ->and(FcConfigGetBlanks($config))->toBeNull();
    FcConfigDestroy($config);
});

it('clears the application font set', function (): void {
    $config = FcConfigCreate();
    FcConfigAppFontAddFile($config, outlineFont(sys_get_temp_dir().'/fc-app-'.getmypid().'.ttf'));
    FcConfigAppFontClear($config);

    expect(FcConfigGetFonts($config, FcSetApplication))->toBeNull();
    FcConfigDestroy($config);
});

it('substitutes with a match pattern', function (): void {
    [$config, $pattern] = substituted('monospace');
    $font = FcFontMatch($config, $pattern, $result);

    expect(FcConfigSubstituteWithPat($config, $font, $pattern, FcMatchFont))->toBeTrue()
        ->and(FcFontRenderPrepare($config, $pattern, $font))->toBeInstanceOf(FcPattern::class);
});

it('makes no blanks, and takes a NULL one, as fontconfig 2.15.0 does', function (): void {
    $blanks = FcBlanks::fromPointer(0);

    expect(FcBlanksCreate())->toBeNull()
        ->and(FcBlanksAdd($blanks, 0x20))->toBeFalse()
        ->and(FcBlanksIsMember($blanks, 0x20))->toBeFalse();
    FcBlanksDestroy($blanks);
    expect($blanks->pointer())->toBe(0);
});

it('lists, matches and sorts over font sets it is given', function (): void {
    $config = FcConfigCreate();
    $file = outlineFont(sys_get_temp_dir().'/fc-set-'.getmypid().'.ttf');
    $face = FcFreeTypeQuery($file, 0, null, $count);
    $set = FcFontSetCreate();

    expect(FcFontSetAdd($set, $face))->toBeTrue()
        ->and($set->nfont)->toBe(1);

    $os = FcObjectSetCreate();
    FcObjectSetAdd($os, FC_FILE);
    $listed = FcFontSetList($config, [$set], 1, FcPatternCreate(), $os);
    expect($listed->nfont)->toBe(1)
        ->and(FcPatternGetString($listed->fonts[0], FC_FILE, 0, $listedFile))->toBe(FcResultMatch)
        ->and($listedFile)->toBe($file);

    $pattern = FcPatternCreate();
    FcConfigSubstitute($config, $pattern, FcMatchPattern);
    FcDefaultSubstitute($pattern);
    expect(FcFontSetMatch($config, [$set], 1, $pattern, $result))->toBeInstanceOf(FcPattern::class)
        ->and($result)->toBe(FcResultMatch);

    $sorted = FcFontSetSort($config, [$set], 1, $pattern, false, $csp, $result);
    expect($sorted->nfont)->toBe(1)
        ->and($csp)->toBeInstanceOf(FcCharSet::class);

    FcFontSetSortDestroy($sorted);
    FcFontSetDestroy($listed);
    FcFontSetDestroy($set);
    FcConfigDestroy($config);
});

it('prints a font set to the process\'s stdout', function (): void {
    $run = fcChild('$set = FcFontSetCreate(); FcFontSetAdd($set, FcNameParse("Example")); FcFontSetPrint($set); fflush(STDOUT); return true;');

    expect($run['stdout'])->toContain('FontSet 1 of ')
        ->and($run['stdout'])->toContain('family: "Example"');
});
