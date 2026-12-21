#include "runtime.h"
#include FT_OUTLINE_H
#include FT_BITMAP_H
#include "../stubs/FT_Glyph_arginfo.h"

zend_class_entry *phpft_ce_FT_GlyphSlot;
static zend_class_entry *phpft_ce_FT_Outline;
static zend_class_entry *phpft_ce_FT_Glyph_Metrics;
static zend_class_entry *phpft_ce_FT_Vector;
static zend_class_entry *phpft_ce_FT_Matrix;
static zend_class_entry *phpft_ce_FT_Bitmap;
static zend_class_entry *phpft_ce_FT_Outline_Funcs;

PHPFT_HANDLE_METHODS(FT_GlyphSlot)
PHPFT_HANDLE_METHODS(FT_Outline)

/* A typed int property of a struct object: the type is enforced on write, so it is an int or, after
 * unset(), uninitialized; then PHP's own Error is thrown and the caller checks EG(exception). */
static FT_Long phpft_long_prop(zend_object *obj, const char *name, size_t len)
{
	zval rv, *value = zend_read_property(obj->ce, obj, name, len, false, &rv);

	return Z_TYPE_P(value) == IS_LONG ? (FT_Long) Z_LVAL_P(value) : 0;
}

/* A new FT_Bitmap struct object in rv, a copy of b. */
static void phpft_bitmap_out(zval *rv, const FT_Bitmap *b)
{
	object_init_ex(rv, phpft_ce_FT_Bitmap);
	PHPFT_SET_LONG(rv, "rows", b->rows);
	PHPFT_SET_LONG(rv, "width", b->width);
	PHPFT_SET_LONG(rv, "pitch", b->pitch);
	PHPFT_SET_LONG(rv, "buffer", (uintptr_t) b->buffer);
	PHPFT_SET_LONG(rv, "num_grays", b->num_grays);
	PHPFT_SET_LONG(rv, "pixel_mode", b->pixel_mode);
	PHPFT_SET_LONG(rv, "palette_mode", b->palette_mode);
	PHPFT_SET_LONG(rv, "palette", (uintptr_t) b->palette);
}

/* An FT_Bitmap struct object's fields copied into b. A field that was unset() throws PHP's own Error, which
 * the caller checks with EG(exception). */
static void phpft_bitmap_in(FT_Bitmap *b, zend_object *obj)
{
	b->rows = (unsigned int) phpft_long_prop(obj, ZEND_STRL("rows"));
	b->width = (unsigned int) phpft_long_prop(obj, ZEND_STRL("width"));
	b->pitch = (int) phpft_long_prop(obj, ZEND_STRL("pitch"));
	b->buffer = (unsigned char *) (uintptr_t) phpft_long_prop(obj, ZEND_STRL("buffer"));
	b->num_grays = (unsigned short) phpft_long_prop(obj, ZEND_STRL("num_grays"));
	b->pixel_mode = (unsigned char) phpft_long_prop(obj, ZEND_STRL("pixel_mode"));
	b->palette_mode = (unsigned char) phpft_long_prop(obj, ZEND_STRL("palette_mode"));
	b->palette = (void *) (uintptr_t) phpft_long_prop(obj, ZEND_STRL("palette"));
}

/* FT_Outline fields, read from the native record each time PHP reads them; the three arrays as addresses. */
static zval *phpft_outline_read(zend_object *obj, zend_string *name, int type, void **cache_slot, zval *rv)
{
	FT_Outline *outline = phpft_handle_from(obj)->ptr;
	const char *n = ZSTR_VAL(name);

	if (strcmp(n, "n_contours") == 0) { ZVAL_LONG(rv, (zend_long) outline->n_contours); return rv; }
	if (strcmp(n, "n_points") == 0) { ZVAL_LONG(rv, (zend_long) outline->n_points); return rv; }
	if (strcmp(n, "points") == 0) { ZVAL_LONG(rv, (zend_long) (uintptr_t) outline->points); return rv; }
	if (strcmp(n, "tags") == 0) { ZVAL_LONG(rv, (zend_long) (uintptr_t) outline->tags); return rv; }
	if (strcmp(n, "contours") == 0) { ZVAL_LONG(rv, (zend_long) (uintptr_t) outline->contours); return rv; }
	if (strcmp(n, "flags") == 0) { ZVAL_LONG(rv, (zend_long) outline->flags); return rv; }

	return zend_std_read_property(obj, name, type, cache_slot, rv);
}

