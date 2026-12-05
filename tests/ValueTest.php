<?php

declare(strict_types=1);

function value(int $type, mixed $u): FcValue
{
    $v = new FcValue();
    $v->type = $type;
    $v->u = $u;

    return $v;
}

it('compares values as fontconfig does, an integer as a double', function (): void {
    expect(FcValueEqual(value(FcTypeString, 'a'), value(FcTypeString, 'a')))->toBeTrue()
        ->and(FcValueEqual(value(FcTypeString, 'a'), value(FcTypeString, 'b')))->toBeFalse()
        ->and(FcValueEqual(value(FcTypeInteger, 2), value(FcTypeDouble, 2.0)))->toBeTrue()
        ->and(FcValueEqual(value(FcTypeBool, true), value(FcTypeString, 'a')))->toBeFalse();
});

it('saves a copy of a value that fontconfig owns', function (): void {
    $saved = FcValueSave(value(FcTypeString, 'Example'));

    expect($saved->type)->toBe(FcTypeString)
        ->and($saved->u)->toBe('Example');
    FcValueDestroy($saved);
});

it('destroys the range a value holds', function (): void {
    $range = FcRangeCreateInteger(1, 2);
    FcValueDestroy(value(FcTypeRange, $range));

    expect($range->pointer())->toBe(0);
});

it('refuses a value whose u does not hold its type\'s member', function (): void {
    expect(fn () => FcValueSave(value(FcTypeCharSet, 'a')))
        ->toThrow(TypeError::class, 'FcValueSave(): Argument #1 ($v) must hold FcCharSet or null in u for its type, string given');
});
