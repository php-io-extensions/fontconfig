<?php

declare(strict_types=1);

// Site fontconfig-ft-face-null (outcome 1): FcFreeTypeCharSetAndSpacing() and FcFreeTypeQueryFace() read the
// FT_Face they are given with no check for NULL (fcfreetype.c at 2.15.0). An ext-freetype FT_Face whose
// pointer() is 0 (released by FT_Done_Face, or made by fromPointer(0)) gives them NULL. FcFreeTypeCharIndex()
// and FcFreeTypeCharSet() check for it.

beforeEach(function (): void {
    requireProbeBuild();
    if (! function_exists('FcFreeTypeQueryFace')) {
        test()->markTestSkipped('ext-freetype is not loaded, so the fcfreetype calls are not registered');
    }
});

dataset('face calls', [
    'FcFreeTypeCharSetAndSpacing' => ['return FcFreeTypeCharSetAndSpacing(FT_Face::fromPointer(0), null, $spacing);'],
    'FcFreeTypeQueryFace' => ['return FcFreeTypeQueryFace(FT_Face::fromPointer(0), "face.ttf", 0, null);'],
]);

it('refuses an FT_Face holding NULL, which fontconfig reads (SIGSEGV) without the refusal', function (string $code): void {
    $kept = fcChild($code);
    $off = fcChild($code, 'fontconfig-ft-face-null');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toEndWith('Argument #1 ($face) holds NULL: it was released, or made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
})->with('face calls');

it('passes an FT_Face holding NULL to FcFreeTypeCharIndex, which answers 0', function (): void {
    expect(fcChild('return FcFreeTypeCharIndex(FT_Face::fromPointer(0), 0x41);')['result'])->toBe(0);
});
