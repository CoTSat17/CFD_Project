#include <file_reader.h>

// Reserve 256 characters for each line
char line[256];
// Reserve 32 characters for the keys
char key[32];
// Number of values in each section
int count;
#define N_MAX_NODES_PER_FACE 4

int file_read(Nodes* nodes, Elements* elements, Materials* materials, Solver_Config* solver_config, Faces* faces,
	Boundaries** boundaries, Interfaces** interfaces) {
	///
	/// The imput file is divided in sections, 
	/// at the beggining of each section there is
	///		- a "KEY" describing the section 
	///		- a "COUNT" of the number of lines

	char file_path[] = "C:/Users/pedro/Desktop/New folder/Docs/Programación/CFD_Project/CFD_Project/setpup.txt";
	FILE* file = fopen(file_path, "r");
	if (!file) return 1;




	///
	/// ADVANCE THROUGH THE LINES
	///
	/// Each line is scanned, when it detects a header that contains what is described
	/// and the ammount it calls the correspoinding reader
	/// 
	/// It skips the lines that are empty
	while (fgets(line, sizeof line, file)) {

		if (line[0] == '\n') continue;

		// Search for the key indicating a new section
		sscanf_s(line, "%31s %d", &key, (unsigned)sizeof(key), &count);
		
		/// PROCESS NODES
		if (strcmp(key, "NODES") == 0) {
			printf("PROCESSING NODES \n");

			if ( file_nodes_preprocesser(file, nodes, count) == 1) return 1;




		}

		/// PROCESS ELEMENTS
		if (strncmp(key, "ELEMENT",7) == 0) {
			printf("PROCESSING ELEMENTS \n");

			// Determine the element type
			Element_Types_Avialable element_type;
			if (strcmp(key, "ELEMENT_TRI") == 0) {
				element_type = ELEMENT_TRI;
			}
			else if (strcmp(key, "ELEMENT_QUAD") == 0) {
				element_type = ELEMENT_QUAD;
			}
			else if (strcmp(key, "ELEMENT_HEXA") == 0) {
				element_type = ELEMENT_HEXA;
			}
			else return 1;

			// process the info
			if ( file_elements_preprocesser(file, elements, count, element_type, nodes, solver_config) == 1) return 1;


			// ----------------------------
			// CREATE FACES AND BOUNDARIES
			// ----------------------------
			
			// Create faces
			faces = faces_create_from_elements(elements);
			if (faces == NULL) return 1;

			// Get Fields
			Physical_Fields_Types* field_types;
			int n_fields;
			if (solver_config_get_fields(solver_config, &field_types, &n_fields) == 1) return 1;

			if (faces_clasify(faces, interfaces, boundaries, field_types, n_fields) == 1) return 1;

		}


		/// PROCESS BOUNDARY CONDITIONS
		if (strcmp(key, "BOUNDARIES") == 0) {
			printf("PROCESSING BOUNDARY CONDITIONS \n");
			if (file_boundaries_proprocesser(file, *boundaries, count) == 1) return 1;
		}


		/// PROCESS INITIAL CONDITIONS
		if (strcmp(key, "INIT_VALUES") == 0) {
			printf("PROCESSING INIT_VALUES \n");
			if (file_elements_initial_values(file, elements, count) == 1) return 1;
			
		}


		/// PROCESS MATERIALS
		if (strcmp(key, "MATERIALS") == 0) {
			printf("PROCESSING MATERIALS \n");
			if (file_materials_proprocesser(file, materials, count) == 1) return 1;
			
		}
		

		/// PROCESS SOLVER CONFIG
		if (strcmp(key, "SOLVER") == 0) {
			printf("PROCESSING SOLVER CONFIG \n");
			if (file_solver_proprocesser(file, solver_config) == 1) return 1;
			
		}




	}
	return 0;
}




int file_nodes_preprocesser(FILE* file, Nodes* nodes, int count) {

	/// -----------------------------
	/// RESERVE MEMORY FOR THE ARRAY
	/// -----------------------------
	/// For "count" nodes is: 4 float per node-> 1 id & 3 position.
	float* node_data = (float*)malloc(4* count * sizeof(float));
	if (node_data == NULL) return 1;


	/// -----------------
	/// PROCESS EACH LINE
	/// -----------------
	/// Each line is one node position with 4 values each
	/// the data is stored in a array thats used later to fill the array

	for (int i = 0; i < count*4; i++) {
		fscanf_s(file, "%f", &node_data[i]);
	}

	/// -----------------
	/// FILL NODES ARRAY
	/// -----------------
	/// With the array that stores the file data,
	/// fill the previously created "nodes" struct
	if (nodes_fill(nodes, node_data, count) == 1) {
		free(node_data);
		return 1;
	}

	return 0;
}