static zval *phpft_slot_read(zend_object *obj, zend_string *name, int type, void **cache_slot, zval *rv)
{
	FT_GlyphSlot slot = phpft_handle_from(obj)->ptr;
	const char *n = ZSTR_VAL(name);

	if (strcmp(n, "glyph_index") == 0) { ZVAL_LONG(rv, slot->glyph_index); return rv; }
	if (strcmp(n, "linearHoriAdvance") == 0) { ZVAL_LONG(rv, slot->linearHoriAdvance); return rv; }
	if (strcmp(n, "linearVertAdvance") == 0) { ZVAL_LONG(rv, slot->linearVertAdvance); return rv; }
	if (strcmp(n, "format") == 0) { ZVAL_LONG(rv, slot->format); return rv; }
	if (strcmp(n, "bitmap_left") == 0) { ZVAL_LONG(rv, slot->bitmap_left); return rv; }
	if (strcmp(n, "bitmap_top") == 0) { ZVAL_LONG(rv, slot->bitmap_top); return rv; }
	if (strcmp(n, "metrics") == 0) {
		object_init_ex(rv, phpft_ce_FT_Glyph_Metrics);
		PHPFT_SET_LONG(rv, "width", slot->metrics.width);
		PHPFT_SET_LONG(rv, "height", slot->metrics.height);
		PHPFT_SET_LONG(rv, "horiBearingX", slot->metrics.horiBearingX);
		PHPFT_SET_LONG(rv, "horiBearingY", slot->metrics.horiBearingY);
		PHPFT_SET_LONG(rv, "horiAdvance", slot->metrics.horiAdvance);
		PHPFT_SET_LONG(rv, "vertBearingX", slot->metrics.vertBearingX);
		PHPFT_SET_LONG(rv, "vertBearingY", slot->metrics.vertBearingY);
		PHPFT_SET_LONG(rv, "vertAdvance", slot->metrics.vertAdvance);
		return rv;
	}
	if (strcmp(n, "advance") == 0) {
		object_init_ex(rv, phpft_ce_FT_Vector);
		PHPFT_SET_LONG(rv, "x", slot->advance.x);
		PHPFT_SET_LONG(rv, "y", slot->advance.y);
		return rv;
	}
	if (strcmp(n, "bitmap") == 0) {
		phpft_bitmap_out(rv, &slot->bitmap);
		return rv;
	}
	if (strcmp(n, "outline") == 0) {
		phpft_box(rv, &slot->outline, phpft_ce_FT_Outline, obj);
		return rv;
	}
	return zend_std_read_property(obj, name, type, cache_slot, rv);
}

ZEND_FUNCTION(FT_Load_Glyph)
{
	zval *face;
	zend_long glyph_index, load_flags;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(face, phpft_ce_FT_Face)
		Z_PARAM_LONG(glyph_index)
		Z_PARAM_LONG(load_flags)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(FT_Load_Glyph(phpft_handle_ptr(face), (FT_UInt) glyph_index, (FT_Int32) load_flags));
}

ZEND_FUNCTION(FT_Render_Glyph)
{
	zval *slot;
	zend_long render_mode;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(slot, phpft_ce_FT_GlyphSlot)
		Z_PARAM_LONG(render_mode)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(FT_Render_Glyph(phpft_handle_ptr(slot), (FT_Render_Mode) render_mode));
}

ZEND_FUNCTION(FT_Bitmap_Init)
{
	zval *abitmap, out;
	FT_Bitmap bitmap;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(abitmap)
	ZEND_PARSE_PARAMETERS_END();

	(void) return_value;
	FT_Bitmap_Init(&bitmap);
	phpft_bitmap_out(&out, &bitmap);
	ZEND_TRY_ASSIGN_REF_TMP(abitmap, &out);
}

ZEND_FUNCTION(FT_Bitmap_Convert)
{
	zval *library, *source, *target, out;
	zend_long alignment;
	FT_Bitmap from, to;
	FT_Error error;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(library, phpft_ce_FT_Library)
		Z_PARAM_OBJECT_OF_CLASS(source, phpft_ce_FT_Bitmap)
		Z_PARAM_OBJECT_OF_CLASS_EX(target, phpft_ce_FT_Bitmap, 0, 1)
		Z_PARAM_LONG(alignment)
	ZEND_PARSE_PARAMETERS_END();

	phpft_bitmap_in(&from, Z_OBJ_P(source));
	phpft_bitmap_in(&to, Z_OBJ_P(target));
	if (EG(exception)) {
		RETURN_THROWS();
	}
	error = FT_Bitmap_Convert(phpft_handle_ptr(library), &from, &to, (FT_Int) alignment);
	phpft_bitmap_out(&out, &to);
	ZEND_TRY_ASSIGN_REF_TMP(ZEND_CALL_ARG(execute_data, 3), &out);
	RETURN_LONG(error);
}

