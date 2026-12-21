<?php

declare(strict_types=1);

it('keeps a handle when another class boxes its address', function (): void {
    [$lib, $face] = monoFace();
    $slot = $face->glyph;
    $address = $slot->pointer();

    FT_Outline::fromPointer($address);

    expect($slot->pointer())->toBe($address)
        ->and($face->glyph)->toBe($slot);
});

it('answers isset and var_dump from the native record', function (): void {
    [$lib, $face] = monoFace();

    ob_start();
    var_dump($face);
    $dump = (string) ob_get_clean();

    expect(isset($face->family_name))->toBeTrue()
        ->and(isset($face->glyph))->toBeTrue()
        ->and(empty($face->num_glyphs))->toBeFalse()
        ->and($dump)->toContain('string('.strlen(monoFamily()).') "'.monoFamily().'"')
        ->and($dump)->not->toContain('uninitialized');
});

it('answers isset false for a handle that holds NULL, without throwing', function (): void {
    expect(isset(FT_Face::fromPointer(0)->family_name))->toBeFalse();
});

it('refuses a struct whose property was unset, instead of reading it as 0', function (): void {
    [$lib, $face] = monoFace();
    $delta = new FT_Vector();
    unset($delta->y);

    expect(fn () => FT_Set_Transform($face, null, $delta))
        ->toThrow(Error::class, 'must not be accessed before initialization');
});

it('drops released faces from their library', function (): void {
    FT_Init_FreeType($lib);
    FT_New_Face($lib, monoFont(), 0, $face);
    $reference = WeakReference::create($face);

    expect(FT_Done_Face($face))->toBe(0);
    unset($face);
    // The library prunes released children when it takes the next face.
    expect(FT_New_Face($lib, monoFont(), 0, $next))->toBe(0);
    expect($reference->get())->toBeNull();

    FT_Done_FreeType($lib);
});
