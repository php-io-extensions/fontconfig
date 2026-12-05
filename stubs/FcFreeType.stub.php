<?php

/**
 * fcfreetype: registered only when ext-freetype is loaded, since its calls read an ext-freetype FT_Face.
 *
 * @generate-function-entries
 */

function FcFreeTypeCharIndex(FT_Face $face, int $ucs4): int {}

/**
 * The charset belongs to the caller (FcCharSetDestroy); $spacing takes the face's FC_SPACING.
 *
 * @throws ValueError When $face holds NULL: fontconfig reads the face with no check.
 */
function FcFreeTypeCharSetAndSpacing(FT_Face $face, ?FcBlanks $blanks, ?int &$spacing): ?FcCharSet {}

/** The charset belongs to the caller (FcCharSetDestroy). */
function FcFreeTypeCharSet(FT_Face $face, ?FcBlanks $blanks): ?FcCharSet {}

/** $f is the ext-freetype FT_Face for the face the pattern holds, or null when the result is not FcResultMatch. */
function FcPatternGetFTFace(FcPattern $p, string $object, int $n, ?FT_Face &$f): int {}

function FcPatternAddFTFace(FcPattern $p, string $object, FT_Face $f): bool {}

/**
 * The pattern belongs to the caller (FcPatternDestroy).
 *
 * @throws ValueError When $face holds NULL: fontconfig reads the face with no check.
 */
function FcFreeTypeQueryFace(FT_Face $face, string $file, int $id, ?FcBlanks $blanks): ?FcPattern {}