ZEND_FUNCTION(FT_Bitmap_Done)
{
	zval *library, *bitmap, out;
	FT_Bitmap done;
	FT_Error error;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(library, phpft_ce_FT_Library)
		Z_PARAM_OBJECT_OF_CLASS_EX(bitmap, phpft_ce_FT_Bitmap, 0, 1)
	ZEND_PARSE_PARAMETERS_END();

	phpft_bitmap_in(&done, Z_OBJ_P(bitmap));
	if (EG(exception)) {
		RETURN_THROWS();
	}
	error = FT_Bitmap_Done(phpft_handle_ptr(library), &done);
	phpft_bitmap_out(&out, &done);
	ZEND_TRY_ASSIGN_REF_TMP(ZEND_CALL_ARG(execute_data, 2), &out);
	RETURN_LONG(error);
}

ZEND_FUNCTION(FT_Set_Transform)
{
	zval *face, *matrix_obj, *delta_obj;
	FT_Matrix matrix;
	FT_Vector delta;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(face, phpft_ce_FT_Face)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(matrix_obj, phpft_ce_FT_Matrix)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(delta_obj, phpft_ce_FT_Vector)
	ZEND_PARSE_PARAMETERS_END();

	if (matrix_obj != NULL) {
		matrix.xx = (FT_Fixed) phpft_long_prop(Z_OBJ_P(matrix_obj), ZEND_STRL("xx"));
		matrix.xy = (FT_Fixed) phpft_long_prop(Z_OBJ_P(matrix_obj), ZEND_STRL("xy"));
		matrix.yx = (FT_Fixed) phpft_long_prop(Z_OBJ_P(matrix_obj), ZEND_STRL("yx"));
		matrix.yy = (FT_Fixed) phpft_long_prop(Z_OBJ_P(matrix_obj), ZEND_STRL("yy"));
	}
	if (delta_obj != NULL) {
		delta.x = (FT_Pos) phpft_long_prop(Z_OBJ_P(delta_obj), ZEND_STRL("x"));
		delta.y = (FT_Pos) phpft_long_prop(Z_OBJ_P(delta_obj), ZEND_STRL("y"));
	}
	if (EG(exception)) {
		RETURN_THROWS();
	}
	FT_Set_Transform(phpft_handle_ptr(face), matrix_obj != NULL ? &matrix : NULL, delta_obj != NULL ? &delta : NULL);
}

ZEND_FUNCTION(FT_Outline_Embolden)
{
	zval *outline;
	zend_long strength;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(outline, phpft_ce_FT_Outline)
		Z_PARAM_LONG(strength)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(FT_Outline_Embolden(phpft_handle_ptr(outline), (FT_Pos) strength));
}

/* One FT_Outline_Decompose walk: the PHP callbacks, the user value, and the outline's arrays as the walk
 * began, which FreeType keeps reading between callbacks. */
typedef struct {
	zval callbacks[4];             /* move_to, line_to, conic_to, cubic_to */
	zval *user;
	zval *outline;
	FT_Outline *walked;
	FT_Vector *points;
	/* FT_Outline's own field types: char and short up to FreeType 2.13.2, unsigned from 2.13.3. */
	__typeof__(((FT_Outline *) 0)->tags) tags;
	__typeof__(((FT_Outline *) 0)->contours) contours;
} phpft_walk;

static const char *const phpft_walk_names[4] = { "move_to", "line_to", "conic_to", "cubic_to" };

/* Calls one PHP callback with copies of its points, then the user value. A PHP exception stops the walk. */
static int phpft_walk_call(phpft_walk *w, int which, int count, const FT_Vector **points)
{
	zval args[4], rv;
	int result;

	for (int i = 0; i < count; i++) {
		object_init_ex(&args[i], phpft_ce_FT_Vector);
		PHPFT_SET_LONG(&args[i], "x", points[i]->x);
		PHPFT_SET_LONG(&args[i], "y", points[i]->y);
	}
	ZVAL_COPY_VALUE(&args[count], w->user);
	ZVAL_UNDEF(&rv);
	call_user_function(NULL, NULL, &w->callbacks[which], &rv, (uint32_t) count + 1, args);
	for (int i = 0; i < count; i++) {
		zval_ptr_dtor(&args[i]);
	}
	result = EG(exception) ? 1 : (int) zval_get_long(&rv);
	zval_ptr_dtor(&rv);
	if (EG(exception)) {
		return result;
	}
	/* FreeType reads the arrays it began with after this returns: released or moved, they are freed memory. */
	if (!PHPFT_PROBE_OFF("freetype-outline-walk") && (phpft_handle_ptr(w->outline) != w->walked
			|| w->walked->points != w->points || w->walked->tags != w->tags || w->walked->contours != w->contours)) {
		zend_value_error("FT_Outline_Decompose(): a callback released or reloaded the outline being walked"); /* binding:freetype-outline-walk */
		return 1;
	}
	return result;
}

