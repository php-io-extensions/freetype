# Log

## 2026-12-21

* **0.12.0** uses standard C `offsetof` for PHP 8.6 and packs signed 16.16 test values directly on 32-bit PHP. Pest v5 checks face release through a weak reference. Version tags trigger [APT and Homebrew builds](runbooks/build.md).

## 2026-12-04

* **`FT_Bitmap::$buffer` is an address.** It was a copy of the bytes; by the struct rule a pointer field is its address, and only an address lets FreeType's own buffer pass through. `FT_GlyphSlot::$bitmap` and `FT_Bitmap_Init` give it so. README's example copies the bytes with ext-posi and prints what it printed before.
* **`FT_Bitmap_Convert` and `FT_Bitmap_Done`**, now that `$buffer` is the address. Each `FT_Bitmap` argument is read into a C struct for the call (`phpft_bitmap_in`); the one FreeType writes is by reference and replaced by a copy. Measured on FreeType 2.15.0: a 1-bit 8 by 8 strike converts to a byte a pixel, pitch 8, each pixel 1 and `num_grays` 2; `FT_Bitmap_Done` leaves every field 0. 21 functions.
* **`FT_Outline`'s fields**: `n_contours`, `n_points`, `points`, `tags`, `contours` and `flags`, read from the record as the slot's are, the arrays as addresses. A read through a handle holding NULL is the existing `freetype-null-record` refusal; its probe gains the `FT_Outline` case.
* **`FT_Face::$num_fixed_sizes` and `$available_sizes`**, the latter a list of `FT_Bitmap_Size` copies, as `FT_MM_Var::$axis` is.
* **`FT_OUTLINE_*` and `FT_CURVE_TAG_*`**: an outline's flags and its tags, read through `FT_CURVE_TAG()`'s two bits.
* **Tests**: `strikeFont()` in `tests/Pest.php` writes a font of bitmaps only, one 8-pixel strike of one glyph in `EBLC` and `EBDT`, which both CI machines can open; `bytesAt()` copies the bytes at an address with ext-posi, a test-only `require-dev` as in ext-letters; the cases that read memory skip without it.

* **`FT_Select_Size`**: the strike of a bitmap face, by index. FreeType 2.13.2 answers `0x23` for a face with no strikes and `0x06` for an index outside them. 19 functions.
* **`FT_Bitmap_Init`**: FreeType's empty `FT_Bitmap`, copied out by reference. The copy of an `FT_Bitmap` is one glue function, `phpft_bitmap_out`, which the glyph slot's `bitmap` reads too.
* **`FT_Bitmap_Convert` and `FT_Bitmap_Done` are not bound**: both free the target's `buffer` with the library's memory and `FT_Bitmap_Convert` allocates a new one (`src/base/ftbitmap.c` at `VER-2-13-2`, lines 526, 542, 1137). While `FT_Bitmap::$buffer` is a copy of the bytes, FreeType would free PHP's memory and the buffer it allocates would be lost. They wait on `$buffer` as the address.
* **Tests**: `SizeTest` writes its own one-strike BDF face (12 pixels) and opens it with `FT_New_Memory_Face`; the face with no strikes is `variableFont()`.

## 2026-11-16

* **Variable fonts**: `FT_Get_MM_Var`, `FT_Done_MM_Var` and `FT_Set_Var_Design_Coordinates`, in their own stub (`FT_MM`). `FT_MM_Var` is a handle read field by field; its `axis` and `namedstyle` arrays are lists of struct copies, as long as the record says. One refusal, probed: a coordinate count past the list or below 0 (`freetype-var-coords-length`), since FreeType reads that many values. `phpft_fixed_list` is marshal. Coverage 17 / 224. [bindings](api/bindings.md), [structs](architecture/structs.md).
* **Measured with FreeType 2.15.0**: unscaled outlines (`FT_LOAD_NO_SCALE`) and `advance` follow the coordinates through `gvar` and `HVAR`. A font that names no default instance gets one more `namedstyle` from FreeType, whose `coords` read 0 and `strid` 0. `FT_Get_MM_Var` on a font that does not vary answers `0x06` and leaves the out-parameter NULL.
* **Tests**: `tests/VariationTest.php` writes its own variable font (`variableFont()` in `tests/Pest.php`: four axes, two named instances, `gvar` and `HVAR` on one glyph). Each part of `src/FT_MM.c` was broken once and the test named for it failed; the one change no test sees is boxing the out-parameter without checking the error, because FreeType leaves it NULL on an error.
* README's function count was 13 before this change while 14 were bound: `FT_Outline_Decompose` was missing from it.

