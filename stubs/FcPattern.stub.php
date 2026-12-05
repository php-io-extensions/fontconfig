<?php

/** @generate-class-entries */

/**
 * An FcPattern. One PHP object per native pointer; dropping it does not call FcPatternDestroy(). A pattern
 * read from an FcFontSet belongs to the set: FcFontSetDestroy() releases it. Each FcPatternReference() is
 * one more FcPatternDestroy() before the handle holds NULL. fromPointer() trusts any address other than 0.
 */
final class FcPattern
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An FcCharSet. One read from a pattern belongs to the pattern; one a call returns belongs to the caller
 * (FcCharSetDestroy), and each FcCharSetCopy() is one more FcCharSetDestroy() before the handle holds NULL.
 * fromPointer() trusts any address other than 0.
 */
final class FcCharSet
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An FcLangSet. One read from a pattern belongs to the pattern; one a call returns belongs to the caller
 * (FcLangSetDestroy). fromPointer() trusts any address other than 0.
 */
final class FcLangSet
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An FcRange. One read from a pattern belongs to the pattern; one a call returns belongs to the caller
 * (FcRangeDestroy). fromPointer() trusts any address other than 0.
 */
final class FcRange
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An FcValue: $u holds the member $type names. FcTypeInteger an int, FcTypeDouble a float, FcTypeBool a bool,
 * FcTypeString a string, FcTypeMatrix an FcMatrix, FcTypeCharSet an FcCharSet, FcTypeLangSet an FcLangSet,
 * FcTypeRange an FcRange, FcTypeFTFace an ext-freetype FT_Face; null for NULL and for FcTypeVoid.
 */
final class FcValue
{
    public int $type = 0;
    public mixed $u = null;
}

final class FcMatrix
{
    public float $xx = 0.0;
    public float $xy = 0.0;
    public float $yx = 0.0;
    public float $yy = 0.0;
}

/** The caller's FcPatternIter: fontconfig's own state, read in and written back on each call. */
final class FcPatternIter
{
    public int $dummy1 = 0;
    public int $dummy2 = 0;
}

final class FcObjectType
{
    public ?string $object = null;
    public int $type = 0;
}

final class FcConstant
{
    public ?string $name = null;
    public ?string $object = null;
    public int $value = 0;
}

function FcNameParse(string $name): ?FcPattern {}

/** A copy of the name; null when fontconfig makes none. */
function FcNameUnparse(FcPattern $pat): ?string {}

/** fontconfig 2.15.0 registers no types: the call answers false. $types is an array of FcObjectType. */
function FcNameRegisterObjectTypes(array $types, int $ntype): bool {}

/** fontconfig 2.15.0 registers no types: the call answers false. $types is an array of FcObjectType. */
function FcNameUnregisterObjectTypes(array $types, int $ntype): bool {}

/** A copy of the record fontconfig keeps. */
function FcNameGetObjectType(string $object): ?FcObjectType {}

/** fontconfig 2.15.0 registers no constants: the call answers false. $consts is an array of FcConstant. */
function FcNameRegisterConstants(array $consts, int $nconsts): bool {}

/** fontconfig 2.15.0 registers no constants: the call answers false. $consts is an array of FcConstant. */
function FcNameUnregisterConstants(array $consts, int $nconsts): bool {}

/** A copy of the record fontconfig keeps. */
function FcNameGetConstant(string $string): ?FcConstant {}

/** A copy of the record fontconfig keeps. */
function FcNameGetConstantFor(string $string, string $object): ?FcConstant {}

/** $result is null when the call answers false. */
function FcNameConstant(string $string, ?int &$result): bool {}

function FcPatternCreate(): ?FcPattern {}

function FcPatternDuplicate(FcPattern $p): ?FcPattern {}

function FcPatternReference(FcPattern $p): void {}

/** A null $os keeps every object. */
function FcPatternFilter(FcPattern $p, ?FcObjectSet $os): ?FcPattern {}

function FcPatternDestroy(FcPattern $p): void {}

function FcPatternEqual(FcPattern $pa, FcPattern $pb): bool {}

function FcPatternEqualSubset(FcPattern $pa, FcPattern $pb, FcObjectSet $os): bool {}

function FcPatternHash(FcPattern $p): int {}

/** Prints with C stdio to the process's standard output, not through PHP's output. */
function FcPatternPrint(FcPattern $p): void {}

/** A copy of the formatted string; null when fontconfig makes none. */
function FcPatternFormat(FcPattern $pat, string $format): ?string {}

/** @throws ValueError When $value is an FcTypeString or FcTypeRange holding NULL: fontconfig copies it. */
function FcPatternAdd(FcPattern $p, string $object, FcValue $value, bool $append): bool {}

/** @throws ValueError When $value is an FcTypeString or FcTypeRange holding NULL: fontconfig copies it. */
function FcPatternAddWeak(FcPattern $p, string $object, FcValue $value, bool $append): bool {}

