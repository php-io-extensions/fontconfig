<?php

declare(strict_types=1);

beforeEach(function (): void {
    if (! function_exists('FcFreeTypeQueryFace')) {
        test()->markTestSkipped('ext-freetype is not loaded, so the fcfreetype calls are not registered');
    }
});

/** @return array{0: FT_Face, 1: string} an ext-freetype face of a one-glyph font, and its file */
function freetypeFace(): array
{
    $file = outlineFont(sys_get_temp_dir().'/fc-ft-'.getmypid().'.ttf');
    FT_Init_FreeType($library);
    FT_New_Face($library, $file, 0, $face);

    return [$face, $file];
}

it('reads a face\'s glyph index and charset', function (): void {
    [$face] = freetypeFace();
    $charset = FcFreeTypeCharSet($face, null);
    $spaced = FcFreeTypeCharSetAndSpacing($face, null, $spacing);

    expect(FcFreeTypeCharIndex($face, 0x41))->toBe(1)
        ->and(FcFreeTypeCharIndex($face, 0x42))->toBe(0)
        ->and(FcCharSetHasChar($charset, 0x41))->toBeTrue()
        ->and(FcCharSetCount($charset))->toBe(1)
        ->and(FcCharSetEqual($charset, $spaced))->toBeTrue()
        ->and($spacing)->toBeInt();
});

it('queries a face', function (): void {
    [$face, $file] = freetypeFace();
    $pattern = FcFreeTypeQueryFace($face, $file, 0, null);

    expect(FcPatternGetString($pattern, FC_FILE, 0, $queried))->toBe(FcResultMatch)
        ->and($queried)->toBe($file);
});

it('adds a face to a pattern, and reads the same FT_Face back', function (): void {
    [$face] = freetypeFace();
    $pattern = FcPatternCreate();

    expect(FcPatternAddFTFace($pattern, FC_FT_FACE, $face))->toBeTrue()
        ->and(FcPatternGetFTFace($pattern, FC_FT_FACE, 0, $back))->toBe(FcResultMatch)
        ->and($back)->toBe($face)
        ->and(FcPatternGetFTFace($pattern, FC_FT_FACE, 1, $none))->toBe(FcResultNoId)
        ->and($none)->toBeNull();
});

it('refuses an FT_Face holding NULL where fontconfig reads it', function (): void {
    expect(fn () => FcFreeTypeQueryFace(FT_Face::fromPointer(0), 'face.ttf', 0, null))
        ->toThrow(ValueError::class, 'FcFreeTypeQueryFace(): Argument #1 ($face) holds NULL: it was released, or made from address 0');
});
