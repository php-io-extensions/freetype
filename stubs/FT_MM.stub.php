<?php

/** @generate-class-entries */

/**
 * An FT_MM_Var*, the axes and named instances of a variable font. FT_Get_MM_Var allocates it and
 * FT_Done_MM_Var frees it. fromPointer() trusts any address other than 0. The properties read the
 * FT_MM_Var fields of the same names each time PHP reads them; axis and namedstyle come back as lists of
 * fresh copies, num_axis and num_namedstyles long.
 */
final class FT_MM_Var
{
    public readonly int $num_axis;
    public readonly int $num_designs;
    public readonly int $num_namedstyles;
    /** @var list<FT_Var_Axis> */
    public readonly array $axis;
    /** @var list<FT_Var_Named_Style> */
    public readonly array $namedstyle;

    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** minimum, def and maximum are 16.16 fixed point. */
final class FT_Var_Axis
{
    public ?string $name = null;
    public int $minimum = 0;
    public int $def = 0;
    public int $maximum = 0;
    public int $tag = 0;
    public int $strid = 0;
}

/** coords holds one 16.16 design coordinate an axis. */
final class FT_Var_Named_Style
{
    public array $coords = [];
    public int $strid = 0;
    public int $psid = 0;
}

function FT_Get_MM_Var(FT_Face $face, ?FT_MM_Var &$amaster): int {}

function FT_Done_MM_Var(FT_Library $library, FT_MM_Var $amaster): int {}

/** $coords is a list of 16.16 design coordinates, or null; $num_coords is passed as given. */
function FT_Set_Var_Design_Coordinates(FT_Face $face, int $num_coords, ?array $coords): int {}
