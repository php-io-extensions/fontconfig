<?php

declare(strict_types=1);

it('reads a double value, and an integer value as a double', function (): void {
    $pattern = FcNameParse('Sans:pixelsize=12.5:index=3');

    expect(FcPatternGetDouble($pattern, FC_PIXEL_SIZE, 0, $pixelSize))->toBe(FcResultMatch)
        ->and($pixelSize)->toBe(12.5)
        ->and(FcPatternGetDouble($pattern, FC_INDEX, 0, $index))->toBe(FcResultMatch)
        ->and($index)->toBe(3.0);

    FcPatternDestroy($pattern);
});

it('answers fontconfig\'s result and null for a string value, a missing value and a missing object', function (): void {
    $pattern = FcNameParse('Sans:pixelsize=12.5');

    expect(FcPatternGetDouble($pattern, FC_FAMILY, 0, $family))->toBe(FcResultTypeMismatch)
        ->and($family)->toBeNull()
        ->and(FcPatternGetDouble($pattern, FC_PIXEL_SIZE, 1, $second))->toBe(FcResultNoId)
        ->and($second)->toBeNull()
        ->and(FcPatternGetDouble($pattern, FC_SIZE, 0, $size))->toBe(FcResultNoMatch)
        ->and($size)->toBeNull();

    FcPatternDestroy($pattern);
});
