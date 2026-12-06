#include <materials.h>

Material* material_create( float material_data[]) {
	// -----------
	// CHECK INPUT
	// -----------
	if (material_data == NULL) return NULL;


	// -----------
	// CREATE MATERIAL
	// -----------
	Material* material_struct = (Material*)malloc(sizeof(Material));
	if (material_struct == NULL) return NULL;

	material_struct->id = material_data[0];
	material_struct->density = material_data[1];
	material_struct->viscosity = material_data[2];
	material_struct->thermal_conductivity = material_data[3];
	material_struct->specific_heat = material_data[4];

	return material_struct;


}







int materials_fill(Materials* materials,float* material_data,int n_materials) {
	/// ------------
	/// CHECK INPUTS
	/// ------------
	if (materials == NULL || material_data == NULL || n_materials < 0) return 1;





	/// -----------------------------------------
	/// CREATE THE ARRAY OF POINTERS TO MATERIALS
	/// -----------------------------------------
	materials->material_array = (Material**)malloc(n_materials * sizeof(Material*));
	if (materials->material_array == NULL) return 1;

	// ---------------------
	// CREATE THE MATERIALS
	// ---------------------
	materials->n_materials = 0;
	for (int i = 0; i < n_materials; i++) {
		materials->material_array[i] = material_create(&material_data[i * 5]);
		if (materials->material_array[i] == NULL) {
			materials_destroy( &materials );
			return 1;
		}
		materials->n_materials++;
	}

	return 0;
	 
}




void materials_destroy(Materials** materials_struct) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (materials_struct == NULL || *materials_struct == NULL) return;

	// -----------------------
	// DESTROY MATERIAL ARRAY
	// -----------------------
	for (int i = 0; i < (*materials_struct)->n_materials; i++) {
		free((*materials_struct)->material_array[i]);
		(*materials_struct)->material_array[i] = NULL;
	}
	free((*materials_struct)->material_array);
	(*materials_struct)->material_array = NULL;

	// -----------------------
	// DESTROY MATERIALS STRUCT
	// -----------------------
	free(*materials_struct);
	*materials_struct = NULL;

}



Material* materials_find_by_id(Materials* materials_struct, int id) {
	/// ------------
	/// CHECK INPUTS
	/// ------------
	if (materials_struct == NULL || id < 0) return NULL;


	/// ------------
	/// FIND MATERIAL WITH ID
	/// ------------
	for (int i = 0; i < materials_struct->n_materials; i++) {
		if (materials_struct->material_array[i]->id == id) return materials_struct->material_array[i];
	}

	return NULL;

}