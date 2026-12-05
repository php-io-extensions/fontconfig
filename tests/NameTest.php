<?php

declare(strict_types=1);

it('answers the object type fontconfig keeps for a name, and an unknown type for a name it does not know', function (): void {
    $type = FcNameGetObjectType(FC_FAMILY);
    $other = FcNameGetObjectType('not-an-object');

    expect($type->object)->toBe(FC_FAMILY)
        ->and($type->type)->toBe(FcTypeString)
        ->and($other->object)->toBe('not-an-object')
        ->and($other->type)->toBe(FcTypeUnknown);
});

it('answers the constants fontconfig keeps for a name', function (): void {
    $bold = FcNameGetConstant('bold');

    expect([$bold->name, $bold->object, $bold->value])->toBe(['bold', FC_WEIGHT, FC_WEIGHT_BOLD])
        ->and(FcNameGetConstantFor('bold', FC_WEIGHT)->value)->toBe(FC_WEIGHT_BOLD)
        ->and(FcNameGetConstant('not-a-constant'))->toBeNull()
        ->and(FcNameConstant('bold', $value))->toBeTrue()
        ->and($value)->toBe(FC_WEIGHT_BOLD)
        ->and(FcNameConstant('not-a-constant', $value))->toBeFalse()
        ->and($value)->toBeNull();
});

it('registers no object types and no constants, as fontconfig 2.15.0 does', function (): void {
    $type = new FcObjectType();
    $type->object = 'example';
    $type->type = FcTypeString;
    $constant = new FcConstant();
    $constant->name = 'example';
    $constant->object = FC_WEIGHT;
    $constant->value = 1;

    expect(FcNameRegisterObjectTypes([$type], 1))->toBeFalse()
        ->and(FcNameUnregisterObjectTypes([$type], 1))->toBeFalse()
        ->and(FcNameRegisterConstants([$constant], 1))->toBeFalse()
        ->and(FcNameUnregisterConstants([$constant], 1))->toBeFalse();
});

it('converts weights between fontconfig and OpenType', function (): void {
    expect(FcWeightFromOpenType(700))->toBe(FC_WEIGHT_BOLD)
        ->and(FcWeightToOpenType(FC_WEIGHT_BOLD))->toBe(700);
});
