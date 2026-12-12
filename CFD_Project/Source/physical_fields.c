#include <physical_fields.h>



int physical_field_create(Physical_Field* p_physical_field, Physical_Fields_Types type, double value) {
	/// ------------
	/// CHECK INPUTS 
	/// ------------
	if (p_physical_field == NULL || type >= N_FIELDS || type < 0) return 1;


	// ---------------
	// ASIGN VALUES
	// ---------------
	p_physical_field->type = type;
	p_physical_field->value = value;

	return 0;

}



int physical_field_update_value(Physical_Field* p_physical_field, double value) {
	/// ------------
	/// CHECK INPUTS 
	/// ------------
	if (p_physical_field == NULL) return 1;

	/// ------------
	/// CHANGE VALUES
	/// ------------
	p_physical_field->value = value;

	return 0;


}



int physical_field_type_from_string(Physical_Fields_Types* type, char string[]) {
	/// ------------
	/// CHECK INPUTS
	/// ------------
	if (type == NULL || string == NULL) return 1;

	if (strcmp(string, "TEMP") == 0) {
		*type = FIELD_TEMPERATURE;
	}
	else if (strcmp(string, "VEL_X") == 0) {
		*type = FIELD_VELOCITY_X;
	}
	else if (strcmp(string, "VEL_Y") == 0) {
		*type = FIELD_VELOCITY_Y;
	}
	else if (strcmp(string, "VEL_Z") == 0) {
		*type = FIELD_VELOCITY_Z;
	}
	else {
		return 1;
	}

	return 0;
}






int physical_fields_create(Physical_Fields** p_physical_fields, int n_types, Physical_Fields_Types field_types[]) {
	/// ------------
	/// CHECK INPUTS 
	/// ------------
	if (p_physical_fields == NULL || n_types <= 0 || field_types == NULL) return 1;

	/// ---------------
	/// ALLOCATE MEMORY
	/// ---------------
	/// The "Physical_Fields" struct and the "Physical_Field" structs that form the array are stored in
	/// the same memory block
	*p_physical_fields = (Physical_Fields*)malloc(sizeof(Physical_Fields) + n_types * sizeof(Physical_Field));
	if (*p_physical_fields == NULL) return 1;

	/// ---------------------------
	/// INITIALIZE "Physical_Fields"
	/// ---------------------------
	(*p_physical_fields)->n_fields = n_types;


	/// ---------------------------
	/// CREATE EACH OF THE "Physical_Field" STRUCTS
	/// ---------------------------
	for (int i = 0; i < n_types; i++) {
		Physical_Field* new_struct_direction = &(*p_physical_fields)->physical_fields_array[i];
		Physical_Fields_Types new_field_type = field_types[i];
		double new_field_value = 0.0; // Default
		int create_response = physical_field_create(new_struct_direction, new_field_type, new_field_value);
		if (create_response == 1) {
			free(*p_physical_fields);
			*p_physical_fields = NULL;
			return 1;
		}

	}

	return 0;


}




Physical_Field* physical_fields_get_field(Physical_Fields* p_physical_fields, Physical_Fields_Types type) {
	/// -------------
	/// CHECK INPUTS
	/// -------------
	if (p_physical_fields == NULL ||
		type >= N_FIELDS || type < 0) return NULL;



	// ----------
	// FIND FIELD
	// ----------
	for (int i = 0; i < p_physical_fields->n_fields; i++) {
		Physical_Field* field = &p_physical_fields->physical_fields_array[i];
		if (field->type == type) return field;
	}
	
	return NULL;
}






int physical_fields_update_field(Physical_Fields* p_physical_fields, Physical_Fields_Types type, double new_value) {
	// ------------
	// CHECK INPUTS 
	// ------------
	if (p_physical_fields == NULL || type >= N_FIELDS) return 1;

	// ----------------------
	// GET THE PHYSICAL FIELD
	// ----------------------
	Physical_Field* field = physical_fields_get_field(p_physical_fields, type);
	if (field == NULL) return 1;

	// ----------------------
	// UPDATE VALUE 
	// ----------------------
	int uptade_response = physical_field_update_value(field, new_value);
	if (uptade_response == 1) return 1;

	return 0;
}


int physical_fields_update_fields(Physical_Fields* p_physical_fields, Physical_Fields_Types types[], double new_values[]) {
	// ------------
	// CHECK INPUTS 
	// ------------
	if (p_physical_fields == NULL || types == NULL || new_values == NULL) return 1;
	

	// --------------------------------
	// FOR EACH OF THE PHYSICAL FIELDS UPTATE ITS VALUE
	// --------------------------------
	int n_fields = p_physical_fields->n_fields;
	int response = 0;
	for (int i = 0; i < n_fields; i++) {
		// Find the corresponding field
		response = physical_fields_update_field(p_physical_fields, types[i], new_values[i]);
		if (response == 1) return 1;
	}

	return 0;

}




void physical_fields_destroy(Physical_Fields** p_p_physical_fields) {
	if (p_p_physical_fields == NULL || *p_p_physical_fields == NULL) return;
	free(*p_p_physical_fields);
	*p_p_physical_fields = NULL;
	return;
}