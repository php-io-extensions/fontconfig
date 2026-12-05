<?php

declare(strict_types=1);

it('converts a weight on fontconfig\'s scale to an OpenType weight', function (float $fontconfig, float $openType): void {
    expect(FcWeightToOpenTypeDouble($fontconfig))->toBe($openType);
})->with([
    'thin' => [0.0, 100.0],
    'extra light' => [40.0, 200.0],
    'regular' => [80.0, 400.0],
    'medium' => [100.0, 500.0],
    'bold' => [200.0, 700.0],
    'black' => [210.0, 900.0],
    'extra black' => [215.0, 1000.0],
    'between regular and medium' => [90.0, 450.0],
    'past the table' => [216.0, -1.0],
    'negative' => [-1.0, -1.0],
]);
