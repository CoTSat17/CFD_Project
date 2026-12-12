#include "interface.h"



int interface_create(Element* element_1, Element* element_2, Face* face, Interface* memory_position, Physical_Fields_Types physical_fields_types[], int n_fields) {
	// -----------
	// CHECK INPUTS
	// -----------
	if (element_1 == NULL || element_2 == NULL || face == NULL || memory_position == NULL) return 1;

	// -----------
	// CREATE INTERFACE
	// -----------
	Interface* interface = memory_position;
	if (interface == NULL) return 1;

	interface->element_1 = element_1;
	interface->element_2 = element_2;
	interface->face = face;

	int response = physical_fields_create(&interface->flux, n_fields, physical_fields_types);
	if (response == 1) {
		free(interface->flux);
		interface->flux = NULL;
		return 1;
	}

	return 0;
}




int interface_calculate_fluxes(Interface* interface_struct, Materials* materials_struct) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (interface_struct == NULL ||
		materials_struct == NULL ||
		interface_struct->element_1 == NULL ||
		interface_struct->element_2 == NULL 
		) return 1;


	// -----------------------
	// GET THE PHYSICAL FIELDS
	// -----------------------
	// Only to see the number and type of fields
	const Physical_Fields* physical_fields = interface_struct->element_1->physical_fields;


	// -----------------------
	// CALCULATE FLUXES
	// -----------------------
	for (int i = 0; i < physical_fields->n_fields; i++) {
		Physical_Fields_Types physical_field_type = physical_fields->physical_fields_array[i].type;
		if (
			interface_calculate_flux(interface_struct, physical_field_type, materials_struct)
			== 1)
			return 1;
	}

	return 0;
}



int interface_calculate_flux(Interface* interface, Physical_Fields_Types physical_field_type, Materials* materials_struct) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (interface == NULL ||
		interface->element_1 == NULL ||
		interface->element_2 == NULL ||
		physical_field_type >= N_FIELDS ||
		physical_field_type < 0 ||
		materials_struct == NULL
		) return 1;

	// --------------------
	// PREPARE VALUES
	// --------------------


	// Get the position where the flux is
	Physical_Field* physical_field_flux = physical_fields_get_field(interface->flux, physical_field_type);
	if (physical_field_flux == NULL) return 1;


	// Get the values of the elements
	Physical_Field* element_1_field = physical_fields_get_field(interface->element_1->physical_fields, physical_field_type);
	if (element_1_field == NULL) return 1;
	Physical_Field* element_2_field = physical_fields_get_field(interface->element_2->physical_fields, physical_field_type);
	if (element_2_field == NULL) return 1;

	float element_1_value = element_1_field->value;
	float element_2_value = element_2_field->value;

	// Get distance
	double distance = element_dist(interface->element_1, interface->element_2);

	// Get Area
	double area = interface->face->area;

	// Get the material 
	Material* material = materials_find_by_id(materials_struct, interface->element_1->material_id);
	if (material == NULL) return 1;


	// --------------------
	// CALCULATE VALUE
	// --------------------

	if (
		flux_calculate(physical_field_flux, element_1_value, element_2_value, distance, area, material)
		== 1) return 1;

	return 0;
}




int interface_update_element_values(Interface* interface, Materials* materials_struct, Solver_Config* solver_config) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (interface == NULL ||
		interface->element_1 == NULL ||
		interface->element_2 == NULL ||
		interface->face == NULL ||
		materials_struct == NULL ||
		solver_config == NULL ||
		solver_config->dt <= 0) return 1;

	// -----------------------
	// GET THE PHYSICAL FIELDS
	// -----------------------
	// Only to see the number and type of fields
	Physical_Fields_Types* physical_fields_types;
	int n_fields;
	if (solver_config_get_fields(solver_config, &physical_fields_types, &n_fields) == 1) return 1;



	// ---------------------
	// UPDATE ELEMENT VALUE
	// ---------------------
	for (int i = 0; i < n_fields; i++) {
		Physical_Fields_Types physical_field_type = physical_fields_types[i];
		if (
			interface_update_element_value(interface, physical_field_type, materials_struct, solver_config)
			== 1) {
			free(physical_fields_types);
			return 1;
		}
	}



	return 0;
}





int interface_update_element_value(Interface* interface, Physical_Fields_Types physical_field_type,
	Materials* materials_struct, Solver_Config* solver_config) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (interface == NULL ||
		interface->element_1 == NULL ||
		interface->element_2 == NULL ||
		interface->face == NULL ||
		materials_struct == NULL ||
		solver_config == NULL || 
		solver_config->dt <= 0)
		return 1;

	// ------------
	// GET MATERIAL
	// ------------
	Material* material = materials_find_by_id(materials_struct, interface->element_1->material_id);
	if (material == NULL) return 1;


	// ------------
	// GET FLUX
	// ------------
	Physical_Field* physical_field_flux = physical_fields_get_field(interface->flux, physical_field_type);
	if (physical_field_flux == NULL) return 1;

	// ------------
	// UPDATE VALUE
	// ------------
	if (
		flux_implement(physical_field_flux, interface->element_1, material, solver_config, -1.0)
		== 1)
		return 1;
	if (
		flux_implement(physical_field_flux, interface->element_2, material, solver_config, 1.0)
		== 1)
		return 1;


	return 0;
}








void interfaces_destroy(Interface** interface_struct) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (interface_struct == NULL || *interface_struct == NULL) return;

	free((*interface_struct)->flux);
	(*interface_struct)->flux == NULL;
}


void interface_destroy(Interfaces** interfaces_struct) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (interfaces_struct == NULL || *interfaces_struct == NULL) return;

	for (int i = 0; i < (*interfaces_struct)->n_interfaces; i++) {
		interfaces_destroy(&(*interfaces_struct)->interface_array[i]);
	}

	// --------------
	// Destroy struct
	// --------------
	free(*interfaces_struct);
	*interfaces_struct = NULL;

}





int interfaces_calculate_flux(Interfaces* interfaces, Materials* materials) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (interfaces == NULL ||
		materials == NULL) return 1;

	// ------------
	// CALCULATE FLUX
	// ------------
	for (int i = 0; i < interfaces->n_interfaces; i++) {
		if( interface_calculate_fluxes(&interfaces->interface_array[i], materials) == 1 ) return 1;
	}

	return 0;
}





int interfaces_update_element_values(Interfaces* interfaces, Materials* materials_struct, Solver_Config* solver_config) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (interfaces == NULL ||
		interfaces->n_interfaces <= 0 ||
		materials_struct == NULL ||
		solver_config == NULL ||
		solver_config->dt <= 0) return 1;

	// ------------
	// CALCULATE VALUES
	// ------------
	for (int i = 0; i < interfaces->n_interfaces; i++) {
		if( interface_update_element_values(&interfaces->interface_array[i], materials_struct, solver_config) == 1) return 1;
	}

	return 0;
}