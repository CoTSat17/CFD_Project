#include <boundary_conditions.h>
int compare_descending_2(const void* a, const void* b);


int boundary_create(Face* face, Boundary* memory_position, Physical_Fields_Types physical_fields_types[], int n_fields) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (face == NULL ||
		memory_position == NULL ||
		face->element == NULL ||
		physical_fields_types == NULL ||
		n_fields <=0) return 1;


	// ------------
	// Create boundary
	// ------------
	Boundary* new_boundary = memory_position;

	new_boundary->face = face;
	new_boundary->element = face->element;
	new_boundary->BC_type = calloc(n_fields, sizeof(Boundary_Type));
	if (new_boundary->BC_type == NULL) return 1;
	// apply BC 
	for (int i = 0; i < n_fields; i++) {
		new_boundary->BC_type[i] = NEUMAN;
	}

	// Create the physical fields, one for the values and another for fluxes
	int response = physical_fields_create(&new_boundary->fixed_values, n_fields, physical_fields_types);
	if (response == 1) {
		free(new_boundary->BC_type);
		new_boundary->BC_type = NULL;
		return 1;
	}
	response = physical_fields_create(&new_boundary->flux, n_fields, physical_fields_types);
	if (response == 1) {
		free(new_boundary->BC_type);
		new_boundary->BC_type = NULL;
		free(new_boundary->fixed_values);
		new_boundary->fixed_values = NULL;
		return 1;
	}


	return 0;

}




int boundary_get_bc_type(Boundary* boundary_struct, Physical_Fields_Types physical_field_type, Boundary_Type** p_bc_type) {
	/// ------------
	/// CHECK INPUTS
	/// ------------
	if (boundary_struct == NULL ||
		boundary_struct->fixed_values == NULL ||
		physical_field_type < 0 ||
		physical_field_type >= N_FIELDS ||
		p_bc_type == NULL)
		return 1;

	/// -------------------
	/// GET NECESARY VALUES
	/// -------------------
	// The BC_Type is ordered in the same way as the physical fields
	// Getting the pointer where the physical fields starts and where the one beein searched is,
	// the difference is the poisition in the array
	Physical_Fields* p_physical_fields = boundary_struct->fixed_values;
	Physical_Field* p_correspoinding_physical_fields = physical_fields_get_field(p_physical_fields, physical_field_type);
	if (p_correspoinding_physical_fields == NULL) return 1;

	(*p_bc_type) = &boundary_struct->BC_type[ (int)(p_correspoinding_physical_fields - p_physical_fields->physical_fields_array)];
	return 0;
}






int boundary_update(Boundary* boundary, Physical_Fields_Types physical_field_type, Boundary_Type bc_type_new, float value) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundary == NULL ||
		physical_field_type >= N_FIELDS ||
		physical_field_type < 0 ||
		bc_type_new < 0 ||
		bc_type_new >= N_BOUNDARIES)
		return 1;
	
	/// -----------------------------------------
	/// GET THE BOUNDARY FIXED VALUE AND BC TYPE
	/// -----------------------------------------
	
	// Get the physical field where the fixed value is stored
	Physical_Field* physical_field = physical_fields_get_field(boundary->fixed_values, physical_field_type);
	if (physical_field == NULL) return 1;

	// Get the boundary condition type
	Boundary_Type* bc_type;
	int response = boundary_get_bc_type(boundary, physical_field_type, &bc_type);
	if (response == 1) return 1;



	// ------------
	// UPDATE BOUNDARY
	// ------------
	*bc_type = bc_type_new;
	physical_field->value = value;

	return 0;

}


int boundary_calculate_fluxes(Boundary* boundary, Materials* materials_struct) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundary == NULL ||
		materials_struct == NULL
		) return 1;


	// -----------------------
	// GET THE PHYSICAL FIELDS
	// -----------------------
	// Only to see the number and type of fields
	const Physical_Fields* physical_fields = boundary->element->physical_fields; 


	// -----------------------
	// CALCULATE FLUXES
	// -----------------------
	for (int i = 0; i < physical_fields->n_fields; i++) {
		Physical_Fields_Types physical_field_type = physical_fields->physical_fields_array[i].type;
		if (
			boundary_calculate_flux(boundary, physical_field_type, materials_struct)
			== 1) 
			return 1;
	}

	return 0;

}



