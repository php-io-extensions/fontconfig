<?php

declare(strict_types=1);

// Site fontconfig-null-handle (outcome 1): a call that dereferences the handle it is given with no check for
// NULL. FcConfigSubstitute and FcDefaultSubstitute dereference the pattern; FcFontMatch and FcFontSort assert it
// is not NULL and abort; FcObjectSetAdd reads the set's counts (fclist.c:49 at 2.15.0). The string set, string
// list, cache, atomic, langset, range and charset calls below, and FcPatternFindIter, read their handle the same
// way. A handle that holds NULL (destroyed by its destroy call, or made by fromPointer(0)) gives them NULL.

beforeEach(fn () => requireProbeBuild());

it('refuses a destroyed pattern in FcConfigSubstitute, which dereferences it (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $pattern = FcNameParse('monospace');
        FcPatternDestroy($pattern);

        return FcConfigSubstitute(null, $pattern, FcMatchPattern);
    PHP;

    $kept = fcChild($code);
    $off = fcChild($code, 'fontconfig-null-handle');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: FcConfigSubstitute(): Argument #2 ($p) holds NULL: it was destroyed, or made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses a NULL pattern in FcFontMatch, which asserts and aborts (SIGABRT) without the refusal', function (): void {
    $code = 'return FcFontMatch(null, FcPattern::fromPointer(0), $result);';

    $kept = fcChild($code);
    $off = fcChild($code, 'fontconfig-null-handle');

    expect($kept['threw'])->toBe('ValueError: FcFontMatch(): Argument #2 ($p) holds NULL: it was destroyed, or made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGABRT);
});

it('refuses an add to a destroyed object set, which dereferences NULL (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $os = FcObjectSetCreate();
        FcObjectSetDestroy($os);

        return FcObjectSetAdd($os, 'family');
    PHP;

    $kept = fcChild($code);
    $off = fcChild($code, 'fontconfig-null-handle');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: FcObjectSetAdd(): Argument #1 ($os) holds NULL: it was destroyed, or made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('passes a NULL pattern to FcPatternGetString, which answers FcResultNoMatch', function (): void {
    expect(fcChild('return FcPatternGetString(FcPattern::fromPointer(0), FC_FAMILY, 0, $s);')['result'])->toBe(1);
});

// One call of each other kind of handle the site guards (2.15.0): each reads the handle with no check for NULL.
dataset('handle calls', [
    'FcStrSetAdd, a string set' => ['return FcStrSetAdd(FcStrSet::fromPointer(0), "a");', 'Argument #1 ($set)'],
    'FcStrListNext, a string list' => ['return FcStrListNext(FcStrList::fromPointer(0));', 'Argument #1 ($list)'],
    'FcCacheNumFont, a cache' => ['return FcCacheNumFont(FcCache::fromPointer(0));', 'Argument #1 ($c)'],
    'FcAtomicLock, an atomic' => ['return FcAtomicLock(FcAtomic::fromPointer(0));', 'Argument #1 ($atomic)'],
    'FcLangSetAdd, a langset' => ['return FcLangSetAdd(FcLangSet::fromPointer(0), "en");', 'Argument #1 ($ls)'],
    'FcRangeCopy, a range' => ['return FcRangeCopy(FcRange::fromPointer(0));', 'Argument #1 ($r)'],
    'FcCharSetCoverage, a charset' => ['return FcCharSetCoverage(FcCharSet::fromPointer(0), 0, $map);', 'Argument #1 ($a)'],
    'FcPatternFindIter, a pattern' => ['return FcPatternFindIter(FcPattern::fromPointer(0), new FcPatternIter(), FC_FAMILY);', 'Argument #1 ($pat)'],
]);

it('refuses a handle holding NULL, which the call reads (SIGSEGV) without the refusal', function (string $code, string $argument): void {
    $kept = fcChild($code);
    $off = fcChild($code, 'fontconfig-null-handle');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toEndWith("{$argument} holds NULL: it was destroyed, or made from address 0")
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
})->with('handle calls');

dataset('passing handles', [
    'FcStrSetDestroy' => ['FcStrSetDestroy(FcStrSet::fromPointer(0)); return true;'],
    'FcAtomicDestroy' => ['FcAtomicDestroy(FcAtomic::fromPointer(0)); return true;'],
    'FcDirCacheUnload' => ['FcDirCacheUnload(FcCache::fromPointer(0)); return true;'],
    'FcPatternIterStart' => ['FcPatternIterStart(FcPattern::fromPointer(0), new FcPatternIter()); return true;'],
    'FcFileScan' => ['return FcFileScan(FcFontSet::fromPointer(0), FcStrSet::fromPointer(0), null, null, "/nonexistent", false) || true;'],
]);

it('passes a NULL handle to a call that takes it', function (string $code): void {
    $run = fcChild($code);

    expect($run['signal'])->toBeNull()
        ->and($run['threw'])->toBeNull()
        ->and($run['survived'])->toBeTrue();
})->with('passing handles');