static int phpft_move_to(const FT_Vector *to, void *user)
{
	return phpft_walk_call(user, 0, 1, &to);
}

static int phpft_line_to(const FT_Vector *to, void *user)
{
	return phpft_walk_call(user, 1, 1, &to);
}

static int phpft_conic_to(const FT_Vector *control, const FT_Vector *to, void *user)
{
	const FT_Vector *points[2] = { control, to };

	return phpft_walk_call(user, 2, 2, points);
}

static int phpft_cubic_to(const FT_Vector *control1, const FT_Vector *control2, const FT_Vector *to, void *user)
{
	const FT_Vector *points[3] = { control1, control2, to };

	return phpft_walk_call(user, 3, 3, points);
}

ZEND_FUNCTION(FT_Outline_Decompose)
{
	zval *outline, *funcs_obj, *user, rv;
	phpft_walk walk;
	FT_Outline_Funcs funcs;
	bool missing = false;
	FT_Error error;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(outline, phpft_ce_FT_Outline)
		Z_PARAM_OBJECT_OF_CLASS(funcs_obj, phpft_ce_FT_Outline_Funcs)
		Z_PARAM_ZVAL(user)
	ZEND_PARSE_PARAMETERS_END();

	for (int i = 0; i < 4; i++) {
		zval *callback = zend_read_property(phpft_ce_FT_Outline_Funcs, Z_OBJ_P(funcs_obj), phpft_walk_names[i], strlen(phpft_walk_names[i]), false, &rv);

		ZVAL_COPY(&walk.callbacks[i], callback);
		missing = missing || Z_TYPE(walk.callbacks[i]) != IS_OBJECT;
	}
	funcs.shift = (int) phpft_long_prop(Z_OBJ_P(funcs_obj), ZEND_STRL("shift"));
	funcs.delta = (FT_Pos) phpft_long_prop(Z_OBJ_P(funcs_obj), ZEND_STRL("delta"));
	if (!EG(exception) && !PHPFT_PROBE_OFF("freetype-outline-funcs") && missing) {
		zend_argument_value_error(2, "must have a callable in move_to, line_to, conic_to and cubic_to"); /* binding:freetype-outline-funcs */
	}
	if (EG(exception)) {
		for (int i = 0; i < 4; i++) {
			zval_ptr_dtor(&walk.callbacks[i]);
		}
		RETURN_THROWS();
	}
	/* A null member is passed as NULL, which FreeType calls: probe builds only, with the site off. */
	funcs.move_to = Z_TYPE(walk.callbacks[0]) == IS_OBJECT ? phpft_move_to : NULL;
	funcs.line_to = Z_TYPE(walk.callbacks[1]) == IS_OBJECT ? phpft_line_to : NULL;
	funcs.conic_to = Z_TYPE(walk.callbacks[2]) == IS_OBJECT ? phpft_conic_to : NULL;
	funcs.cubic_to = Z_TYPE(walk.callbacks[3]) == IS_OBJECT ? phpft_cubic_to : NULL;
	walk.user = user;
	walk.outline = outline;
	walk.walked = phpft_handle_ptr(outline);
	walk.points = walk.walked != NULL ? walk.walked->points : NULL;
	walk.tags = walk.walked != NULL ? walk.walked->tags : NULL;
	walk.contours = walk.walked != NULL ? walk.walked->contours : NULL;

	error = FT_Outline_Decompose(walk.walked, &funcs, &walk);
	for (int i = 0; i < 4; i++) {
		zval_ptr_dtor(&walk.callbacks[i]);
	}
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(error);
}

void phpft_register_FT_Glyph(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	register_FT_Glyph_symbols(module_number);
	phpft_ce_FT_GlyphSlot = register_class_FT_GlyphSlot();
	phpft_handle_setup(phpft_ce_FT_GlyphSlot, phpft_slot_read);
	phpft_ce_FT_Outline = register_class_FT_Outline();
	phpft_handle_setup(phpft_ce_FT_Outline, phpft_outline_read);
	phpft_ce_FT_Glyph_Metrics = register_class_FT_Glyph_Metrics();
	phpft_struct_setup(phpft_ce_FT_Glyph_Metrics);
	phpft_ce_FT_Vector = register_class_FT_Vector();
	phpft_struct_setup(phpft_ce_FT_Vector);
	phpft_ce_FT_Matrix = register_class_FT_Matrix();
	phpft_struct_setup(phpft_ce_FT_Matrix);
	phpft_ce_FT_Bitmap = register_class_FT_Bitmap();
	phpft_struct_setup(phpft_ce_FT_Bitmap);
	phpft_ce_FT_Outline_Funcs = register_class_FT_Outline_Funcs();
	phpft_struct_setup(phpft_ce_FT_Outline_Funcs);
}
