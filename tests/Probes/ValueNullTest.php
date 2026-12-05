<?php

declare(strict_types=1);

// Site fontconfig-value-null (outcome 1): an FcValue whose type names a pointer member holding NULL, given to a
// call that dereferences that member for that type (2.15.0): FcPatternAdd() and FcPatternAddWeak() copy a
// string or range, FcValueSave() copies a string or range, FcValueEqual() compares two strings, langsets or
// ranges, FcValuePrint() prints a matrix, charset, langset or range. The other members, and the other calls,
// take NULL.

beforeEach(fn () => requireProbeBuild());

dataset('value calls', [
    'FcPatternAdd, a string' => ['$v = new FcValue(); $v->type = FcTypeString; return FcPatternAdd(FcPatternCreate(), FC_FAMILY, $v, true);', 'Argument #3 ($value)'],
    'FcPatternAddWeak, a range' => ['$v = new FcValue(); $v->type = FcTypeRange; return FcPatternAddWeak(FcPatternCreate(), FC_SIZE, $v, true);', 'Argument #3 ($value)'],
    'FcValueSave, a string' => ['$v = new FcValue(); $v->type = FcTypeString; FcValueSave($v); return true;', 'Argument #1 ($v)'],
    'FcValueEqual, a langset' => ['$v = new FcValue(); $v->type = FcTypeLangSet; $w = new FcValue(); $w->type = FcTypeLangSet; $w->u = FcLangSetCreate(); return FcValueEqual($v, $w);', 'Argument #1 ($va)'],
    'FcValuePrint, a charset' => ['$v = new FcValue(); $v->type = FcTypeCharSet; FcValuePrint($v); return true;', 'Argument #1 ($v)'],
]);

it('refuses a pointer member holding NULL, which the call dereferences (SIGSEGV) without the refusal', function (string $code, string $argument): void {
    $kept = fcChild($code);
    $off = fcChild($code, 'fontconfig-value-null');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toEndWith("{$argument} holds NULL in u, which this call dereferences for its type")
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
})->with('value calls');

dataset('passing values', [
    'FcPatternAdd, a charset' => ['$v = new FcValue(); $v->type = FcTypeCharSet; return FcPatternAdd(FcPatternCreate(), FC_CHARSET, $v, true);'],
    'FcValuePrint, a string' => ['$v = new FcValue(); $v->type = FcTypeString; FcValuePrint($v); return true;'],
    'FcValueEqual, a string and an int' => ['$v = new FcValue(); $v->type = FcTypeString; $w = new FcValue(); $w->type = FcTypeInteger; $w->u = 1; return FcValueEqual($v, $w);'],
    'FcValueDestroy, a range' => ['$v = new FcValue(); $v->type = FcTypeRange; FcValueDestroy($v); return true;'],
]);

it('passes a NULL member to a call that takes it', function (string $code): void {
    $run = fcChild($code);

    expect($run['signal'])->toBeNull()
        ->and($run['threw'])->toBeNull()
        ->and($run['survived'])->toBeTrue();
})->with('passing values');