int boundary_calculate_flux(Boundary* boundary, Physical_Fields_Types physical_field_type, Materials* materials_struct) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundary == NULL ||
		physical_field_type >= N_FIELDS ||
		physical_field_type <0 ||
		materials_struct == NULL ||
		boundary->element == NULL ||
		boundary->face == NULL
		) return 1;

	// --------------------
	// PREPARE VALUES
	// --------------------
	
	// Get the boundary condition type
	Boundary_Type* bc_type;
	if (boundary_get_bc_type(boundary, physical_field_type, &bc_type) == 1) return 1;

	// Get the position where the flux is
	Physical_Field* physical_field_flux = physical_fields_get_field(boundary->flux, physical_field_type);
	if (physical_field_flux == NULL) return 1;

	// Get the fixed value of de BC
	Physical_Field* physical_field_fixed_value = physical_fields_get_field(boundary->fixed_values, physical_field_type);
	if (physical_field_fixed_value == NULL) return 1;

	// --------------------
	// CALCULATE VALUE
	// --------------------
	switch (*bc_type) {
	case NEUMAN: {
		/// FLUX FOR NEUMAN
		// The flux is the one imposed by the BC
		physical_field_flux->value = -physical_field_fixed_value->value;
		break;
	}
	case DIRICHLET: {
		/// FLUX FOR DIRICHLET
		// The flux is calculated based on the value imposed on the face
		Physical_Field* element_field = physical_fields_get_field(boundary->element->physical_fields, physical_field_type);
		if (element_field == NULL) return 1;

		double element_field_value = element_field->value;
		double bc_field_value = physical_field_fixed_value->value;
		double distance = element_dist_to_face(boundary->element, boundary->face);
		double area = boundary->face->area;

		// Get the material 
		Material* material = materials_find_by_id(materials_struct, boundary->element->material_id);
		if (material == NULL) return 1;
		
		if (
			flux_calculate(physical_field_flux, element_field_value, bc_field_value, distance, area, material) 
			== 1) return 1;

		break;
	}
	default: 
		return 1;
	}





	return 0;

}




int boundary_update_element_values(Boundary* boundary, Materials* materials_struct, Solver_Config* solver_config) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundary == NULL ||
		materials_struct == NULL ||
		solver_config == NULL ||
		solver_config->dt <= 0
		) return 1;


	// -----------------------
	// GET THE PHYSICAL FIELDS
	// -----------------------
	// Only to see the number and type of fields
	Physical_Fields_Types* physical_fields_types;
	int n_fields;
	if ( solver_config_get_fields(solver_config, &physical_fields_types, &n_fields) == 1) return 1;


	// ---------------------
	// UPDATE ELEMENT VALUE
	// ---------------------
	for (int i = 0; i < n_fields; i++) {
		Physical_Fields_Types physical_field_type = physical_fields_types[i];
		if (
			boundary_update_element_value(boundary, physical_field_type, materials_struct, solver_config)
			== 1) {
			free(physical_fields_types);
			return 1;
		}
	}


	free(physical_fields_types);
	return 0;


}


int boundary_update_element_value(Boundary* boundary, Physical_Fields_Types physical_field_type, Materials* materials_struct,
	Solver_Config* solver_config) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundary == NULL ||
		boundary->element == NULL ||
		boundary->face == NULL ||
		materials_struct == NULL ||
		solver_config == NULL) 
		return 1;


	// ------------
	// GET MATERIAL
	// ------------
	Material* material = materials_find_by_id(materials_struct, boundary->element->material_id);
	if (material == NULL) return 1;


	// ------------
	// GET FLUX
	// ------------
	Physical_Field* physical_field_flux = physical_fields_get_field(boundary->flux, physical_field_type);
	if (physical_field_flux == NULL) return 1;

	// ------------
	// UPDATE VALUE
	// ------------
	if (
		flux_implement(physical_field_flux, boundary->element, material, solver_config, -1.0f)
		== 1)
		return 1;

	return 0;
}




