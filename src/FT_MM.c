#include "runtime.h"
#include FT_MULTIPLE_MASTERS_H
#include "../stubs/FT_MM_arginfo.h"

static zend_class_entry *phpft_ce_FT_MM_Var;
static zend_class_entry *phpft_ce_FT_Var_Axis;
static zend_class_entry *phpft_ce_FT_Var_Named_Style;

PHPFT_HANDLE_METHODS(FT_MM_Var)

/* FT_MM_Var fields, read from the native record each time PHP reads them. axis and namedstyle point at
 * num_axis and num_namedstyles structs: each comes back as a list of fresh struct copies. */
static zval *phpft_mm_var_read(zend_object *obj, zend_string *name, int type, void **cache_slot, zval *rv)
{
	const FT_MM_Var *mm = phpft_handle_from(obj)->ptr;
	const char *n = ZSTR_VAL(name);

	if (strcmp(n, "num_axis") == 0) { ZVAL_LONG(rv, (zend_long) mm->num_axis); return rv; }
	if (strcmp(n, "num_designs") == 0) { ZVAL_LONG(rv, (zend_long) mm->num_designs); return rv; }
	if (strcmp(n, "num_namedstyles") == 0) { ZVAL_LONG(rv, (zend_long) mm->num_namedstyles); return rv; }
	if (strcmp(n, "axis") == 0) {
		array_init_size(rv, mm->num_axis);
		for (FT_UInt i = 0; i < mm->num_axis; i++) {
			const FT_Var_Axis *a = &mm->axis[i];
			zval axis;

			object_init_ex(&axis, phpft_ce_FT_Var_Axis);
			if (a->name != NULL) {
				zend_update_property_string(phpft_ce_FT_Var_Axis, Z_OBJ(axis), ZEND_STRL("name"), a->name);
			}
			PHPFT_SET_LONG(&axis, "minimum", a->minimum);
			PHPFT_SET_LONG(&axis, "def", a->def);
			PHPFT_SET_LONG(&axis, "maximum", a->maximum);
			PHPFT_SET_LONG(&axis, "tag", a->tag);
			PHPFT_SET_LONG(&axis, "strid", a->strid);
			add_next_index_zval(rv, &axis);
		}
		return rv;
	}
	if (strcmp(n, "namedstyle") == 0) {
		array_init_size(rv, mm->num_namedstyles);
		for (FT_UInt i = 0; i < mm->num_namedstyles; i++) {
			const FT_Var_Named_Style *s = &mm->namedstyle[i];
			zval style, coords;

			object_init_ex(&style, phpft_ce_FT_Var_Named_Style);
			array_init_size(&coords, mm->num_axis);
			for (FT_UInt j = 0; j < mm->num_axis; j++) {
				add_next_index_long(&coords, (zend_long) s->coords[j]);
			}
			zend_update_property(phpft_ce_FT_Var_Named_Style, Z_OBJ(style), ZEND_STRL("coords"), &coords);
			zval_ptr_dtor(&coords);
			PHPFT_SET_LONG(&style, "strid", s->strid);
			PHPFT_SET_LONG(&style, "psid", s->psid);
			add_next_index_zval(rv, &style);
		}
		return rv;
	}

	return zend_std_read_property(obj, name, type, cache_slot, rv);
}

/* A list of ints copied into FT_Fixed values. A non-int element is a TypeError at its position. */
static FT_Fixed *phpft_fixed_list(HashTable *list, uint32_t arg_num)
{
	FT_Fixed *values = safe_emalloc(MAX(zend_hash_num_elements(list), 1), sizeof(FT_Fixed), 0);
	uint32_t i = 0;
	zval *element;

	ZEND_HASH_FOREACH_VAL(list, element) {
		ZVAL_DEREF(element);
		if (Z_TYPE_P(element) != IS_LONG) {
			efree(values);
			zend_argument_type_error(arg_num, "must be a list of int, %s given at position %u", zend_zval_value_name(element), i);
			return NULL;
		}
		values[i++] = (FT_Fixed) Z_LVAL_P(element);
	} ZEND_HASH_FOREACH_END();

	return values;
}

ZEND_FUNCTION(FT_Get_MM_Var)
{
	zval *face, *amaster;
	FT_MM_Var *master = NULL;
	FT_Error error;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(face, phpft_ce_FT_Face)
		Z_PARAM_ZVAL(amaster)
	ZEND_PARSE_PARAMETERS_END();

	error = FT_Get_MM_Var(phpft_handle_ptr(face), &master);

	zval boxed;
	phpft_box(&boxed, error == 0 ? master : NULL, phpft_ce_FT_MM_Var, NULL);
	ZEND_TRY_ASSIGN_REF_TMP(amaster, &boxed);
	RETURN_LONG(error);
}

ZEND_FUNCTION(FT_Done_MM_Var)
{
	zval *library, *amaster;
	FT_Error error;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(library, phpft_ce_FT_Library)
		Z_PARAM_OBJECT_OF_CLASS(amaster, phpft_ce_FT_MM_Var)
	ZEND_PARSE_PARAMETERS_END();

	error = FT_Done_MM_Var(phpft_handle_ptr(library), phpft_handle_ptr(amaster));
	if (error == 0) {
		phpft_release(Z_OBJ_P(amaster));
	}
	RETURN_LONG(error);
}

ZEND_FUNCTION(FT_Set_Var_Design_Coordinates)
{
	zval *face;
	zend_long num_coords;
	HashTable *list = NULL;
	FT_Fixed *coords = NULL;
	FT_Error error;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(face, phpft_ce_FT_Face)
		Z_PARAM_LONG(num_coords)
		Z_PARAM_ARRAY_HT_OR_NULL(list)
	ZEND_PARSE_PARAMETERS_END();

	/* FreeType reads num_coords values from coords, up to the font's axis count. A negative count is
	 * past every list: it reaches FreeType as a FT_UInt near 2^32. */
	if (!PHPFT_PROBE_OFF("freetype-var-coords-length") && list != NULL
		&& (zend_ulong) num_coords > zend_hash_num_elements(list)) {
		zend_argument_value_error(2, "must be between 0 and the number of elements in argument #3 ($coords)"); /* binding:freetype-var-coords-length */
		RETURN_THROWS();
	}
	if (list != NULL && (coords = phpft_fixed_list(list, 3)) == NULL) {
		RETURN_THROWS();
	}
	error = FT_Set_Var_Design_Coordinates(phpft_handle_ptr(face), (FT_UInt) num_coords, coords);
	if (coords != NULL) {
		efree(coords);
	}
	RETURN_LONG(error);
}

void phpft_register_FT_MM(int module_number)
{
	(void) module_number;
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	phpft_ce_FT_MM_Var = register_class_FT_MM_Var();
	phpft_handle_setup(phpft_ce_FT_MM_Var, phpft_mm_var_read);
	phpft_ce_FT_Var_Axis = register_class_FT_Var_Axis();
	phpft_struct_setup(phpft_ce_FT_Var_Axis);
	phpft_ce_FT_Var_Named_Style = register_class_FT_Var_Named_Style();
	phpft_struct_setup(phpft_ce_FT_Var_Named_Style);
}
