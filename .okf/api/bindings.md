---
type: API
title: Bindings
description: Every bound FreeType function, handle, struct and constant group, by the stub that declares it.
resource: stubs/
tags: [freetype, api]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-04T18:00:00-05:00 }
sources:
  - id: stubs
    resource: stubs/
    title: The stubs
---

# Overview

| Stub | C file | Functions | Classes | Constants |
|---|---|---|---|---|
| `freetype.stub.php` | `src/freetype.c` | — | — | `FT_FACE_FLAG_*`, `FT_STYLE_FLAG_*`, `FT_SFNT_*` |
| `FT_Face.stub.php` | `src/FT_Face.c` | `FT_Init_FreeType`, `FT_Done_FreeType`, `FT_New_Face`, `FT_New_Memory_Face`, `FT_Done_Face` | `FT_Library`, `FT_Face`, `FT_Bitmap_Size` | — |
| `FT_Size.stub.php` | `src/FT_Size.c` | `FT_Set_Char_Size`, `FT_Set_Pixel_Sizes`, `FT_Select_Size`, `FT_Get_Sfnt_Table`, `FT_Get_Char_Index` | `FT_Size`, `FT_Size_Metrics`, `TT_Header`, `TT_HoriHeader`, `TT_VertHeader`, `TT_OS2`, `TT_Postscript`, `TT_PCLT`, `TT_MaxProfile` | — |
| `FT_Glyph.stub.php` | `src/FT_Glyph.c` | `FT_Load_Glyph`, `FT_Render_Glyph`, `FT_Bitmap_Init`, `FT_Bitmap_Convert`, `FT_Bitmap_Done`, `FT_Set_Transform`, `FT_Outline_Embolden`, `FT_Outline_Decompose` | `FT_GlyphSlot`, `FT_Outline`, `FT_Glyph_Metrics`, `FT_Vector`, `FT_Matrix`, `FT_Bitmap`, `FT_Outline_Funcs` | `FT_LOAD_*`, `FT_RENDER_MODE_*`, `FT_PIXEL_MODE_*`, `FT_OUTLINE_*`, `FT_CURVE_TAG_*` |
| `FT_MM.stub.php` | `src/FT_MM.c` | `FT_Get_MM_Var`, `FT_Done_MM_Var`, `FT_Set_Var_Design_Coordinates` | `FT_MM_Var`, `FT_Var_Axis`, `FT_Var_Named_Style` | — |

`FT_GLYPH_FORMAT_*` are not bound yet: ext-guard's C header reader does not see enum members declared through `FT_IMAGE_TAG( … )`.[^stubs]

`FT_Face` properties: `num_faces`, `face_index`, `face_flags`, `style_flags`, `num_glyphs`, `family_name`, `style_name`, `num_fixed_sizes`, `available_sizes` (a list of `num_fixed_sizes` `FT_Bitmap_Size` copies), `units_per_EM`, `ascender`, `descender`, `height`, `max_advance_width`, `max_advance_height`, `underline_position`, `underline_thickness`, `glyph`, `size`. `FT_Size`: `metrics`. `FT_GlyphSlot`: `glyph_index`, `metrics`, `linearHoriAdvance`, `linearVertAdvance`, `advance`, `format`, `bitmap`, `bitmap_left`, `bitmap_top`, `outline`. `FT_Outline`: `n_contours`, `n_points`, `points`, `tags`, `contours`, `flags`, the three arrays as addresses. `FT_MM_Var`: `num_axis`, `num_designs`, `num_namedstyles`, `axis` (a list of `num_axis` `FT_Var_Axis` copies), `namedstyle` (a list of `num_namedstyles` `FT_Var_Named_Style` copies, each `coords` a list of `num_axis` 16.16 ints).

`FT_Set_Var_Design_Coordinates` takes its `FT_Fixed *` as a list of ints or `null`; `phpft_fixed_list` (marshal) copies it and throws a TypeError at the first element that is not an int. A count past the list, or below 0, is refused (site `freetype-var-coords-length`): FreeType reads that many values, up to the font's axis count. `null` with a count passes NULL, and FreeType answers `0x06`.

`FT_Bitmap_Convert` and `FT_Bitmap_Done` copy each `FT_Bitmap` argument into a C struct for the call, `buffer` and `palette` as the addresses they hold, and replace the by-reference one with a copy of what FreeType wrote: `FT_Bitmap_Convert`'s target holds the buffer it allocated with the library's memory, and `FT_Bitmap_Done` frees it and leaves an empty bitmap.

[^stubs]: The stubs
