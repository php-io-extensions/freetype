/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 4e9dd60138af1c4731a7633662afb0e4984c0e33 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FT_Get_MM_Var, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, face, FT_Face, 0)
	ZEND_ARG_OBJ_INFO(1, amaster, FT_MM_Var, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FT_Done_MM_Var, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, library, FT_Library, 0)
	ZEND_ARG_OBJ_INFO(0, amaster, FT_MM_Var, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_FT_Set_Var_Design_Coordinates, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, face, FT_Face, 0)
	ZEND_ARG_TYPE_INFO(0, num_coords, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, coords, IS_ARRAY, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_FT_MM_Var___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FT_MM_Var_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_FT_MM_Var_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(FT_Get_MM_Var);
ZEND_FUNCTION(FT_Done_MM_Var);
ZEND_FUNCTION(FT_Set_Var_Design_Coordinates);
ZEND_METHOD(FT_MM_Var, __construct);
ZEND_METHOD(FT_MM_Var, pointer);
ZEND_METHOD(FT_MM_Var, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(FT_Get_MM_Var, arginfo_FT_Get_MM_Var)
	ZEND_FE(FT_Done_MM_Var, arginfo_FT_Done_MM_Var)
	ZEND_FE(FT_Set_Var_Design_Coordinates, arginfo_FT_Set_Var_Design_Coordinates)
	ZEND_FE_END
};

static const zend_function_entry class_FT_MM_Var_methods[] = {
	ZEND_ME(FT_MM_Var, __construct, arginfo_class_FT_MM_Var___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(FT_MM_Var, pointer, arginfo_class_FT_MM_Var_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(FT_MM_Var, fromPointer, arginfo_class_FT_MM_Var_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_FT_MM_Var(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FT_MM_Var", class_FT_MM_Var_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_num_axis_default_value;
	ZVAL_UNDEF(&property_num_axis_default_value);
	zend_string *property_num_axis_name = zend_string_init("num_axis", sizeof("num_axis") - 1, 1);
	zend_declare_typed_property(class_entry, property_num_axis_name, &property_num_axis_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_num_axis_name);

	zval property_num_designs_default_value;
	ZVAL_UNDEF(&property_num_designs_default_value);
	zend_string *property_num_designs_name = zend_string_init("num_designs", sizeof("num_designs") - 1, 1);
	zend_declare_typed_property(class_entry, property_num_designs_name, &property_num_designs_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_num_designs_name);

	zval property_num_namedstyles_default_value;
	ZVAL_UNDEF(&property_num_namedstyles_default_value);
	zend_string *property_num_namedstyles_name = zend_string_init("num_namedstyles", sizeof("num_namedstyles") - 1, 1);
	zend_declare_typed_property(class_entry, property_num_namedstyles_name, &property_num_namedstyles_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_num_namedstyles_name);

	zval property_axis_default_value;
	ZVAL_UNDEF(&property_axis_default_value);
	zend_string *property_axis_name = zend_string_init("axis", sizeof("axis") - 1, 1);
	zend_declare_typed_property(class_entry, property_axis_name, &property_axis_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release(property_axis_name);

	zval property_namedstyle_default_value;
	ZVAL_UNDEF(&property_namedstyle_default_value);
	zend_string *property_namedstyle_name = zend_string_init("namedstyle", sizeof("namedstyle") - 1, 1);
	zend_declare_typed_property(class_entry, property_namedstyle_name, &property_namedstyle_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release(property_namedstyle_name);

	return class_entry;
}

static zend_class_entry *register_class_FT_Var_Axis(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FT_Var_Axis", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_name_default_value;
	ZVAL_NULL(&property_name_default_value);
	zend_string *property_name_name = zend_string_init("name", sizeof("name") - 1, 1);
	zend_declare_typed_property(class_entry, property_name_name, &property_name_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release(property_name_name);

	zval property_minimum_default_value;
	ZVAL_LONG(&property_minimum_default_value, 0);
	zend_string *property_minimum_name = zend_string_init("minimum", sizeof("minimum") - 1, 1);
	zend_declare_typed_property(class_entry, property_minimum_name, &property_minimum_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_minimum_name);

	zval property_def_default_value;
	ZVAL_LONG(&property_def_default_value, 0);
	zend_string *property_def_name = zend_string_init("def", sizeof("def") - 1, 1);
	zend_declare_typed_property(class_entry, property_def_name, &property_def_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_def_name);

	zval property_maximum_default_value;
	ZVAL_LONG(&property_maximum_default_value, 0);
	zend_string *property_maximum_name = zend_string_init("maximum", sizeof("maximum") - 1, 1);
	zend_declare_typed_property(class_entry, property_maximum_name, &property_maximum_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_maximum_name);

	zval property_tag_default_value;
	ZVAL_LONG(&property_tag_default_value, 0);
	zend_string *property_tag_name = zend_string_init("tag", sizeof("tag") - 1, 1);
	zend_declare_typed_property(class_entry, property_tag_name, &property_tag_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_tag_name);

	zval property_strid_default_value;
	ZVAL_LONG(&property_strid_default_value, 0);
	zend_string *property_strid_name = zend_string_init("strid", sizeof("strid") - 1, 1);
	zend_declare_typed_property(class_entry, property_strid_name, &property_strid_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_strid_name);

	return class_entry;
}

static zend_class_entry *register_class_FT_Var_Named_Style(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "FT_Var_Named_Style", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_coords_default_value;
	ZVAL_EMPTY_ARRAY(&property_coords_default_value);
	zend_string *property_coords_name = zend_string_init("coords", sizeof("coords") - 1, 1);
	zend_declare_typed_property(class_entry, property_coords_name, &property_coords_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release(property_coords_name);

	zval property_strid_default_value;
	ZVAL_LONG(&property_strid_default_value, 0);
	zend_string *property_strid_name = zend_string_init("strid", sizeof("strid") - 1, 1);
	zend_declare_typed_property(class_entry, property_strid_name, &property_strid_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_strid_name);

	zval property_psid_default_value;
	ZVAL_LONG(&property_psid_default_value, 0);
	zend_string *property_psid_name = zend_string_init("psid", sizeof("psid") - 1, 1);
	zend_declare_typed_property(class_entry, property_psid_name, &property_psid_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_psid_name);

	return class_entry;
}