int file_elements_preprocesser(FILE* file, Elements* elements, int count, Element_Types_Avialable element_type,
	Nodes* nodes, Solver_Config* solver_struct) {
	/// ------------
	/// CHECK INPUTS
	/// ------------
	if (file == NULL ||
		elements == NULL ||
		count <= 0 ||
		element_type >= N_ELEMENTS ||
		nodes == NULL ||
		solver_struct == NULL) return 1;



	/// -----------------------------
	/// RESERVE MEMORY FOR THE ARRAY
	/// -----------------------------
	/// For "count" elements is: n_nodes_per_element + 1
	int n_ints = count * (element_type_data[element_type].n_nodes + 1);
	int* element_data = (int*)malloc(n_ints * sizeof(int));
	if (element_data == NULL) return 1;


	/// -----------------
	/// PROCESS EACH LINE
	/// -----------------
	/// The data is stored in a array thats used later to fill the array

	for (int i = 0; i < n_ints; i++) {
		fscanf_s(file, "%d", &element_data[i]);
	}


	/// -----------------
	/// GET PHYSICAL FIELDS
	/// -----------------
	Physical_Fields_Types* field_types;
	int n_fields;
	if ( solver_config_get_fields(solver_struct, &field_types, &n_fields) == 1) return 1;

	/// -----------------
	/// FILL ELEMENTS ARRAY
	/// -----------------
	/// With the array that stores the file data,
	/// fill the previously created "elements" struct
	if ( elements_fill(elements, element_data, count, element_type, nodes, field_types, n_fields) == 1) return 1;
	free(element_data);
	free(field_types);
	return 0;
}


int file_boundaries_proprocesser(FILE* file, Boundaries* boundaries_struct, int n_boundaries) {
	// --------------------------------------
	// ITERATE THROUGH EACH OF THE BOUNDARIES
	// --------------------------------------
	for (int i = 0; i < n_boundaries; i++) {
		// ------------------------------
		// READ THE DATA OF THE BOUNDARY
		// ------------------------------

		int n_fields;
		// READ THE NUMBER OF FIELDS
		fscanf_s(file, "%d", &n_fields);


		int n_faces;
		// READ THE NUMBER OF FACES
		fscanf_s(file, "%d", &n_faces);


		// ------------------------------
		/// READ THE BC FOR EACH FIELD
		// ------------------------------

		// save the field types in an array
		Physical_Fields_Types* field_types = calloc(n_fields, sizeof(Physical_Fields_Types));
		if (field_types == NULL) return 1;
		// save bc_type in an array
		Boundary_Type* bc_type = calloc(n_fields, sizeof(Boundary_Type));
		if (bc_type == NULL) {
			free(field_types);
			return 1;
		}
		// save bc_type in an array
		float* bc_value = calloc(n_fields, sizeof(float));
		if (bc_value == NULL) {
			free(field_types);
			free(bc_type);
			return 1;
		}

		// Read the values and save in the arrays
		for (int j = 0; j < n_fields; j++) {

			// READ THE TYPE OF FIELD
			char field_type[256];
			fscanf_s(file, "%s", field_type, (unsigned)sizeof(field_type));

			if ( physical_field_type_from_string(&field_types[j], field_type) == 1 ) return 1;


			// READ THE TYPE OF BOUNDARY
			char type[256];
			fscanf_s(file, "%s", type, (unsigned)sizeof(type));

			if (strcmp(type, "DIRICHLET") == 0) {
				bc_type[j] = DIRICHLET;
			}
			else if (strcmp(type, "NEUMAN") == 0) {
				bc_type[j] = NEUMAN;
			}
			else {
				return 1;
			}


			// READ THE VALUE OF BOUNDARY
			fscanf_s(file, "%f", bc_value);


		}


		// ------------------------------
		/// READ THE IDs OF THE NODES THAT FORM EACH FACE
		// ------------------------------

		// Allocate the memory for the array of ids
		int** nodes_id_values = (int**)calloc(n_faces, sizeof(int*));
		if (nodes_id_values == NULL) return 1;

		// Save the number of ids per face in a array
		int* n_nodes_per_bc = (int*)calloc(n_faces, sizeof(int));
		if (nodes_id_values == NULL) {
			free(nodes_id_values);
			return 1;
		}

		// Read the values
		int response = read_numbers(file, n_faces, nodes_id_values, n_nodes_per_bc);
		if (response == 1) {
			// FREE VALUES
			for (int j = 0; j < n_faces; j++) {
				free(nodes_id_values[j]);
				nodes_id_values[j] = NULL;
			}
			free(nodes_id_values);
			nodes_id_values = NULL;
			free(n_nodes_per_bc);
			n_nodes_per_bc = NULL;
			return 1;
		}

		/// ----------------------------
		/// UPDATE THE BC FOR ALL FIELDS
		/// ----------------------------
		// Send a list of the Fields to update, the BC_type and value for each & the nodes affected
		int update_response = boundaries_update(boundaries_struct, field_types, bc_type, bc_value, n_fields,
			nodes_id_values, n_nodes_per_bc, n_faces);

		/// ----------
		// FREE VALUES
		/// ----------
		for (int j = 0; j < n_faces; j++) {
			free(nodes_id_values[j]);
			nodes_id_values[j] = NULL;
		}
		free(nodes_id_values);
		nodes_id_values = NULL;
		free(n_nodes_per_bc);
		n_nodes_per_bc = NULL;
		free(field_types);
		free(bc_type);
		free(bc_value);

		if (update_response == 1) return 1;

	}

	return 0;

}



