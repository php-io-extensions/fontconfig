<?php

declare(strict_types=1);

it('creates, duplicates, compares and hashes patterns', function (): void {
    $pattern = FcPatternCreate();
    FcPatternAddString($pattern, FC_FAMILY, 'Example');
    FcPatternAddInteger($pattern, FC_WEIGHT, FC_WEIGHT_BOLD);
    $copy = FcPatternDuplicate($pattern);

    expect($copy)->not->toBe($pattern)
        ->and(FcPatternEqual($pattern, $copy))->toBeTrue()
        ->and(FcPatternHash($pattern))->toBe(FcPatternHash($copy));

    FcPatternAddDouble($copy, FC_SIZE, 12.0);
    expect(FcPatternEqual($pattern, $copy))->toBeFalse();

    $os = FcObjectSetCreate();
    FcObjectSetAdd($os, FC_FAMILY);
    expect(FcPatternEqualSubset($pattern, $copy, $os))->toBeTrue();

    FcPatternDestroy($copy);
    FcPatternDestroy($pattern);
});

it('keeps a pattern alive for each reference until as many destroys', function (): void {
    $pattern = FcPatternCreate();
    FcPatternReference($pattern);
    FcPatternDestroy($pattern);

    expect($pattern->pointer())->not->toBe(0);
    FcPatternDestroy($pattern);
    expect($pattern->pointer())->toBe(0);
});

it('filters a pattern to the objects of a set', function (): void {
    $pattern = FcNameParse('Example:bold:size=12');
    $os = FcObjectSetCreate();
    FcObjectSetAdd($os, FC_FAMILY);
    $filtered = FcPatternFilter($pattern, $os);

    expect(FcPatternGetString($filtered, FC_FAMILY, 0, $family))->toBe(FcResultMatch)
        ->and($family)->toBe('Example')
        ->and(FcPatternGetDouble($filtered, FC_SIZE, 0, $size))->toBe(FcResultNoMatch)
        ->and(FcPatternEqual(FcPatternFilter($pattern, null), $pattern))->toBeTrue();
});

it('adds and reads back each kind of value', function (): void {
    $pattern = FcPatternCreate();
    $matrix = new FcMatrix();
    $matrix->xx = 2.0;
    $matrix->yy = 3.0;
    $charset = FcCharSetCreate();
    FcCharSetAddChar($charset, 0x41);
    $langset = FcLangSetCreate();
    FcLangSetAdd($langset, 'en');
    $range = FcRangeCreateDouble(8.0, 24.0);

    expect(FcPatternAddBool($pattern, FC_OUTLINE, true))->toBeTrue()
        ->and(FcPatternAddMatrix($pattern, FC_MATRIX, $matrix))->toBeTrue()
        ->and(FcPatternAddCharSet($pattern, FC_CHARSET, $charset))->toBeTrue()
        ->and(FcPatternAddLangSet($pattern, FC_LANG, $langset))->toBeTrue()
        ->and(FcPatternAddRange($pattern, FC_SIZE, $range))->toBeTrue();

    expect(FcPatternGetBool($pattern, FC_OUTLINE, 0, $outline))->toBe(FcResultMatch)
        ->and($outline)->toBeTrue()
        ->and(FcPatternGetMatrix($pattern, FC_MATRIX, 0, $m))->toBe(FcResultMatch)
        ->and([$m->xx, $m->xy, $m->yx, $m->yy])->toBe([2.0, 0.0, 0.0, 3.0])
        ->and(FcPatternGetCharSet($pattern, FC_CHARSET, 0, $c))->toBe(FcResultMatch)
        ->and(FcCharSetHasChar($c, 0x41))->toBeTrue()
        ->and(FcPatternGetLangSet($pattern, FC_LANG, 0, $l))->toBe(FcResultMatch)
        ->and(FcLangSetHasLang($l, 'en'))->toBe(FcLangEqual)
        ->and(FcPatternGetRange($pattern, FC_SIZE, 0, $r))->toBe(FcResultMatch)
        ->and(FcRangeGetDouble($r, $begin, $end))->toBeTrue()
        ->and([$begin, $end])->toBe([8.0, 24.0])
        ->and(FcPatternGetMatrix($pattern, FC_FAMILY, 0, $none))->toBe(FcResultNoMatch)
        ->and($none)->toBeNull();
});

