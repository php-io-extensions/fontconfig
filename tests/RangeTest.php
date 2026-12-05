<?php

declare(strict_types=1);

it('makes ranges from doubles and integers, and reads them as doubles', function (): void {
    $double = FcRangeCreateDouble(1.5, 2.5);
    $integer = FcRangeCreateInteger(3, 7);

    expect(FcRangeGetDouble($double, $begin, $end))->toBeTrue()
        ->and([$begin, $end])->toBe([1.5, 2.5])
        ->and(FcRangeGetDouble($integer, $begin, $end))->toBeTrue()
        ->and([$begin, $end])->toBe([3.0, 7.0]);
});

it('copies a range, and destroys it', function (): void {
    $range = FcRangeCreateDouble(1.0, 2.0);
    $copy = FcRangeCopy($range);
    FcRangeDestroy($range);

    expect($range->pointer())->toBe(0)
        ->and(FcRangeGetDouble($copy, $begin, $end))->toBeTrue()
        ->and([$begin, $end])->toBe([1.0, 2.0])
        ->and(FcRangeGetDouble($range, $begin, $end))->toBeFalse()
        ->and($begin)->toBeNull();
});
