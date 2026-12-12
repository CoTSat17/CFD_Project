#pragma once
#include "faces.h"
#include "materials.h"
#include "flux.h"
#include "physical_fields.h"
#include "solver_config.h"

typedef enum 
{
	DIRICHLET,
	NEUMAN,
	N_BOUNDARIES
}Boundary_Type;



typedef struct Boundary {
	Face* face;		// Face where the BC is situated
	Boundary_Type* BC_type;	// Type of boundary condition applied
	Physical_Fields* flux;		// Array of physcial fields, with the flux for each one
	Physical_Fields* fixed_values;	// Array of physcial fields, with the BC value for each one
	Element* element;
}Boundary;


/// <summary>
/// Creates a boundary struct at the desired position in memory
/// <para>By default a Neuman with value 0.0 is implemented.</para>
/// </summary>
/// <param name="face">Face where the boundary condition is located</param>
/// <param name="memory_position"> Pointer where the new boundary must be stored</param>
/// <param name="physical_fields_types"> Array of "Physical fields</param>
/// <param name="n_fields"> Number of physical fields in the array</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int boundary_create(Face* face, Boundary* memory_position, Physical_Fields_Types physical_fields_types[], int n_fields);



/// <summary>
/// Get the Boundary condition type for the corresponding Physical field
/// </summary>
/// <param name="boundary_struct">Boundary condition struct</param>
/// <param name="physical_field">The physical field form which the BC type will be searched</param>
/// <param name="p_bc_type">Pointer to where the boundary condition type will be saved</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int boundary_get_bc_type(Boundary* boundary_struct, Physical_Fields_Types physical_field_type, Boundary_Type** p_bc_type);





/// <summary>
/// Updates the boundary condition to the dessired type and value
/// </summary>
/// <param name="boundary">Boundary to be changed</param>
/// <param name="physical_field_type">The field type to be updated</param>
/// <param name="bc_type">Type of boundary dessired:	DIRICHLET; NEUMAN</param>
/// <param name="value">Value of the boundary condition</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int boundary_update(Boundary* boundary, Physical_Fields_Types physical_field_type, Boundary_Type bc_type, float value);


/// <summary>
/// Calculates the flux due to boundary conditions
/// </summary>
/// <param name="boundary">Boundary where the flux will be calculated</param>
/// <param name="physical_field_type">Type of physical field to calcualte</param>
/// <param name="materials_struct">Materials struct that contains the element material</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int boundary_calculate_flux(Boundary* boundary, Physical_Fields_Types physical_field_type, Materials* materials_struct);

/// <summary>
/// Calculate the fluxes of the different boundary conditions
/// </summary>
/// <param name="boundary">Boundary struct to be calculated</param>
/// <param name="materials_struct">Materials struct that contains the element material</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int boundary_calculate_fluxes(Boundary* boundary, Materials* materials_struct);



/// <summary>
/// Calculates the new element value due to the effects of the type of BC
/// </summary>
/// <param name="boundary">Boundary to be implemented</param>
/// <param name="physical_field_type">Type of physical field to calcualte</param>
/// <param name="materials_struct">Pointer to "materias_struct" where the fluid materials are stored</param>
/// <param name="solver_config">Configuration of the solver</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int boundary_update_element_value(Boundary* boundary, Physical_Fields_Types physical_field_type, 
	Materials* materials_struct, Solver_Config* solver_config);


/// <summary>
/// Calculates the new value of the physical fields due to the effects of the BC
/// </summary>
/// <param name="boundary">Boundary to be implemented</param>
/// <param name="physical_field_type">Type of physical field to calcualte</param>
/// <param name="materials_struct">Pointer to "materias_struct" where the fluid materials are stored</param>
/// <param name="solver_config">Configuration of the solver</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int boundary_update_element_values(Boundary* boundary, Materials* materials_struct, Solver_Config* solver_config);




/// <summary>
/// Finds the "Boundary" with the corresponding "nodes id"'s
/// </summary>
/// <param name="boundaries_struct">Struct where the "boundary" will be searched</param>
/// <param name="nodes_id">Array of node_ids</param>
/// <param name="n_nodes">Number of nodes in the Boudnary</param>
/// <returns>Pointer to the boundary if found || NULL if not found or error</returns>
Boundary* boundary_find_by_id(Boundaries* boundaries_struct, int nodes_id[], int n_nodes);



void boundary_clear(Boundary** boundary_struct);



typedef struct Boundaries {
	Boundary* boundary_array;
	int n_boundaries;
}Boundaries;


/// <summary>
/// Destroy Boundaries struct and the "boundary struct" that form it
/// </summary>
/// <param name="boundaries_struct">Boundaries struct to be deleted</param>
void boundaries_destroy(Boundaries** boundaries_struct);



/// <summary>
/// Calculates the flux due to boundary conditions
/// <para>--</para>
/// </summary>
/// <param name="boundaries"> Group of boundaries where the flux will be calculated</param>
/// <param name="materials_struct">Pointer to "materias_struct" where the fluid materials are stored</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int boundaries_calculate_flux(Boundaries* boundaries, Materials* materials);



/// <summary>
/// Calculates the new element value due to the effects of the BC
/// </summary>
/// <param name="boundary">Group of boundary to be implemented</param>
/// <param name="materials_struct">Pointer to "materias_struct" where the fluid materials are stored</param>
/// <param name="solver_config">Configuration of the solver</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int boundaries_update_element_values(Boundaries* boundaries, Materials* materials_struct, Solver_Config* solver_config);




/// <summary>
/// Update the BC for the indicated fields, with the corresponding values
/// </summary>
/// <param name="boundaries">Struct where the BC are stored</param>
/// <param name="physical_fields_type">Array with the field types to be updated</param>
/// <param name="bc_type">Array with the Type of BC applied for each field type, the position in the array must be the same of the corresponding field</param>
/// <param name="values">Array with the Values of BC applied for each field type, the position in the array must be the same of the corresponding field</param>
/// <param name="n_fieds">Number of fields to update</param>
/// <param name="nodes_id">Array with the nodes ids that indicate the faces of the BC</param>
/// <param name="n_nodes">Array with the nubmer of nodes that each face has</param>
/// <param name="n_faces">Total number of faces</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int boundaries_update(Boundaries* boundaries,Physical_Fields_Types physical_fields_type[], Boundary_Type bc_type[], float values[], int n_fieds,
	int* nodes_id[], int n_nodes[], int n_faces);