it('adds an FcValue strongly or weakly, and answers its binding', function (): void {
    $pattern = FcPatternCreate();
    $value = new FcValue();
    $value->type = FcTypeString;
    $value->u = 'Example';

    expect(FcPatternAdd($pattern, FC_FAMILY, $value, true))->toBeTrue()
        ->and(FcPatternAddWeak($pattern, FC_FAMILY, $value, true))->toBeTrue()
        ->and(FcPatternGet($pattern, FC_FAMILY, 0, $got))->toBe(FcResultMatch)
        ->and($got->type)->toBe(FcTypeString)
        ->and($got->u)->toBe('Example')
        ->and(FcPatternGetWithBinding($pattern, FC_FAMILY, 0, $v, $binding))->toBe(FcResultMatch)
        ->and($binding)->toBe(FcValueBindingStrong)
        ->and(FcPatternGetWithBinding($pattern, FC_FAMILY, 1, $v, $binding))->toBe(FcResultMatch)
        ->and($binding)->toBe(FcValueBindingWeak)
        ->and(FcPatternGet($pattern, FC_FAMILY, 2, $missing))->toBe(FcResultNoId)
        ->and($missing)->toBeNull();
});

it('removes one value, and deletes an object', function (): void {
    $pattern = FcNameParse('A,B:bold');

    expect(FcPatternRemove($pattern, FC_FAMILY, 0))->toBeTrue()
        ->and(FcPatternGetString($pattern, FC_FAMILY, 0, $family))->toBe(FcResultMatch)
        ->and($family)->toBe('B')
        ->and(FcPatternDel($pattern, FC_FAMILY))->toBeTrue()
        ->and(FcPatternGetString($pattern, FC_FAMILY, 0, $family))->toBe(FcResultNoMatch)
        ->and(FcPatternDel($pattern, FC_FAMILY))->toBeFalse();
});

it('formats and unparses a pattern', function (): void {
    $pattern = FcNameParse('Example:size=12');

    expect(FcPatternFormat($pattern, '%{family} %{size}'))->toBe('Example 12')
        ->and(FcNameUnparse($pattern))->toBe('Example-12');
});

it('prints a pattern and a value to the process\'s stdout', function (): void {
    $run = fcChild('FcPatternPrint(FcNameParse("Example")); $v = new FcValue(); $v->type = FcTypeInteger; $v->u = 7; FcValuePrint($v); fflush(STDOUT); return true;');

    expect($run['stdout'])->toContain('family: "Example"(s)')
        ->and($run['stdout'])->toContain('7(i)');
});

it('walks a pattern\'s objects with an iterator', function (): void {
    $pattern = FcNameParse('A,B:size=12');
    $iter = new FcPatternIter();
    FcPatternIterStart($pattern, $iter);

    $seen = [];
    do {
        expect(FcPatternIterIsValid($pattern, $iter))->toBeTrue();
        $seen[FcPatternIterGetObject($pattern, $iter)] = FcPatternIterValueCount($pattern, $iter);
    } while (FcPatternIterNext($pattern, $iter));

    // FcPatternIterNext answers false past the last object, and leaves the iterator on it.
    expect($seen)->toBe([FC_FAMILY => 2, FC_SIZE => 1])
        ->and(FcPatternIterGetObject($pattern, $iter))->toBe(FC_SIZE)
        ->and(FcPatternIterIsValid($pattern, new FcPatternIter()))->toBeFalse();
});

it('finds an object with an iterator, and reads its values', function (): void {
    $pattern = FcNameParse('A,B:size=12');
    $iter = new FcPatternIter();
    $other = new FcPatternIter();

    expect(FcPatternFindIter($pattern, $iter, FC_FAMILY))->toBeTrue()
        ->and(FcPatternIterGetValue($pattern, $iter, 1, $value, $binding))->toBe(FcResultMatch)
        ->and($value->u)->toBe('B')
        ->and($binding)->toBe(FcValueBindingStrong)
        ->and(FcPatternIterGetValue($pattern, $iter, 2, $value, $binding))->toBe(FcResultNoId)
        ->and($value)->toBeNull()
        ->and(FcPatternFindIter($pattern, $other, FC_FAMILY))->toBeTrue()
        ->and(FcPatternIterEqual($pattern, $iter, $pattern, $other))->toBeTrue()
        ->and(FcPatternFindIter($pattern, $other, FC_WEIGHT))->toBeFalse();
});
