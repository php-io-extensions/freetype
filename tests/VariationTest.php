<?php

declare(strict_types=1);

/** Glyph 1 of a face, loaded unscaled: its advance and the points of its outline as [x, y] pairs. */
function variedGlyph(FT_Face $face): array
{
    expect(FT_Load_Glyph($face, 1, FT_LOAD_NO_SCALE))->toBe(0);
    $points = [];
    $funcs = new FT_Outline_Funcs();
    $funcs->move_to = function (FT_Vector $to) use (&$points): int { $points[] = [$to->x, $to->y]; return 0; };
    $funcs->line_to = function (FT_Vector $to) use (&$points): int { $points[] = [$to->x, $to->y]; return 0; };
    $funcs->conic_to = fn (): int => 0;
    $funcs->cubic_to = fn (): int => 0;
    FT_Outline_Decompose($face->glyph->outline, $funcs, null);

    return ['advance' => $face->glyph->advance->x, 'points' => $points];
}

function fixed(float $value): int
{
    return (int) round($value * 65536);
}

it('reads a variable font\'s axes and named instances through FT_Get_MM_Var', function (): void {
    FT_Init_FreeType($lib);
    FT_New_Face($lib, variableFont(), 0, $face);

    expect(FT_Get_MM_Var($face, $mm))->toBe(0)
        ->and($mm)->toBeInstanceOf(FT_MM_Var::class)
        ->and($mm->num_axis)->toBe(4)
        ->and(array_map(fn (FT_Var_Axis $a): array => [pack('N', $a->tag), $a->minimum, $a->def, $a->maximum, $a->strid], $mm->axis))->toBe([
            ['wght', fixed(100), fixed(400), fixed(900), 256],
            ['wdth', fixed(50), fixed(100), fixed(200), 257],
            ['opsz', fixed(8), fixed(12), fixed(144), 258],
            ['slnt', fixed(-10), 0, 0, 259],
        ])
        ->and(array_map(fn (FT_Var_Axis $a): ?string => $a->name, $mm->axis))->toBe(['Weight', 'Width', 'OpticalSize', 'Slant'])
        // The font's two instances, then one FreeType adds for the default instance the font does not name.
        ->and($mm->num_namedstyles)->toBe(3)
        ->and(array_map(fn (FT_Var_Named_Style $s): array => [$s->coords, $s->strid, $s->psid], array_slice($mm->namedstyle, 0, 2)))->toBe([
            [[fixed(700), fixed(150), fixed(12), fixed(-10)], 300, 0xFFFF],
            [[fixed(200), fixed(100), fixed(12), 0], 301, 0xFFFF],
        ]);

    expect(FT_Done_MM_Var($lib, $mm))->toBe(0);
    FT_Done_FreeType($lib);
});

it('answers FreeType\'s error and a null FT_MM_Var for a font that does not vary', function (): void {
    FT_Init_FreeType($lib);
    FT_New_Face($lib, monoFont(), 0, $face);

    expect(FT_Get_MM_Var($face, $mm))->toBe(6)   // FT_Err_Invalid_Argument
        ->and($mm)->toBeNull();

    FT_Done_FreeType($lib);
});

it('lets FT_Done_MM_Var go of the record: the handle holds NULL after it', function (): void {
    FT_Init_FreeType($lib);
    FT_New_Face($lib, variableFont(), 0, $face);
    FT_Get_MM_Var($face, $mm);

    expect(FT_MM_Var::fromPointer($mm->pointer()))->toBe($mm)
        ->and(FT_Done_MM_Var($lib, $mm))->toBe(0)
        ->and($mm->pointer())->toBe(0)
        ->and(fn () => $mm->num_axis)->toThrow(ValueError::class, 'FT_MM_Var holds NULL');

    FT_Done_FreeType($lib);
});

it('draws outlines and advances at the design coordinates FT_Set_Var_Design_Coordinates sets', function (): void {
    FT_Init_FreeType($lib);
    FT_New_Face($lib, variableFont(), 0, $face);

    $default = variedGlyph($face);
    expect(FT_Set_Var_Design_Coordinates($face, 1, [fixed(900)]))->toBe(0);
    $heaviest = variedGlyph($face);
    expect(FT_Set_Var_Design_Coordinates($face, 1, [fixed(650)]))->toBe(0);
    $between = variedGlyph($face);
    expect(FT_Set_Var_Design_Coordinates($face, 1, [fixed(100)]))->toBe(0);
    $lightest = variedGlyph($face);

    expect($default)->toBe(['advance' => 600, 'points' => [[0, 0], [500, 0], [250, 500], [0, 0]]])
        ->and($heaviest)->toBe(['advance' => 800, 'points' => [[0, 0], [500, 0], [250, 600], [0, 0]]])
        ->and($between)->toBe(['advance' => 700, 'points' => [[0, 0], [500, 0], [250, 550], [0, 0]]])
        ->and($lightest['advance'])->toBe(500);

    FT_Done_FreeType($lib);
});

it('passes only the first num_coords values; with 0 every axis is back at its default', function (): void {
    FT_Init_FreeType($lib);
    FT_New_Face($lib, variableFont(), 0, $face);

    FT_Set_Var_Design_Coordinates($face, 1, [fixed(900), fixed(200)]);
    $first = variedGlyph($face);
    FT_Set_Var_Design_Coordinates($face, 0, [fixed(900)]);
    $none = variedGlyph($face);
    FT_Set_Var_Design_Coordinates($face, 1, [fixed(900)]);
    FT_Set_Var_Design_Coordinates($face, 0, null);
    $reset = variedGlyph($face);

    expect($first['advance'])->toBe(800)
        ->and($none['advance'])->toBe(600)
        ->and($reset['advance'])->toBe(600);

    FT_Done_FreeType($lib);
});

it('passes NULL coordinates with a count to FreeType, which answers its error', function (): void {
    FT_Init_FreeType($lib);
    FT_New_Face($lib, variableFont(), 0, $face);

    expect(FT_Set_Var_Design_Coordinates($face, 4, null))->toBe(6);   // FT_Err_Invalid_Argument

    FT_Done_FreeType($lib);
});

it('throws a TypeError for a coordinate that is not an int, without calling FreeType', function (): void {
    FT_Init_FreeType($lib);
    FT_New_Face($lib, variableFont(), 0, $face);
    FT_Set_Var_Design_Coordinates($face, 1, [fixed(900)]);

    expect(fn () => FT_Set_Var_Design_Coordinates($face, 2, [fixed(100), 1.5]))
        ->toThrow(TypeError::class, 'FT_Set_Var_Design_Coordinates(): Argument #3 ($coords) must be a list of int, float given at position 1')
        ->and(variedGlyph($face)['advance'])->toBe(800);

    FT_Done_FreeType($lib);
});

it('refuses a count larger than the list or below 0', function (): void {
    FT_Init_FreeType($lib);
    FT_New_Face($lib, variableFont(), 0, $face);
    $message = 'FT_Set_Var_Design_Coordinates(): Argument #2 ($num_coords) must be between 0 and the number of elements in argument #3 ($coords)';

    expect(fn () => FT_Set_Var_Design_Coordinates($face, 2, [fixed(900)]))->toThrow(ValueError::class, $message)
        ->and(fn () => FT_Set_Var_Design_Coordinates($face, -1, [fixed(900)]))->toThrow(ValueError::class, $message);

    FT_Done_FreeType($lib);
});
