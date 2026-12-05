<?php

declare(strict_types=1);

/** A langset holding $langs, which the caller owns. */
function langset(string ...$langs): FcLangSet
{
    $set = FcLangSetCreate();
    foreach ($langs as $lang) {
        FcLangSetAdd($set, $lang);
    }

    return $set;
}

it('adds, deletes and matches languages', function (): void {
    $set = langset('en', 'fr');

    expect(FcLangSetHasLang($set, 'en'))->toBe(FcLangEqual)
        ->and(FcLangSetHasLang($set, 'en-gb'))->toBe(FcLangDifferentTerritory)
        ->and(FcLangSetHasLang($set, 'de'))->toBe(FcLangDifferentLang)
        ->and(FcLangSetDel($set, 'fr'))->toBeTrue()
        ->and(FcLangSetHasLang($set, 'fr'))->toBe(FcLangDifferentLang);
    FcLangSetDestroy($set);
    expect($set->pointer())->toBe(0);
});

it('copies, compares and hashes langsets', function (): void {
    $set = langset('en');
    $copy = FcLangSetCopy($set);

    expect($copy)->not->toBe($set)
        ->and(FcLangSetEqual($set, $copy))->toBeTrue()
        ->and(FcLangSetHash($set))->toBe(FcLangSetHash($copy))
        ->and(FcLangSetCompare($set, langset('fr')))->toBe(FcLangDifferentLang)
        ->and(FcLangSetContains(langset('en', 'fr'), $set))->toBeTrue()
        ->and(FcLangSetContains($set, langset('fr')))->toBeFalse();
});

it('unions and subtracts langsets, and lists their languages', function (): void {
    $union = FcLangSetUnion(langset('en'), langset('fr'));
    $langs = FcLangSetGetLangs(FcLangSetSubtract($union, langset('fr')));

    expect(FcLangSetHasLang($union, 'fr'))->toBe(FcLangEqual)
        ->and(FcStrSetMember($langs, 'en'))->toBeTrue()
        ->and(FcStrSetMember($langs, 'fr'))->toBeFalse();
    FcStrSetDestroy($langs);
});

it('normalizes a tag, and answers the languages fontconfig knows', function (): void {
    $langs = FcGetLangs();
    $defaults = FcGetDefaultLangs();

    expect(FcLangNormalize('zh_CN'))->toBe('zh-CN')
        ->and(FcLangNormalize('en_US'))->toBe('en')
        ->and(FcLangNormalize('XX'))->toBe('xx')
        ->and(FcCharSetHasChar(FcLangGetCharSet('en'), 0x41))->toBeTrue()
        ->and(FcLangGetCharSet('not-a-language'))->toBeNull()
        ->and(FcStrSetMember($langs, 'en'))->toBeTrue()
        ->and(drained(FcStrListCreate($defaults)))->not->toBeEmpty();
    FcStrSetDestroy($langs);
    FcStrSetDestroy($defaults);
});
