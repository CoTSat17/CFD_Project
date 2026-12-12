#pragma once
#include "element.h"
#include "faces.h"
#include <materials.h>
#include "flux.h"


/// <summary>
/// <para>Struct for the interface between elements.</para>
/// <para>Its normal is the same as the normal of "Element_1".</para>
/// </summary>
typedef struct Interface {
	Physical_Fields* flux;			///< Flux value between the elements
	Element* element_1; ///< Pointer to the "Element" struct that shares normal with the interface
	Element* element_2; ///< Pointer to the "Element" struct that has it's normal in the opposite direction 
	Face* face;			///< Face that forms the interface
} Interface;

/// <summary>
/// Creates a interface struct at the desired position in memory
/// <para>The flux default value is 0</para>
/// </summary>
/// <param name="element_1">Element" struct that shares normal with the interface</param>
/// <param name="element_2">"Element" struct that has it's normal in the opposite direction</param>
/// <param name="face">One of the two Face struts that define the same face
/// <param name="memory_position"> Pointer where the new interface must be stored
/// <param name="physical_fields_types"> Array of "Physical fields</param>
/// <param name="n_fields"> Number of physical fields in the array</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int interface_create(Element* element_1, Element* element_2, Face* face, Interface* memory_position, 
	Physical_Fields_Types physical_fields_types[], int n_fields);


/// <summary>
/// Calculates the flux in the interface between the 2 elements
/// <para>--</para>
/// <para>The flux is calculates by "central diferencing"</para>
/// </summary>
/// <param name="interface_struct">Interface where the flux will be calculated</param>
/// <param name="physical_field_type">Type of physical field to calcualte</param>
/// <param name="materials_struct">Materials struct that contains the element material</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int interface_calculate_flux(Interface* interface_struct, Physical_Fields_Types physical_field_type, Materials* materials_struct);


/// <summary>
/// Calculate the fluxes of the different fields in the interface
/// </summary>
/// <param name="interface_struct">interface struct where its calculated</param>
/// <param name="materials_struct">Materials struct that contains the element material</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int interface_calculate_fluxes(Interface* interface_struct, Materials* materials_struct);



/// <summary>
/// Calculates the new value of the physical fields
/// </summary>
/// <param name="boundary">Interface to be implemented</param>
/// <param name="physical_field_type">Type of physical field to calcualte</param>
/// <param name="materials_struct">Pointer to "materias_struct" where the fluid materials are stored</param>
/// <param name="solver_config">Configuration of the solver</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int interface_update_element_values(Interface* interface, Materials* materials_struct, Solver_Config* solver_config);



int interface_update_element_value(Interface* interface, Physical_Fields_Types physical_field_type,
	Materials* materials_struct, Solver_Config* solver_config);





/// <summary>
/// Struct that stores the interfaces between elements
/// </summary>
typedef struct Interfaces {
	Interface* interface_array; // Array with all the element interfaces
	int n_interfaces;			// Number of all the interfaces stored
}Interfaces;	


/// <summary>
/// Destroy Interface struct
/// </summary>
/// <param name="interface_struct">Interface struct to be deleted</param>
void interface_destroy(Interface** interface_struct);

/// <summary>
/// Destroy Interfaces struct and the "interfaces_struct" that form it
/// </summary>
/// <param name="interfaces_struct">Interfaces struct to be deleted</param>
void interfaces_destroy(Interfaces** interfaces_struct);

/// <summary>
/// Calculates the flux for all the interfaces.
/// <para>--</para>
/// <para>The flux is calculates by "central diferencing"</para>
/// </summary>
/// <param name="interfaces">Interfaces array to be calculated</param>
/// <param name="materials_struct">Pointer to "materias_struct" where the fluid materials are stored</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int interfaces_calculate_flux(Interfaces* interfaces, Materials* materials);


/// <summary>
/// Calculates the new value of the elements based from the interfaces
/// <para>--</para>
/// The first element of the interface is stablished as the one matching the normal of the interface
/// </summary>
/// <param name="interfaces">Interfaces struct that will be calculated</param>
/// <param name="materials">Pointer to "materias_struct" where the fluid materials are stored</param>
/// <param name="solver_config">Configuration of the solver</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int interfaces_update_element_values(Interfaces* interfaces, Materials* materials_struct, Solver_Config* solver_config);
