#pragma once
#include <stdlib.h>



typedef struct Material {
	int id;
	float density;
	float viscosity;
	float thermal_conductivity;
	float specific_heat;
}Material;


/// <summary>
/// Creates a Material struct with the given data
/// </summary>
/// <para>---- Array_Structure: [id, density, viscosity, thermal_conductivity, specific_heat]</para>
/// </param>
/// <returns>Pointer to a "Material" struct  || NULL: if error detected</returns>
Material* material_create( float material_data[]);



typedef struct Materials {
	Material** material_array;
	int n_materials;
}Materials;


/// <summary>
/// From a already existing elements struct, its filled with the corresponding data
/// </summary>
/// <param name="materials"> Struct to be filled </param>
/// <param name="material_data"> Array_Structure: [id, density, viscosity, thermal_conductivity, specific_heat] </param>
/// <param name="count"> Number of materials</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int materials_fill(Materials* materials,float* material_data,int count);



/// <summary>
/// Destroy "Materials_Struct" and its components
/// </summary>
/// <param name="materials_struct"> "Materials_Struct" to be destroyed</param>
void materials_destroy(Materials** materials_struct);


/// <summary>
/// Searches for the material with the correspoinding ID
/// </summary>
/// <param name="materials_struct">Materials Struct where to search</param>
/// <param name="id">ID to search</param>
/// <returns>Pointer to the corresponding material_struct || NULL if error or not found</returns>
Material* materials_find_by_id(Materials* materials_struct, int id);
