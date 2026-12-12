#include <flux.h>


int flux_calculate(Physical_Field* p_field_flux, double value_1, double value_2, float distance, float area, Material* material) {
	/// ------------
	/// CHECK INPUTS
	/// ------------
	if (p_field_flux == NULL ||
		distance <= 0 ||
		area <= 0 ||
		material == NULL)
		return 1;

	/// ----------------------
	/// DIFFUSIVE CALCULATION
	/// ----------------------

	/// SELECT "diffusive_coefficient" VALUE
	/// Depending on the field type a different value is selected
	float diffusive_coefficient;
	switch (p_field_flux->type) {
	case FIELD_TEMPERATURE:
		diffusive_coefficient = material->thermal_conductivity;
		break;
	case FIELD_VELOCITY_X:
	case FIELD_VELOCITY_Y:
	case FIELD_VELOCITY_Z:
		diffusive_coefficient = material->viscosity;
		break;
	default:
		return 1;
	}

	// Calculate
	int response = flux_calculate_diffusive(&p_field_flux->value, value_1, value_2, distance, diffusive_coefficient, area);
	if (response == 1) return 1;



	return 0;
}






int flux_calculate_diffusive(double* p_flux, double value_1, double value_2, float distance,
	float diffusive_coefficient, float area) {
	/// ------------
	/// CHECK INPUTS
	/// ------------
	if (p_flux == NULL ||
		distance <= 0 ||
		area <= 0) return 1;

	/// ---------------------------
	/// CALCULATE DIFFUSIVE FLUX
	/// ---------------------------
	// F_diff = -Coefficient * (grad(phi) . n) * A
	*p_flux = diffusive_coefficient * ((value_1 - value_2) / distance) * area;

	return 0;




}








int flux_implement(Physical_Field* p_field_flux, Element* element, Material* material, Solver_Config* solver_config, float normal) {
	/// ------------
	/// CHECK INPUTS
	/// ------------
	if (p_field_flux == NULL ||
		element == NULL ||
		solver_config == NULL ||
		material == NULL ||
		solver_config->dt <= 0.0)
		return 1;


	/// ------------------------------------------------
	/// SELECT "accumulation coefficient" VALUE
	/// ------------------------------------------------
	/// Depending on the field type a different value is selected
	float density = material->density;
	if (density <= 0.0f) return 1;
	float volume = element->volume;
	if (volume <= 0.0f) return 1;
	float accumulation_coefficient;
	switch (p_field_flux->type) {
	case FIELD_TEMPERATURE: {
		float cp = material->specific_heat;
		accumulation_coefficient = volume * density * cp;
		break;
	}

	case FIELD_VELOCITY_X:
	case FIELD_VELOCITY_Y:
	case FIELD_VELOCITY_Z:
		accumulation_coefficient = density * volume;
		break;
	default:
		return 1;
	}


	/// -----------------------------------------------
	/// GET THE ELEMENT FIELD FOR THE CORRESPONDING TYPE
	/// -----------------------------------------------
	Physical_Field* element_field = physical_fields_get_field(element->physical_fields, p_field_flux->type);
	if (element_field == NULL) return 1;

	element_field->value += normal * solver_config->dt / accumulation_coefficient * p_field_flux->value;


	return 0;
}