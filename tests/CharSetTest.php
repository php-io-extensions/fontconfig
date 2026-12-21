<?php

declare(strict_types=1);

/** A charset holding $chars, which the caller owns. */
function charset(int ...$chars): FcCharSet
{
    $set = FcCharSetCreate();
    foreach ($chars as $char) {
        FcCharSetAddChar($set, $char);
    }

    return $set;
}

it('adds, deletes and counts characters', function (): void {
    $set = FcCharSetNew();
    FcCharSetAddChar($set, 0x41);
    FcCharSetAddChar($set, 0x42);

    expect(FcCharSetCount($set))->toBe(2)
        ->and(FcCharSetDelChar($set, 0x41))->toBeTrue()
        ->and(FcCharSetHasChar($set, 0x41))->toBeFalse()
        ->and(FcCharSetCount($set))->toBe(1);
    FcCharSetDestroy($set);
    expect($set->pointer())->toBe(0);
});

it('answers the same charset with one more reference from FcCharSetCopy', function (): void {
    $set = charset(0x41);
    $copy = FcCharSetCopy($set);
    FcCharSetDestroy($set);

    expect($copy)->toBe($set)
        ->and($set->pointer())->not->toBe(0)
        ->and(FcCharSetHasChar($set, 0x41))->toBeTrue();
    FcCharSetDestroy($set);
});

it('combines charsets', function (): void {
    $a = charset(0x41, 0x42);
    $b = charset(0x42, 0x43);

    expect(FcCharSetCount(FcCharSetIntersect($a, $b)))->toBe(1)
        ->and(FcCharSetCount(FcCharSetUnion($a, $b)))->toBe(3)
        ->and(FcCharSetCount(FcCharSetSubtract($a, $b)))->toBe(1)
        ->and(FcCharSetIntersectCount($a, $b))->toBe(1)
        ->and(FcCharSetSubtractCount($a, $b))->toBe(1)
        ->and(FcCharSetEqual($a, charset(0x42, 0x41)))->toBeTrue()
        ->and(FcCharSetIsSubset(charset(0x42), $a))->toBeTrue()
        ->and(FcCharSetIsSubset($b, $a))->toBeFalse();
});

it('merges one charset into another, and says whether it changed', function (): void {
    $a = charset(0x41);

    expect(FcCharSetMerge($a, charset(0x42), $changed))->toBeTrue()
        ->and($changed)->toBeTrue()
        ->and(FcCharSetMerge($a, charset(0x42), $changed))->toBeTrue()
        ->and($changed)->toBeFalse();
});

it('walks a charset\'s pages, and reads a page\'s coverage', function (): void {
    $set = charset(0x41, 0x42, 0x141);

    expect(FcCharSetFirstPage($set, $map, $next))->toBe(0)
        ->and($map)->toHaveCount(FC_CHARSET_MAP_SIZE)
        ->and($map[2])->toBe(0b110)
        ->and(FcCharSetNextPage($set, $map, $next))->toBe(0x100)
        ->and($map[2])->toBe(0b10)
        ->and(FcCharSetNextPage($set, $map, $next))->toBe(FC_CHARSET_DONE)
        ->and(FcCharSetCoverage($set, 0, $coverage))->toBe(0x100)
        ->and($coverage[2])->toBe(0b110)
        ->and(FcCharSetCoverage($set, 0x100, $coverage))->toBe(FC_CHARSET_DONE)
        ->and(FcCharSetCoverage($set, 0x200, $coverage))->toBe(0)
        ->and($coverage)->toBe(array_fill(0, FC_CHARSET_MAP_SIZE, 0));
});

it('preserves the high bit of a charset word for the underscore glyph', function (): void {
    $set = charset(0x5F);
    expect(FcCharSetFirstPage($set, $map, $next))->toBe(0)
        ->and($map[2])->toBe(1 << 31)
        ->and(FcCharSetNextPage($set, $map, $next))->toBe(FC_CHARSET_DONE);
    FcCharSetDestroy($set);
});
