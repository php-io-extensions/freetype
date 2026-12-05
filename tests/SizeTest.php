<?php

declare(strict_types=1);

it('sizes a face and reads the size metrics', function (): void {
    [$lib, $face] = monoFace();

    expect(FT_Set_Pixel_Sizes($face, 0, 32))->toBe(0)
        ->and($face->size)->toBeInstanceOf(FT_Size::class)
        ->and($face->size->metrics)->toBeInstanceOf(FT_Size_Metrics::class)
        ->and($face->size->metrics->y_ppem)->toBe(32)
        ->and(FT_Set_Char_Size($face, 0, 16 * 64, 72, 72))->toBe(0)
        ->and($face->size->metrics->y_ppem)->toBe(16)
        ->and($face->size->metrics->ascender)->toBeGreaterThan(0);
});

it('selects the strike of a bitmap face, and answers FreeType\'s error for a strike it lacks', function (): void {
    $bdf = implode("\n", [
        'STARTFONT 2.1', 'FONT -fixture-strike-medium-r-normal--12-120-75-75-c-80-iso10646-1', 'SIZE 12 75 75',
        'FONTBOUNDINGBOX 8 12 0 -2', 'STARTPROPERTIES 3', 'PIXEL_SIZE 12', 'FONT_ASCENT 10', 'FONT_DESCENT 2', 'ENDPROPERTIES',
        'CHARS 1', 'STARTCHAR A', 'ENCODING 65', 'SWIDTH 666 0', 'DWIDTH 8 0', 'BBX 8 12 0 -2', 'BITMAP',
        ...array_fill(0, 12, 'FF'), 'ENDCHAR', 'ENDFONT', '',
    ]);
    FT_Init_FreeType($lib);

    expect(FT_New_Memory_Face($lib, $bdf, strlen($bdf), 0, $face))->toBe(0)
        ->and($face->face_flags & FT_FACE_FLAG_FIXED_SIZES)->toBe(FT_FACE_FLAG_FIXED_SIZES)
        ->and(FT_Select_Size($face, 0))->toBe(0)
        ->and($face->size->metrics->y_ppem)->toBe(12)
        ->and(FT_Select_Size($face, 1))->toBe(6)    // FT_Err_Invalid_Argument
        ->and(FT_Select_Size($face, -1))->toBe(6);
});

it('answers FreeType\'s error when a face with no strikes is asked for one', function (): void {
    FT_Init_FreeType($lib);
    FT_New_Face($lib, variableFont(), 0, $face);

    expect(FT_Select_Size($face, 0))->toBe(0x23);   // FT_Err_Invalid_Face_Handle
});

it('reads the OS/2 table', function (): void {
    [$lib, $face] = monoFace();
    $os2 = FT_Get_Sfnt_Table($face, FT_SFNT_OS2);

    expect($os2)->toBeInstanceOf(TT_OS2::class)
        ->and($os2->xAvgCharWidth)->toBe(1233)
        ->and($os2->yStrikeoutSize)->toBe(102)
        ->and($os2->panose)->toHaveCount(10)
        ->and(strlen($os2->achVendID))->toBe(4);
});

it('reads the head table, whose units per EM match the face record', function (): void {
    [$lib, $face] = monoFace();
    $head = FT_Get_Sfnt_Table($face, FT_SFNT_HEAD);

    expect($head)->toBeInstanceOf(TT_Header::class)
        ->and($head->Units_Per_EM)->toBe($face->units_per_EM)
        ->and($head->Created)->toHaveCount(2);
});

it('finds a glyph index, and 0 for a character the font lacks', function (): void {
    [$lib, $face] = monoFace();

    expect(FT_Get_Char_Index($face, ord('M')))->toBeGreaterThan(0)
        ->and(FT_Get_Char_Index($face, 0x4E2D))->toBe(0);
});
