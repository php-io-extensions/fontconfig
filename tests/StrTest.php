<?php

declare(strict_types=1);

it('copies, joins, downcases and splits strings', function (): void {
    expect(FcStrCopy('Example'))->toBe('Example')
        ->and(FcStrCopyFilename('/a/./b/../c'))->toBe('/a/c')
        ->and(FcStrPlus('foo', 'bar'))->toBe('foobar')
        ->and(FcStrDowncase('ExAmple'))->toBe('example')
        ->and(FcStrDirname('/a/b/c.ttf'))->toBe('/a/b')
        ->and(FcStrBasename('/a/b/c.ttf'))->toBe('c.ttf');
});

it('compares and searches strings', function (): void {
    expect(FcStrCmp('a', 'b'))->toBeLessThan(0)
        ->and(FcStrCmp('a', 'a'))->toBe(0)
        ->and(FcStrCmpIgnoreCase('ABC', 'abc'))->toBe(0)
        ->and(FcStrStr('hello world', 'wor'))->toBe('world')
        ->and(FcStrStr('hello', 'x'))->toBeNull()
        ->and(FcStrStrIgnoreCase('Hello World', 'WOR'))->toBe('World');
});

it('frees, by address, nothing for address 0', function (): void {
    FcStrFree(0);

    expect(true)->toBeTrue();
});

it('decodes and encodes UTF-8', function (): void {
    expect(FcUtf8ToUcs4("\u{20AC}", $ucs4, 3))->toBe(3)
        ->and($ucs4)->toBe(0x20AC)
        ->and(FcUtf8ToUcs4("\xC3", $ucs4, 1))->toBe(-1)
        ->and($ucs4)->toBeNull()
        ->and(FcUtf8Len("h\u{E9}\u{20AC}", 6, $nchar, $wchar))->toBeTrue()
        ->and([$nchar, $wchar])->toBe([3, 2])
        ->and(FcUcs4ToUtf8(0x20AC, $bytes))->toBe(3)
        ->and($bytes)->toBe("\u{20AC}");
});

it('decodes UTF-16 in either byte order', function (): void {
    expect(FcUtf16ToUcs4("\x20\xAC", FcEndianBig, $ucs4, 2))->toBe(2)
        ->and($ucs4)->toBe(0x20AC)
        ->and(FcUtf16ToUcs4("\xAC\x20", FcEndianLittle, $ucs4, 2))->toBe(2)
        ->and($ucs4)->toBe(0x20AC)
        ->and(FcUtf16Len("\x00h\x20\xAC", FcEndianBig, 4, $nchar, $wchar))->toBeTrue()
        ->and([$nchar, $wchar])->toBe([2, 2]);
});

it('refuses a length past the end of the string', function (): void {
    expect(fn () => FcUtf8Len('ab', 3, $nchar, $wchar))
        ->toThrow(ValueError::class, 'FcUtf8Len(): Argument #2 ($len) is past the end of the string, which holds 2 bytes');
});

it('keeps a set of strings, and lists it', function (): void {
    $set = FcStrSetCreate();

    expect(FcStrSetAdd($set, 'b'))->toBeTrue()
        ->and(FcStrSetAdd($set, 'a'))->toBeTrue()
        ->and(FcStrSetAddFilename($set, '/x/./y'))->toBeTrue()
        ->and(FcStrSetMember($set, 'a'))->toBeTrue()
        ->and(FcStrSetMember($set, '/x/y'))->toBeTrue()
        ->and(FcStrSetDel($set, 'a'))->toBeTrue()
        ->and(FcStrSetMember($set, 'a'))->toBeFalse();

    $other = FcStrSetCreate();
    FcStrSetAdd($other, '/x/y');
    FcStrSetAdd($other, 'b');
    expect(FcStrSetEqual($set, $other))->toBeTrue();

    $list = FcStrListCreate($set);
    expect(FcStrListNext($list))->toBe('b');
    FcStrListFirst($list);
    expect(drained($list))->toBe(['b', '/x/y'])
        ->and($list->pointer())->toBe(0);

    FcStrSetDestroy($other);
    FcStrSetDestroy($set);
    expect($set->pointer())->toBe(0);
});

it('keeps a set alive for its list until the list is done', function (): void {
    $set = FcStrSetCreate();
    FcStrSetAdd($set, 'a');
    $list = FcStrListCreate($set);
    FcStrSetDestroy($set);

    expect(drained($list))->toBe(['a']);
});
