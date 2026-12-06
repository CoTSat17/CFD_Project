#include "main.h"

int main() {

	Nodes nodes;
	Elements elements;
	Materials materials_struct;
	Solver_Config solver_struct;
	Faces faces;
	Interfaces* interfaces;
	Boundaries* boundaries;

	int file_read_response = file_read(&nodes, &elements, &materials_struct, &solver_struct, &faces, &boundaries, &interfaces);
	if (file_read_response == 1) return 1;


	
	double time = solver_struct.t_start;
	for (int i = 0; solver_struct.t_end >= time; i++) {
		printf("\n\n -- TIME STEP -- %f\n", time);
		for (int j = 0; j < elements.n_elements; j++) {
			printf("%f\t", elements.elements[j]->test_value);
		}
		interfaces_calculate_flux(interfaces);
		boundaries_calculate_flux(boundaries);
		interfaces_update_element_value(interfaces, &materials_struct, solver_struct.dt);
		boundaries_update_element_value(boundaries, &materials_struct, solver_struct.dt);

		time = solver_struct.dt * i;
	}

	return 0;

}