/** $v belongs to $p: its charset, langset and range are $p's, its string and matrix copies. Null when the result is not FcResultMatch. */
function FcPatternGet(FcPattern $p, string $object, int $id, ?FcValue &$v): int {}

/** As FcPatternGet(), with the value's FcValueBinding in $b. */
function FcPatternGetWithBinding(FcPattern $p, string $object, int $id, ?FcValue &$v, ?int &$b): int {}

function FcPatternIterStart(FcPattern $pat, FcPatternIter $iter): void {}

function FcPatternIterNext(FcPattern $pat, FcPatternIter $iter): bool {}

function FcPatternIterEqual(FcPattern $p1, FcPatternIter $i1, FcPattern $p2, FcPatternIter $i2): bool {}

function FcPatternFindIter(FcPattern $pat, FcPatternIter $iter, string $object): bool {}

function FcPatternIterIsValid(FcPattern $pat, FcPatternIter $iter): bool {}

/** The object's name; null when the iterator is not on one. */
function FcPatternIterGetObject(FcPattern $pat, FcPatternIter $iter): ?string {}

function FcPatternIterValueCount(FcPattern $pat, FcPatternIter $iter): int {}

/** $v belongs to $pat, as with FcPatternGet(). $v and $b are null when the result is not FcResultMatch. */
function FcPatternIterGetValue(FcPattern $pat, FcPatternIter $iter, int $id, ?FcValue &$v, ?int &$b): int {}

function FcPatternDel(FcPattern $p, string $object): bool {}

function FcPatternRemove(FcPattern $p, string $object, int $id): bool {}

function FcPatternAddInteger(FcPattern $p, string $object, int $i): bool {}

function FcPatternAddDouble(FcPattern $p, string $object, float $d): bool {}

function FcPatternAddString(FcPattern $p, string $object, string $s): bool {}

function FcPatternAddMatrix(FcPattern $p, string $object, FcMatrix $s): bool {}

function FcPatternAddCharSet(FcPattern $p, string $object, FcCharSet $c): bool {}

function FcPatternAddBool(FcPattern $p, string $object, bool $b): bool {}

function FcPatternAddLangSet(FcPattern $p, string $object, FcLangSet $ls): bool {}

function FcPatternAddRange(FcPattern $p, string $object, FcRange $r): bool {}

/** $s is a copy of the string the pattern holds, or null when the result is not FcResultMatch. */
function FcPatternGetString(FcPattern $p, string $object, int $n, ?string &$s): int {}

/** $i is null when the result is not FcResultMatch. */
function FcPatternGetInteger(FcPattern $p, string $object, int $n, ?int &$i): int {}

/** $d is null when the result is not FcResultMatch. fontconfig answers an integer value as a double. */
function FcPatternGetDouble(FcPattern $p, string $object, int $n, ?float &$d): int {}

/** $b is null when the result is not FcResultMatch; false for FcFalse and true for any other FcBool, FcDontCare too. */
function FcPatternGetBool(FcPattern $p, string $object, int $n, ?bool &$b): int {}

/** $c belongs to $p, or is null when the result is not FcResultMatch. */
function FcPatternGetCharSet(FcPattern $p, string $object, int $n, ?FcCharSet &$c): int {}

/** $s is a copy of the matrix the pattern holds, or null when the result is not FcResultMatch. */
function FcPatternGetMatrix(FcPattern $p, string $object, int $n, ?FcMatrix &$s): int {}

/** $ls belongs to $p, or is null when the result is not FcResultMatch. */
function FcPatternGetLangSet(FcPattern $p, string $object, int $n, ?FcLangSet &$ls): int {}

/** $r belongs to $p, or is null when the result is not FcResultMatch. */
function FcPatternGetRange(FcPattern $p, string $object, int $id, ?FcRange &$r): int {}

/**
 * fontconfig frees the value's string and matrix and destroys its charset, langset and range: the string and
 * matrix go as fontconfig's own copies, and each handle counts as destroyed.
 */
function FcValueDestroy(FcValue $v): void {}

/** @throws ValueError When both are one type, FcTypeString, FcTypeLangSet or FcTypeRange, and either holds NULL. */
function FcValueEqual(FcValue $va, FcValue $vb): bool {}

/**
 * The copy's charset, langset and range belong to the caller.
 *
 * @throws ValueError When $v is an FcTypeString or FcTypeRange holding NULL: fontconfig copies it.
 */
function FcValueSave(FcValue $v): FcValue {}

/**
 * Prints with C stdio to the process's standard output, not through PHP's output.
 *
 * @throws ValueError When $v is an FcTypeMatrix, FcTypeCharSet, FcTypeLangSet or FcTypeRange holding NULL.
 */
function FcValuePrint(FcValue $v): void {}

