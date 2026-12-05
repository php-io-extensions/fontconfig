<?php

declare(strict_types=1);

// Site fontconfig-nsets (outcome 1): FcFontSetList(), FcFontSetMatch() and FcFontSetSort() read nsets sets
// from the array they are given. An nsets past the end of $sets reads past the array.
//
// Site fontconfig-utf-length (outcome 1): FcUtf8Len() and FcUtf16Len() read len bytes of the string they are
// given, a NUL decoding as a character. A len past the string's end reads past it. The string here fills a
// 4 MiB block exactly (24 bytes of zend_string header, the bytes, the terminating NUL), so its end is a page
// end. FcUtf8ToUcs4() and FcUtf16ToUcs4() decode one character and are not refused: the first stops at the
// string's NUL, a byte that does not continue a sequence; the second reads at most two bytes past it, inside
// the string's allocation.

beforeEach(fn () => requireProbeBuild());

dataset('set calls', [
    'FcFontSetList' => ['return FcFontSetList(null, [], 0x10000000, FcPatternCreate(), null);'],
    'FcFontSetMatch' => ['return FcFontSetMatch(null, [], 0x10000000, FcPatternCreate(), $result);'],
    'FcFontSetSort' => ['return FcFontSetSort(null, [], 0x10000000, FcPatternCreate(), true, $csp, $result);'],
]);

it('refuses an nsets past the end of $sets, which reads past the array (SIGSEGV) without the refusal', function (string $code): void {
    $kept = fcChild($code);
    $off = fcChild($code, 'fontconfig-nsets');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toEndWith('Argument #3 ($nsets) is past the end of $sets, which holds 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
})->with('set calls');

it('passes an nsets of 0 with an empty array, which fontconfig reads none of', function (): void {
    expect(fcChild('return FcFontSetMatch(null, [], 0, FcPatternCreate(), $result);')['threw'])->toBeNull();
});

dataset('utf calls', [
    'FcUtf8Len' => ['return FcUtf8Len($s, strlen($s) + 0x100000, $nchar, $wchar);', "'a'"],
    'FcUtf16Len' => ['return FcUtf16Len($s, FcEndianBig, strlen($s) + 0x100000, $nchar, $wchar);', "\"\\0a\""],
]);

it('refuses a len past the end of the string, which reads past it (SIGSEGV or SIGBUS) without the refusal', function (string $call, string $unit): void {
    $code = <<<PHP
        \$n = 4 * 1024 * 1024 - 24 - 1;
        \$s = substr(str_repeat({$unit}, \$n), 0, \$n);
        {$call}
    PHP;

    $kept = fcChild($code);
    $off = fcChild($code, 'fontconfig-utf-length');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toContain('is past the end of the string, which holds 4194279 bytes')
        ->and($off['signal'])->toBeIn([PROBE_SIGSEGV, PROBE_SIGBUS]);
})->with('utf calls');

dataset('one-character calls', [
    'FcUtf8ToUcs4, a lead byte with no continuation' => ['return FcUtf8ToUcs4(chr(0xF0), $dst, 0x100000);', -1],
    'FcUtf16ToUcs4, a high surrogate with no low one' => ['return FcUtf16ToUcs4(chr(0xD8), FcEndianBig, $dst, 0x100000);', 0],
]);

it('passes a len past the end of the string to a call that decodes one character', function (string $code, int $read): void {
    $run = fcChild($code);

    expect($run['signal'])->toBeNull()
        ->and($run['threw'])->toBeNull()
        ->and($run['result'])->toBe($read);
})->with('one-character calls');
