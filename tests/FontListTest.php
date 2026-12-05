<?php

declare(strict_types=1);

beforeEach(function (): void {
    $this->dir = sys_get_temp_dir().'/fc-font-list-'.getmypid().'-'.bin2hex(random_bytes(4));
    mkdir($this->dir);
    $this->path = outlineFont($this->dir.'/Fixturelist.ttf');
    $this->config = FcInitLoadConfigAndFonts();
    FcConfigAppFontAddFile($this->config, $this->path);
    $this->pattern = FcNameParse(':file='.addcslashes($this->path, '\\-:,='));
});

afterEach(function (): void {
    FcPatternDestroy($this->pattern);
    FcConfigDestroy($this->config);
    array_map('unlink', glob($this->dir.'/*'));
    rmdir($this->dir);
});

it('lists the faces a pattern names, with only the objects the set names', function (): void {
    $os = FcObjectSetCreate();
    expect(FcObjectSetAdd($os, FC_FILE))->toBeTrue()
        ->and(FcObjectSetAdd($os, FC_FAMILY))->toBeTrue();

    $set = FcFontList($this->config, $this->pattern, $os);
    $match = fileMatch($this->config, $this->path);
    FcPatternGetString($match, FC_FAMILY, 0, $matched);

    expect($set->nfont)->toBe(1)
        ->and(FcPatternGetString($set->fonts[0], FC_FILE, 0, $file))->toBe(FcResultMatch)
        ->and($file)->toBe($this->path)
        ->and(FcPatternGetString($set->fonts[0], FC_FAMILY, 0, $family))->toBe(FcResultMatch)
        ->and($family)->toBe($matched)
        ->and(FcPatternGetInteger($set->fonts[0], FC_INDEX, 0, $index))->toBe(FcResultNoMatch)
        ->and($index)->toBeNull();

    FcPatternDestroy($match);
    FcFontSetDestroy($set);
    FcObjectSetDestroy($os);
});

it('lists every object for a null object set', function (): void {
    $set = FcFontList($this->config, $this->pattern, null);

    expect($set->nfont)->toBe(1)
        ->and(FcPatternGetInteger($set->fonts[0], FC_INDEX, 0, $index))->toBe(FcResultMatch)
        ->and($index)->toBe(0);

    FcFontSetDestroy($set);
});

it('lists an empty set for a pattern no face meets', function (): void {
    $absent = FcNameParse(':file='.addcslashes($this->dir.'/absent.ttf', '\\-:,='));
    $set = FcFontList($this->config, $absent, null);

    expect($set->nfont)->toBe(0)
        ->and($set->fonts)->toBe([]);

    FcFontSetDestroy($set);
    FcPatternDestroy($absent);
});

it('releases the handle when the object set is destroyed', function (): void {
    $os = FcObjectSetCreate();
    FcObjectSetDestroy($os);

    expect($os->pointer())->toBe(0)
        ->and(FcObjectSet::fromPointer(0)->pointer())->toBe(0);
});
