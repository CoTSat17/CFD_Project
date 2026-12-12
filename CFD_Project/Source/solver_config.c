#include <solver_config.h>



int solver_config_fill(Solver_Config* solver_struct, float* solver_data) {
	// CHECK INPUTS
	if (solver_struct == NULL || solver_data == NULL) return 1;

	solver_struct->solver_type = solver_data[0];
	solver_struct->t_start = solver_data[1];
	solver_struct->t_end = solver_data[2];
	solver_struct->dt = solver_data[3];

	return 0;

}




int solver_config_get_fields(Solver_Config* solver_struct, Physical_Fields_Types** field_types, int* n_fields) {
	/// ------------
	/// CHECK INPUTS
	/// ------------
	if (solver_struct == NULL || field_types == NULL || n_fields == NULL) return 1;


	/// ------------
	// GET SOLVER TYPE
	/// ------------
	int solver_type = solver_struct->solver_type;

	/// ------------
	// FROM THE VALUE DETERMINE THE SOLUTION
	/// ------------
	switch (solver_type) {
	case (1): {
		// TEMPERATURE
		*n_fields = 1;
		*field_types = calloc(*n_fields, sizeof(Physical_Fields_Types));
		(*field_types)[0] = FIELD_TEMPERATURE;
		return 0;
	}
	default: return 1;
	}

}

