#pragma once
#include <stdlib.h>
#include <physical_fields.h>

typedef struct Solver_Config {
	float t_start;
	float t_end;
	float dt;
	int solver_type;
}Solver_Config;

/// <summary>
/// Fill the solver config struct with the data
/// </summary>
/// <param name="solver_struct">Struct to be filled</param>
/// <param name="solver_data">Array with the data: [solver_type, t_start, t_end, dt]</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int solver_config_fill(Solver_Config* solver_struct, float* solver_data);

/// <summary>
/// Based on the solver type, return the Physical fields needed
/// </summary>
/// <param name="solver_struct">Struct with the necesary data</param>
/// <param name="p_field_types">Pointer to where the values will be stored</param>
/// <param name="p_n_fields">Pointer to where the number of fields will be stored</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int solver_config_get_fields(Solver_Config* solver_struct, Physical_Fields_Types** field_types, int* n_fields);
