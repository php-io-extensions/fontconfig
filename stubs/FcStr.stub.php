<?php

/** @generate-class-entries */

/**
 * An FcStrSet. One PHP object per native pointer; dropping it does not call FcStrSetDestroy().
 * fromPointer() trusts any address other than 0.
 */
final class FcStrSet
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An FcStrList. It keeps its set alive until FcStrListDone(). One PHP object per native pointer; dropping it
 * does not call FcStrListDone(). fromPointer() trusts any address other than 0.
 */
final class FcStrList
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** A copy; the string fontconfig made is freed. */
function FcStrCopy(string $s): ?string {}

/** A copy; the string fontconfig made is freed. */
function FcStrCopyFilename(string $s): ?string {}

/** A copy; the string fontconfig made is freed. */
function FcStrPlus(string $s1, string $s2): ?string {}

/** Frees, by address, a string fontconfig allocated. */
function FcStrFree(int $s): void {}

/** A copy; the string fontconfig made is freed. */
function FcStrDowncase(string $s): ?string {}

function FcStrCmpIgnoreCase(string $s1, string $s2): int {}

function FcStrCmp(string $s1, string $s2): int {}

/** $s1 from the match on, or null for none. */
function FcStrStrIgnoreCase(string $s1, string $s2): ?string {}

/** $s1 from the match on, or null for none. */
function FcStrStr(string $s1, string $s2): ?string {}

/** A copy; the string fontconfig made is freed. */
function FcStrDirname(string $file): ?string {}

/** A copy; the string fontconfig made is freed. */
function FcStrBasename(string $file): ?string {}

/** $dst takes the code point. Returns the bytes read, or -1. */
function FcUtf8ToUcs4(string $src_orig, ?int &$dst, int $len): int {}

/** @throws ValueError When $len is past the end of $string. */
function FcUtf8Len(string $string, int $len, ?int &$nchar, ?int &$wchar): bool {}

/** $dest takes the encoded bytes. Returns their count. */
function FcUcs4ToUtf8(int $ucs4, ?string &$dest): int {}

/** $dst takes the code point. Returns the bytes read, or 0. */
function FcUtf16ToUcs4(string $src_orig, int $endian, ?int &$dst, int $len): int {}

/** @throws ValueError When $len is past the end of $string. */
function FcUtf16Len(string $string, int $endian, int $len, ?int &$nchar, ?int &$wchar): bool {}

function FcStrSetCreate(): ?FcStrSet {}

function FcStrSetMember(FcStrSet $set, string $s): bool {}

function FcStrSetEqual(FcStrSet $sa, FcStrSet $sb): bool {}

function FcStrSetAdd(FcStrSet $set, string $s): bool {}

function FcStrSetAddFilename(FcStrSet $set, string $s): bool {}

function FcStrSetDel(FcStrSet $set, string $s): bool {}

function FcStrSetDestroy(FcStrSet $set): void {}

/** The list belongs to the caller (FcStrListDone). */
function FcStrListCreate(FcStrSet $set): ?FcStrList {}

function FcStrListFirst(FcStrList $list): void {}

/** A copy of the set's next string, or null at the end. */
function FcStrListNext(FcStrList $list): ?string {}

function FcStrListDone(FcStrList $list): void {}
