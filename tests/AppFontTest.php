<?php

declare(strict_types=1);

beforeEach(function (): void {
    $this->dir = sys_get_temp_dir().'/fc-app-font-'.getmypid().'-'.bin2hex(random_bytes(4));
    mkdir($this->dir);
});

afterEach(function (): void {
    array_map('unlink', glob($this->dir.'/*'));
    rmdir($this->dir);
});

it('adds a font file to the application fonts, where a match finds it', function (): void {
    $path = outlineFont($this->dir.'/Fixtureone.ttf');
    $config = FcInitLoadConfigAndFonts();

    expect(FcConfigAppFontAddFile($config, $path))->toBeTrue();

    $match = fileMatch($config, $path);
    expect(FcPatternGetString($match, FC_FILE, 0, $file))->toBe(FcResultMatch)
        ->and($file)->toBe($path);

    FcPatternDestroy($match);
    FcConfigDestroy($config);
});

it('adds the font files of a directory to the application fonts', function (): void {
    $path = outlineFont($this->dir.'/Fixturetwo.ttf');
    $config = FcInitLoadConfigAndFonts();

    expect(FcConfigAppFontAddDir($config, $this->dir))->toBeTrue();

    $match = fileMatch($config, $path);
    expect(FcPatternGetString($match, FC_FILE, 0, $file))->toBe(FcResultMatch)
        ->and($file)->toBe($path);

    FcPatternDestroy($match);
    FcConfigDestroy($config);
});

it('loads a configuration from memory, whose rules FcConfigSubstitute applies', function (): void {
    $config = FcInitLoadConfigAndFonts();
    $rule = '<?xml version="1.0"?><fontconfig><match target="pattern"><test name="family"><string>Fixtureasked</string></test>'
        .'<edit name="family" mode="assign" binding="same"><string>Fixtureanswered</string></edit></match></fontconfig>';

    expect(FcConfigParseAndLoadFromMemory($config, $rule, true))->toBeTrue();

    $asked = FcNameParse('Fixtureasked');
    $other = FcNameParse('Fixtureother');
    FcConfigSubstitute($config, $asked, FcMatchPattern);
    FcConfigSubstitute($config, $other, FcMatchPattern);
    FcPatternGetString($asked, FC_FAMILY, 0, $answered);
    FcPatternGetString($other, FC_FAMILY, 0, $kept);

    expect([$answered, $kept])->toBe(['Fixtureanswered', 'Fixtureother']);

    FcPatternDestroy($asked);
    FcPatternDestroy($other);
    FcConfigDestroy($config);
});

it('answers fontconfig\'s false for a configuration that does not parse only when it complains', function (): void {
    $config = FcInitLoadConfigAndFonts();

    // fontconfig returns its result or'd with !complain, and writes its own warning to stderr either way.
    expect(FcConfigParseAndLoadFromMemory($config, '<fontconfig><not-closed>', true))->toBeFalse()
        ->and(FcConfigParseAndLoadFromMemory($config, '<fontconfig><not-closed>', false))->toBeTrue();

    FcConfigDestroy($config);
});

it('answers fontconfig\'s false for a file that is not there', function (): void {
    $config = FcInitLoadConfigAndFonts();

    expect(FcConfigAppFontAddFile($config, $this->dir.'/absent.ttf'))->toBeFalse();

    FcConfigDestroy($config);
});
