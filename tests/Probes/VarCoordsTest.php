<?php

declare(strict_types=1);

// Site freetype-var-coords-length (outcome 1): FT_Set_Var_Design_Coordinates reads $num_coords values
// from $coords, up to the font's axis count. A count larger than the list makes FreeType read past the
// copy of the list.

beforeEach(fn () => requireProbeBuild());

it('refuses a coordinate count past the list, which FreeType reads past (SIGSEGV) without the refusal', function (): void {
    // variableFont() has four axes: with one value given, FreeType reads three more past it.
    $code = sprintf(<<<'PHP'
        FT_Init_FreeType($lib);
        FT_New_Face($lib, '%s', 0, $face);

        return FT_Set_Var_Design_Coordinates($face, 4, [900 << 16]);
    PHP, variableFont());

    $kept = ftChild($code, null, gmalloc: true);
    $off = ftChild($code, 'freetype-var-coords-length', gmalloc: true);

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: FT_Set_Var_Design_Coordinates(): Argument #2 ($num_coords) must be between 0 and the number of elements in argument #3 ($coords)')
        ->and($off['signal'])->toBeIn([PROBE_SIGSEGV, PROBE_SIGBUS]);
});
