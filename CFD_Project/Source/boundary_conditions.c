#include <boundary_conditions.h>
int compare_descending_2(const void* a, const void* b);


int boundary_create(Face* face, Boundary* memory_position) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (face == NULL || memory_position == NULL || face->element == NULL) return 1;


	// ------------
	// Create boundary
	// ------------
	Boundary* new_boundary = memory_position;

	new_boundary->face = face;
	new_boundary->element = face->element;
	new_boundary->BC_type = DIRICHLET;
	new_boundary->fixed_value = 0.0;
	new_boundary->flux = 0.0;


	return 0;


}


int boundary_update(Boundary* boundary, Boundary_Type bc_type, float value) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundary == NULL || bc_type >= N_BOUNDARIES) return 1;

	// ------------
	// UPDATE BOUNDARY
	// ------------
	boundary->BC_type = bc_type;
	boundary->fixed_value = value;

	return 0;

}





int boundary_calculate_flux(Boundary* boundary) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundary == NULL ) return 1;

	// The process depends on the type of boundary
	if (boundary->BC_type == NEUMAN) {
		boundary->flux = boundary->fixed_value;
	}
	else if (boundary->BC_type == DIRICHLET) {
		if ( boundary->element == NULL || boundary->face == NULL) return 1;
		boundary->flux = (boundary->fixed_value - boundary->element->test_value)
									/ element_dist_to_face(boundary->element, boundary->face);
	}


	return 0;

}





int boundary_update_element_value(Boundary* boundary, Materials* materials_struct, float dt) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundary == NULL || boundary->element == NULL || boundary->face == NULL || materials_struct == NULL || dt <= 0) return 1;


	// ------------
	// GET VALUES
	// ------------
	Material* material = materials_find_by_id(materials_struct, boundary->element->material_id);
	if (material == NULL) return 1;
	float density = material->density;
	float cp = material->specific_heat;
	float k = material->thermal_conductivity;
	if (density <= 0 || cp <= 0 || k <= 0) return 1;
	// ------------
	// UPDATE VALUE
	// ------------
	boundary->element->test_value += dt / (density * cp * boundary->element->volume) * (k * boundary->flux * boundary->face->area);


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





void boundaries_destroy(Boundaries** boundaries_struct) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundaries_struct == NULL || *boundaries_struct == NULL) return;

	// --------------
	// Destroy struct
	// --------------
	free(*boundaries_struct);
	*boundaries_struct = NULL;
}




int boundaries_calculate_flux(Boundaries* boundaries) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundaries == NULL) return 1;


	// ------------
	// CALCULATE FLUX
	// ------------
	for (int i = 0; i < boundaries->n_boundaries; i++) {
		if ( boundary_calculate_flux(&boundaries->boundary_array[i]) != 0) return 1;
	}

	return 0;
}




int boundaries_update_element_value(Boundaries* boundaries, Materials* materials_struct, float dt) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundaries == NULL || boundaries->n_boundaries <= 0 || materials_struct == NULL || dt <= 0) return 1;

	// ------------
	// CALCULATE VALUES
	// ------------
	for (int i = 0; i < boundaries->n_boundaries; i++) {
		if ( boundary_update_element_value(&boundaries->boundary_array[i], materials_struct, dt) == 1) return 1;
	}

	return 0;
}







int boundaries_update(Boundaries* boundaries, Boundary_Type bc_type, float value, int* nodes_id[], int n_nodes[], int n_boundaries) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (boundaries == NULL ||
		bc_type >= N_BOUNDARIES ||
		nodes_id == NULL ||
		n_nodes == NULL ||
		n_boundaries <= 0)
		return 1;

	// --------------------------
	// FIND EACH BC AND UPDATE IT
	// --------------------------
	for (int i = 0; i < n_boundaries; i++) {
		// Find the boundary condition
		Boundary* found_boundary = boundary_find_by_id(boundaries, nodes_id[i], n_nodes[i]);
		if (found_boundary == NULL) return 1;

		// Update Boundary condition
		if (boundary_update(found_boundary, bc_type, value) == 1) return 1;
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