Boundary* boundary_find_by_id(Boundaries* boundaries_struct, int nodes_id[], int n_nodes) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundaries_struct == NULL || 
		boundaries_struct->boundary_array == NULL ||
		boundaries_struct->n_boundaries <= 0||
		nodes_id == NULL || 
		n_nodes <= 0) return NULL;


	// ------------
	// SORT THE IDS
	// ------------
	qsort(nodes_id, n_nodes, sizeof(int), compare_descending_2);

	// ----------------------------
	// SEARCH THROUGH EACH BOUNDARY
	// ----------------------------

	Boundary* boundary;
	for (int i = 0; i < boundaries_struct->n_boundaries; i++) {
		// Get the array
		boundary = &boundaries_struct->boundary_array[i];

		// Check boundary
		if (boundary->element == NULL ||
			boundary->element->element_type == NULL ||
			boundary->face == NULL ||
			boundary->face->nodes_id_sorted == NULL) {
			continue;
		}


		// Check if n_nodes is the same in this boundary
		if (boundary->element->element_type->node_per_face != n_nodes) continue;

		// If n_nodes are equal get the nodes form the Boudnary
		int* boundary_nodes_id = boundary->face->nodes_id_sorted;
		// Compare the ids
		int equal = 1;
		for (int j = 0; j < n_nodes; j++) {
			if (nodes_id[j] != boundary_nodes_id[j]) {
				equal = 0;
				break;
			}
		}
		// Check if all nodes where equal (equal = 1)
		if (equal) return boundary;



	}

	return NULL;

}




void boundary_clear(Boundary** boundary_struct) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundary_struct == NULL || *boundary_struct == NULL) return;

	free((*boundary_struct)->BC_type);
	(*boundary_struct)->BC_type = NULL;
	free((*boundary_struct)->fixed_values);
	(*boundary_struct)->fixed_values = NULL;
	free((*boundary_struct)->flux);
	(*boundary_struct)->flux = NULL;

}




void boundaries_destroy(Boundaries** boundaries_struct) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundaries_struct == NULL || *boundaries_struct == NULL) return;

	for (int i = 0; i < (*boundaries_struct)->n_boundaries; i++) {
		boundary_clear(&(*boundaries_struct)->boundary_array[i]);
	}

	// --------------
	// Destroy struct
	// --------------
	free(*boundaries_struct);
	*boundaries_struct = NULL;
}




int boundaries_calculate_flux(Boundaries* boundaries, Materials* materials) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundaries == NULL ||
		materials == NULL) return 1;


	// ------------
	// CALCULATE FLUX
	// ------------
	for (int i = 0; i < boundaries->n_boundaries; i++) {
		if ( boundary_calculate_fluxes(&boundaries->boundary_array[i], materials) != 0) return 1;
	}

	return 0;
}




int boundaries_update_element_values(Boundaries* boundaries, Materials* materials_struct, Solver_Config* solver_config) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundaries == NULL ||
		boundaries->n_boundaries <= 0 ||
		materials_struct == NULL ||
		solver_config == NULL ||
		solver_config->dt <= 0)
		return 1;

	// ------------
	// CALCULATE VALUES
	// ------------
	for (int i = 0; i < boundaries->n_boundaries; i++) {
		if ( 
			boundary_update_element_values(&boundaries->boundary_array[i], materials_struct, solver_config)
			== 1) 
			return 1;
	}

	return 0;
}







int boundaries_update(Boundaries* boundaries, Physical_Fields_Types physical_fields_type[], Boundary_Type bc_type[], 
	float values[], int n_fieds, int* nodes_id[], int n_nodes[], int n_faces) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundaries == NULL ||
		physical_fields_type == NULL ||
		bc_type == NULL ||
		values == NULL ||
		n_fieds <= 0 ||
		nodes_id == NULL ||
		n_nodes == NULL ||
		n_faces <= 0)
		return 1;

	// --------------
	// FIND EACH FACE 
	// --------------
	for (int i = 0; i < n_faces; i++) {
		// FIND THE CORRESPONDING BOUNDARY STRUCT
		Boundary* found_boundary = boundary_find_by_id(boundaries, nodes_id[i], n_nodes[i]);
		if (found_boundary == NULL) return 1;

		// FOR THE BOUNDARY STRUCT IMPLEMENT ALL FIELDS BC
		for (int j = 0; j < n_fieds; j++) {
			if ( 
				boundary_update(found_boundary, physical_fields_type[j], bc_type[j], values[j])
				== 1)
				return 1;
		}
	}


	return 0;
}








/// <summary>
/// Used in qsort for a int array.
/// </summary>
int compare_descending_2(const void* a, const void* b)
{
	return *(int*)b - *(int*)a;
}

