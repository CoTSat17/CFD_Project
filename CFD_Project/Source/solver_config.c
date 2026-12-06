#include <solver_config.h>



int fill_solver_config(Solver_Config* solver_struct, float* solver_data) {
	// CHECK INPUTS
	if (solver_struct == NULL || solver_data == NULL) return 1;

	solver_struct->t_start = solver_data[0];
	solver_struct->t_end = solver_data[1];
	solver_struct->dt = solver_data[2];

	return 0;

}


