<?php

declare(strict_types=1);

it('reads a bool value', function (): void {
    $pattern = FcNameParse('Sans:scalable=true:color=false');

    expect(FcPatternGetBool($pattern, FC_SCALABLE, 0, $scalable))->toBe(FcResultMatch)
        ->and($scalable)->toBeTrue()
        ->and(FcPatternGetBool($pattern, FC_COLOR, 0, $color))->toBe(FcResultMatch)
        ->and($color)->toBeFalse();

    FcPatternDestroy($pattern);
});

it('answers fontconfig\'s result and null for a string value, a missing value and a missing object', function (): void {
    $pattern = FcNameParse('Sans:scalable=true');

    expect(FcPatternGetBool($pattern, FC_FAMILY, 0, $family))->toBe(FcResultTypeMismatch)
        ->and($family)->toBeNull()
        ->and(FcPatternGetBool($pattern, FC_SCALABLE, 1, $second))->toBe(FcResultNoId)
        ->and($second)->toBeNull()
        ->and(FcPatternGetBool($pattern, FC_OUTLINE, 0, $outline))->toBe(FcResultNoMatch)
        ->and($outline)->toBeNull();

    FcPatternDestroy($pattern);
});

it('reads a matched face\'s scalable and outline as fontconfig found them', function (): void {
    $dir = sys_get_temp_dir().'/fc-bool-'.getmypid().'-'.bin2hex(random_bytes(4));
    mkdir($dir);
    $path = outlineFont($dir.'/Fixturebool.ttf');
    $config = FcInitLoadConfigAndFonts();
    FcConfigAppFontAddFile($config, $path);
    $match = fileMatch($config, $path);

    expect(FcPatternGetBool($match, FC_SCALABLE, 0, $scalable))->toBe(FcResultMatch)
        ->and($scalable)->toBeTrue()
        ->and(FcPatternGetBool($match, FC_OUTLINE, 0, $outline))->toBe(FcResultMatch)
        ->and($outline)->toBeTrue();

    FcPatternDestroy($match);
    FcConfigDestroy($config);
    @unlink($path);
    rmdir($dir);
});