## 2026-11-08

* **Version**: 0.11.1 in `PHP_FREETYPE_VERSION` (`php_freetype.h`) and the README's phpinfo block; nothing else changed.

## 2026-11-05

* Bundle created with ext-freetype 0.11.0: `FT_Init_FreeType`, `FT_Done_FreeType`, `FT_New_Face`, `FT_New_Memory_Face`, `FT_Done_Face`, `FT_Set_Char_Size`, `FT_Set_Pixel_Sizes`, `FT_Get_Sfnt_Table`, `FT_Get_Char_Index`, `FT_Load_Glyph`, `FT_Render_Glyph`, `FT_Set_Transform`, `FT_Outline_Embolden` at the FreeType 2.13.2 API, the floor (Ubuntu 24.04's FreeType). Built on Homebrew PHP 8.4 NTS and ZTS against FreeType 2.15.0, and on Ubuntu against 2.13.2. [bindings](api/bindings.md), [handles](architecture/handles.md), [structs](architecture/structs.md), [build](runbooks/build.md).
* **Released handles pass through**: FreeType checks NULL itself (`0x23` invalid face, `0x06` invalid argument, `0x14` invalid outline, `0x21` invalid library), so only a read of a NULL handle's record crashes. That read is refused (site `freetype-null-record`), as is an `FT_New_Memory_Face` size past the string or below 0 (`freetype-memory-face-size`): FreeType reads a negative size as unsigned. Each has a probe in `tests/Probes`.
* **Memory face bytes**: the native face owns a persistent copy of the PHP string (`generic.data`, freed by `generic.finalizer`). The face can outlive `FT_Done_Face` (hb-ft takes its own reference) and the PHP objects; when the bytes went with the PHP handle instead, shaping read freed memory (SIGSEGV under libgmalloc).
* **Handle runtime**: identity is keyed by address and class, so a `fromPointer()` of another class does not clear a live handle. A parent drops released children when it gains a new one, and `get_gc` reports its children. Record handles answer `isset()`, `empty()` and `var_dump()` from the record. Handler tables are static per class, with no fixed limit. A struct property after `unset()` throws PHP's uninitialized-property `Error` instead of reading as 0.
* **Coverage**: `scripts/support.php` counts every `FT_EXPORT( type ) name(` of `include/freetype/*.h` and `include/freetype/config/*.h` at `VER-2-13-2`; `internal/` is not read.

## 2026-11-06

* **`FT_Outline_Decompose`** and the `FT_Outline_Funcs` struct (`?Closure` members, as PHP cannot type a property `callable`). Each callback gets fresh `FT_Vector` copies and then `$user`; its int return passes through, and a PHP exception stops the walk and is rethrown. Two refusals, each probed: a null member, which FreeType calls through NULL (`freetype-outline-funcs`), and a callback that released the face or moved the outline's points, tags or contours, which FreeType goes on reading (`freetype-outline-walk`). A reload into the same arrays is not refused. `phpft_walk_call` is marshal. Coverage 14 / 224. [bindings](api/bindings.md).
* **Probe runs**: run `tests/Probes` with a parent PHP that loads only freetype (`zhp -n -d extension=…/freetype.so`). With every Homebrew extension loaded in the parent, a child's SIGSEGV does not end it: it spins on the faulting instruction (seen with `freetype-null-record` as well). [build](runbooks/build.md).

## 2026-12-12

* **FreeType 2.13.3**: `FT_Outline`'s `tags` and `contours` became `unsigned char *` and `unsigned short *` (2.13.2 has `char *` and `short *`). The outline walk keeps its copies of the two addresses with the field's own type, so the module builds without a warning on both; it built and its suite passed on FreeType 2.13.2 (Ubuntu 24.04, NTS and ZTS), 2.13.3 (Debian trixie on the Pi 5) and 2.15.0 (Homebrew).