function FcMatrixCopy(FcMatrix $mat): ?FcMatrix {}

function FcMatrixEqual(FcMatrix $mat1, FcMatrix $mat2): bool {}

/** $result takes the product. */
function FcMatrixMultiply(FcMatrix $result, FcMatrix $a, FcMatrix $b): void {}

function FcMatrixRotate(FcMatrix $m, float $c, float $s): void {}

function FcMatrixScale(FcMatrix $m, float $sx, float $sy): void {}

function FcMatrixShear(FcMatrix $m, float $sh, float $sv): void {}

function FcCharSetCreate(): ?FcCharSet {}

function FcCharSetNew(): ?FcCharSet {}

function FcCharSetDestroy(FcCharSet $fcs): void {}

function FcCharSetAddChar(FcCharSet $fcs, int $ucs4): bool {}

function FcCharSetDelChar(FcCharSet $fcs, int $ucs4): bool {}

/** The same charset with one more reference, which the caller owns (FcCharSetDestroy). */
function FcCharSetCopy(FcCharSet $src): ?FcCharSet {}

function FcCharSetEqual(FcCharSet $a, FcCharSet $b): bool {}

function FcCharSetIntersect(FcCharSet $a, FcCharSet $b): ?FcCharSet {}

function FcCharSetUnion(FcCharSet $a, FcCharSet $b): ?FcCharSet {}

function FcCharSetSubtract(FcCharSet $a, FcCharSet $b): ?FcCharSet {}

function FcCharSetMerge(FcCharSet $a, FcCharSet $b, ?bool &$changed): bool {}

function FcCharSetHasChar(FcCharSet $fcs, int $ucs4): bool {}

function FcCharSetCount(FcCharSet $a): int {}

function FcCharSetIntersectCount(FcCharSet $a, FcCharSet $b): int {}

function FcCharSetSubtractCount(FcCharSet $a, FcCharSet $b): int {}

function FcCharSetIsSubset(FcCharSet $a, FcCharSet $b): bool {}

/** $map takes the FC_CHARSET_MAP_SIZE words of the first page's bitmap, $next the page after it. */
function FcCharSetFirstPage(FcCharSet $a, ?array &$map, ?int &$next): int {}

/** $next is the page to read, and takes the page after it; $map takes the page's FC_CHARSET_MAP_SIZE words. */
function FcCharSetNextPage(FcCharSet $a, ?array &$map, int &$next): int {}

/** $result takes the FC_CHARSET_MAP_SIZE words of the page's bitmap. */
function FcCharSetCoverage(FcCharSet $a, int $page, ?array &$result): int {}

function FcLangSetCreate(): ?FcLangSet {}

function FcLangSetDestroy(FcLangSet $ls): void {}

function FcLangSetCopy(FcLangSet $ls): ?FcLangSet {}

function FcLangSetAdd(FcLangSet $ls, string $lang): bool {}

function FcLangSetDel(FcLangSet $ls, string $lang): bool {}

function FcLangSetHasLang(FcLangSet $ls, string $lang): int {}

function FcLangSetCompare(FcLangSet $lsa, FcLangSet $lsb): int {}

function FcLangSetContains(FcLangSet $lsa, FcLangSet $lsb): bool {}

function FcLangSetEqual(FcLangSet $lsa, FcLangSet $lsb): bool {}

function FcLangSetHash(FcLangSet $ls): int {}

/** The set belongs to the caller (FcStrSetDestroy). */
function FcLangSetGetLangs(FcLangSet $ls): ?FcStrSet {}

function FcLangSetUnion(FcLangSet $a, FcLangSet $b): ?FcLangSet {}

function FcLangSetSubtract(FcLangSet $a, FcLangSet $b): ?FcLangSet {}

/** A copy of the normalized tag; null when fontconfig makes none. */
function FcLangNormalize(string $lang): ?string {}

/** The charset belongs to fontconfig. */
function FcLangGetCharSet(string $lang): ?FcCharSet {}

/** The set belongs to the caller (FcStrSetDestroy). */
function FcGetLangs(): ?FcStrSet {}

/** The set belongs to the caller (FcStrSetDestroy). */
function FcGetDefaultLangs(): ?FcStrSet {}

function FcRangeCreateDouble(float $begin, float $end): ?FcRange {}

function FcRangeCreateInteger(int $begin, int $end): ?FcRange {}

function FcRangeDestroy(FcRange $range): void {}

function FcRangeCopy(FcRange $r): ?FcRange {}

/** $begin and $end are null when the call answers false. */
function FcRangeGetDouble(FcRange $range, ?float &$begin, ?float &$end): bool {}

function FcWeightFromOpenType(int $ot_weight): int {}

function FcWeightToOpenType(int $fc_weight): int {}

function FcWeightFromOpenTypeDouble(float $ot_weight): float {}

function FcWeightToOpenTypeDouble(float $fc_weight): float {}
