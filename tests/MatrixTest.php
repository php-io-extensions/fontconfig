<?php

declare(strict_types=1);

function matrix(float $xx, float $xy, float $yx, float $yy): FcMatrix
{
    $m = new FcMatrix();
    [$m->xx, $m->xy, $m->yx, $m->yy] = [$xx, $xy, $yx, $yy];

    return $m;
}

/** @return list<float> */
function cells(FcMatrix $m): array
{
    return [$m->xx, $m->xy, $m->yx, $m->yy];
}

it('copies and compares matrices', function (): void {
    $m = matrix(1.0, 2.0, 3.0, 4.0);
    $copy = FcMatrixCopy($m);

    expect($copy)->not->toBe($m)
        ->and(cells($copy))->toBe([1.0, 2.0, 3.0, 4.0])
        ->and(FcMatrixEqual($m, $copy))->toBeTrue()
        ->and(FcMatrixEqual($m, matrix(1.0, 0.0, 0.0, 1.0)))->toBeFalse();
});

it('multiplies two matrices into the first', function (): void {
    $result = new FcMatrix();
    FcMatrixMultiply($result, matrix(1.0, 2.0, 3.0, 4.0), matrix(5.0, 6.0, 7.0, 8.0));

    expect(cells($result))->toBe([19.0, 22.0, 43.0, 50.0]);
});

it('rotates, scales and shears a matrix in place', function (): void {
    $rotated = matrix(1.0, 0.0, 0.0, 1.0);
    FcMatrixRotate($rotated, 0.0, 1.0);
    $scaled = matrix(1.0, 0.0, 0.0, 1.0);
    FcMatrixScale($scaled, 2.0, 3.0);
    $sheared = matrix(1.0, 0.0, 0.0, 1.0);
    FcMatrixShear($sheared, 0.5, 0.25);

    expect(cells($rotated))->toBe([0.0, -1.0, 1.0, 0.0])
        ->and(cells($scaled))->toBe([2.0, 0.0, 0.0, 3.0])
        ->and(cells($sheared))->toBe([1.0, 0.5, 0.25, 1.0]);
});