int file_elements_initial_values(FILE* file, Elements* elements, int n_fields) {
	// --------------------------------------
	// ITERATE THROUGH EACH OF THE FIELDS
	// --------------------------------------
	for (int i = 0; i < n_fields; i++) {
		// -------------
		// READ THE DATA 
		// -------------


		// READ THE TYPE OF FIELD
		Physical_Fields_Types field_type;
		char field_type_char[256];
		fscanf_s(file, "%s", field_type_char, (unsigned)sizeof(field_type_char));

		if (physical_field_type_from_string(&field_type, field_type_char) == 1) return 1;

		// READ THE NUMBER OF ELEMENTS
		int n_elemenents;
		fscanf_s(file, "%d", &n_elemenents);



		/// -----------------------------
		/// RESERVE MEMORY FOR THE VALUES
		/// -----------------------------
		/// For "count" elements is: 2 {id, value}
		int n_floats = n_elemenents * (2);
		float* init_value_data = (float*)calloc(n_floats, sizeof(float));
		if (init_value_data == NULL) return 1;


		/// -----------------
		/// PROCESS EACH LINE
		/// -----------------
		/// Save the values in the array
		for (int j = 0; j < n_floats; j++) {
			fscanf_s(file, "%f", &init_value_data[j]);
		}


		/// ----------------------------------------
		/// APPLY THE INITIAL VALUE TO THE ELEMENTS
		/// ----------------------------------------
		/// With the array that stores the inital values,
		/// fill the previously created "elements" struct

		if (elements_init_conditions(elements, field_type, init_value_data, n_elemenents) == 1) {
			free(init_value_data);
			return 1;
		}

		free(init_value_data);

	}

	return 0;
}



int file_materials_proprocesser(FILE* file, Materials* materials, int count) {
	/// -----------------------------
	/// RESERVE MEMORY FOR THE ARRAY
	/// -----------------------------
	/// For "count" materials is: 5
	int n_floats = 5 * count;
	float* material_data = (float*)malloc(n_floats * sizeof(float));
	if (material_data == NULL) return 1;

	/// -----------------
	/// PROCESS EACH LINE
	/// -----------------
	/// The data is stored in a array thats used later

	for (int i = 0; i < n_floats; i++) {
		fscanf_s(file, "%f", &material_data[i]);
	}


	/// -----------------
	/// FILL MATERIALS 
	/// -----------------
	/// With the array that stores the file data,
	/// fill the previously created "materials" struct
	if (materials_fill(materials, material_data, count) == 1) {
		free(material_data);
		return 1;
	}

	free(material_data);
	return 0;

}





int file_solver_proprocesser(FILE* file, Solver_Config* solver_struct) {
	/// -----------------------------
	/// RESERVE MEMORY FOR THE ARRAY
	/// -----------------------------
	/// There are 4 values
	int n_floats = 4;
	float* solver_data = (float*)malloc(n_floats * sizeof(float));
	if (solver_data == NULL) return 1;


	/// -----------------
	/// PROCESS EACH LINE
	/// -----------------
	/// The data is stored in a array thats used later

	for (int i = 0; i < n_floats; i++) {
		fscanf_s(file, "%f", &solver_data[i]);
	}

	/// -----------------
	/// FILL SOLVER CONFIG
	/// -----------------
	if (solver_config_fill(solver_struct, solver_data) == 1) {
		free(solver_data);
		return 1;
	}
	free(solver_data);
	return 0;
}







int read_numbers(FILE* file, int n_lines, int* store_array[], int n_values[]) {
	// ------------
	// CHECK INPUTS
	// ------------
	if (file == NULL || n_lines <= 0 || store_array == NULL || n_values == NULL) return 1;


	// ------------
	// SKIP UNTIL THE BEGGINING OF THE NEXT LINE
	// ------------
	int c;
	while ((c = fgetc(file)) != '\n' && c != EOF);

	// ------------
	// ITERATE TRHOUGH EACH LINE 
	// ------------
	for (int i = 0; i < n_lines; i++) {
		// Allocate memory for this line values
		store_array[i] = calloc(N_MAX_NODES_PER_FACE, sizeof(int));
		if (store_array[i] == NULL) return 1;

		// READ THE LINE
		if (fgets(line, sizeof(line), file) != NULL) {

			char* ptr = line;
			char* end;
			int j = 0;

			// ADVANCE THOUGH THE LINE 
			while (*ptr != '\0' && *ptr != '\n') {

				long value = strtol(ptr, &end, 10);
				// CHECK FOR A NUMBER
				if (ptr == end) {
					ptr++;
					continue;
				}

				// STORE VALUE
				if (j >= N_MAX_NODES_PER_FACE) return 1;
				store_array[i][j] = (int)value;
				j++;
				ptr = end;
			}

			n_values[i] = j;
		}
		else return 1; 
	}
	return 0;
}