#pragma once
#include <stdlib.h>
#include <string.h>


/// FIELDS LIST
typedef enum {
	FIELD_TEMPERATURE,
	FIELD_PRESSURE,
	FIELD_VELOCITY_X,
	FIELD_VELOCITY_Y,
	FIELD_VELOCITY_Z,
	FIELD_DENSITY,
	N_FIELDS
}Physical_Fields_Types;


typedef struct {
	Physical_Fields_Types type;
	double value;
}Physical_Field;

/// <summary>
/// Creates a new physical field
/// </summary>
/// <param name="p_physical_field">Pointer where the physical field will be stored</param>
/// <param name="type">Type of physical field</param>
/// <param name="value">Initial value of the physical field</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int physical_field_create(Physical_Field* p_physical_field, Physical_Fields_Types type, double value);


/// <summary>
/// Update the value of the physical field
/// </summary>
/// <param name="p_physical_field">Pointer of the physical field to change</param>
/// <param name="value">New value</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int physical_field_update_value(Physical_Field* p_physical_field, double value);


/// <summary>
/// Save in the pointer the type of physical field indicated by the string
/// </summary>
/// <param name="type">Pointer to the variable where the type will be saved</param>
/// <param name="string">String that indicates a type of Field</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int physical_field_type_from_string(Physical_Fields_Types* type, char string[]);



typedef struct {
	int n_fields;
	Physical_Field physical_fields_array[];
}Physical_Fields;

/// <summary>
/// Given a direction it creates a "Physical_Fields" stuct, by default the value is 0.0
/// </summary>
/// <param name="p_p_physical_fields">Direction where it will be created</param>
/// <param name="n_types">Number of field types</param>
/// <param name="field_types">Array of fiel_types</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int physical_fields_create(Physical_Fields** p_p_physical_fields, int n_types, Physical_Fields_Types field_types[]);

/// <summary>
/// Find in the "Physical_Fields" struct the "Physical_Field" of the correspoinding type
/// </summary>
/// <param name="p_physical_fields">Pointer of the physical fields</param>
/// <param name="type">Type to search for</param>
/// <returns>Pointer to the physical field || NULL if error</returns>
Physical_Field* physical_fields_get_field(Physical_Fields* p_physical_fields, Physical_Fields_Types type);

/// <summary>
/// The "physical field" with the correspoinding type is updated
/// </summary>
/// <param name="p_physical_fields">Pointer of the physical fields</param>
/// <param name="type">Type of filed to update</param>
/// <param name="new_value">New value of the field</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int physical_fields_update_field(Physical_Fields* p_physical_fields, Physical_Fields_Types type, double new_value);

/// <summary>
/// Updates the "physical fields" with the corresponding values
/// </summary>
/// <param name="p_physical_fields">Pointer to the physical fields struct</param>
/// <param name="type">Array of physical fiels to be updated</param>
/// <param name="new_values">Array of values for each of the physical fields</param>
/// <returns></returns>
int physical_fields_update_fields(Physical_Fields* p_physical_fields, Physical_Fields_Types types[], double new_values[]);


/// <summary>
/// Frees the memory assigned to the "physical fields" struct
/// </summary>
/// <param name="p_p_physical_fields">Struct to be freed</param>
void physical_fields_destroy(Physical_Fields** p_p_physical_fields);
