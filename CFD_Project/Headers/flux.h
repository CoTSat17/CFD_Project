#pragma once
#include <element.h>
#include <materials.h>
#include <solver_config.h>

/// <summary>
/// Calcuate the flux for the given "Physical field" depending on its type
/// <para> FOR NOW ONLY DIFFUSIVE </para>
/// </summary>
/// <param name="p_field_flux">Ponter to the "physical_field" struct to be calculated</param>
/// <param name="value_1">Value of the first element/BC</param>
/// <param name="value_2">Value of the second element/BC</param>
/// <param name="distance">Distance between values 1 and 2</param>
/// <param name="area">Area between the values</param>
/// <param name="material">Material struct with the necesary values</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int flux_calculate(Physical_Field* p_field_flux, double value_1, double value_2, float distance, float area, Material* material);


/// <summary>
/// Calculate the flux between to elements.
/// </summary>
/// <param name="p_flux">Pointer to the flux to be calculated</param>
/// <param name="value_1">Value of the first element/BC</param>
/// <param name="value_2">Value of the second element/BC</param>
/// <param name="distance">Distance between values 1 and 2</param>
/// <param name="diffusive_coefficient">Value depending on the material and physic</param>
/// <param name="area">Area between the values</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int flux_calculate_diffusive(double* p_flux, double value_1, double value_2, float distance, 
	float diffusive_coefficient, float area);




/// <summary>
/// Apply the flux to the element
/// </summary>
/// <param name="p_field_flux">Pointer to the flux to be implemented</param>
/// <param name="element">Element where the flux will be added</param>
/// <param name="material">Material struct with the necesary values</param>
/// <param name="solver_config">Configuration of the solver</param>
/// <param name="normal">Value that the flux will be multiplied by</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int flux_implement(Physical_Field* p_field_flux, Element* element, Material* material, Solver_Config* solver_config, float normal);
