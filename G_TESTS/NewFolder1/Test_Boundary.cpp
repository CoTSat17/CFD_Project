#include "pch.h"

#include "gtest/gtest.h"

extern "C" {
#include <boundary_conditions.h>
#include <solver_config.h>
}

TEST(Boundary_Test, Boundary_Create) {
	float nodes_position[] = {	0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								0.0,	1.0,	0.0,
								1.0,	1.0,	0.0 };

	int node_index[] = { 1,	2,	4,	3 };

	Physical_Fields_Types field_types[] = {	FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Element* element = element_create(&nodes->nodes[0], ELEMENT_QUAD, 1, field_types, 2);
	EXPECT_NE(element, nullptr);

	Faces* faces = faces_create_from_element(element);
	EXPECT_NE(faces, nullptr);

	Boundary boundary;
	int boundary_response = boundary_create(&faces->face_array[0], &boundary, field_types, 2);
	EXPECT_EQ(boundary_response, 0);

	EXPECT_EQ(boundary.BC_type[0], NEUMAN);
	//EXPECT_EQ(boundary.element->id, 1);

	EXPECT_EQ(boundary.fixed_values->n_fields, 2);
	EXPECT_EQ(boundary.fixed_values->physical_fields_array[0].type, FIELD_TEMPERATURE);
	EXPECT_EQ(boundary.fixed_values->physical_fields_array[1].type, FIELD_VELOCITY_X);
	EXPECT_EQ(boundary.fixed_values->physical_fields_array[0].value, 0.0);
	EXPECT_EQ(boundary.fixed_values->physical_fields_array[1].value, 0.0);

	EXPECT_EQ(boundary.flux->physical_fields_array[0].value, 0.0);
	EXPECT_EQ(boundary.flux->physical_fields_array[1].value, 0.0);
	EXPECT_EQ(boundary.face->face_id, 1);
}

TEST(Boundary_Test, Boundary_Create_ErrorHandeling) {
	float nodes_position[] = {	0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								0.0,	1.0,	0.0,
								1.0,	1.0,	0.0 };

	int node_index[] = { 1,	2,	4,	3 };

	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Element* element = element_create(&nodes->nodes[0], ELEMENT_QUAD, 1, field_types, 2);
	EXPECT_NE(element, nullptr);

	Faces* faces = faces_create_from_element(element);
	EXPECT_NE(faces, nullptr);

	Boundary boundary;
	int boundary_response = boundary_create(NULL, &boundary, field_types, 2);
	EXPECT_EQ(boundary_response, 1);

	boundary_response = boundary_create(&faces->face_array[0], NULL, field_types, 2);
	EXPECT_EQ(boundary_response, 1);

	boundary_response = boundary_create(&faces->face_array[0], &boundary, NULL, 2);
	EXPECT_EQ(boundary_response, 1);

	boundary_response = boundary_create(&faces->face_array[0], &boundary, field_types, -2);
	EXPECT_EQ(boundary_response, 1);

	field_types[0] = N_FIELDS;
	boundary_response = boundary_create(&faces->face_array[0], &boundary, field_types, -2);
	EXPECT_EQ(boundary_response, 1);
	field_types[0] = FIELD_TEMPERATURE;


	faces->face_array[0].element = NULL;
	boundary_response = boundary_create(&faces->face_array[0], &boundary, field_types, 2);
	EXPECT_EQ(boundary_response, 1);
}




TEST(Boundary_Test, Boundary_Update) {
	float nodes_position[] = {	0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								0.0,	1.0,	0.0,
								1.0,	1.0,	0.0 };

	int node_index[] = { 1,	2,	4,	3 };
	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Element* element = element_create(&nodes->nodes[0], ELEMENT_QUAD, 1, field_types, 2);
	EXPECT_NE(element, nullptr);

	Faces* faces = faces_create_from_element(element);
	EXPECT_NE(faces, nullptr);

	Boundary boundary;
	int boundary_response = boundary_create(&faces->face_array[0], &boundary, field_types, 2);
	EXPECT_EQ(boundary_response, 0);

	// TEST
	int boundary_update_result = boundary_update(&boundary, field_types[0], DIRICHLET, 100.0);
	EXPECT_EQ(boundary_update_result, 0);
	EXPECT_EQ(boundary.BC_type[0], DIRICHLET);
	EXPECT_EQ(boundary.fixed_values->physical_fields_array[0].value, 100.0);
	EXPECT_EQ(boundary.fixed_values->physical_fields_array[1].value, 0.0);
}


TEST(Boundary_Test, Boundary_Update_ErrorHandeling) {
	float nodes_position[] = {	0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								0.0,	1.0,	0.0,
								1.0,	1.0,	0.0 };

	int node_index[] = { 1,	2,	4,	3 };

	float material_data[] = { 1.0, 1000.0, 2.0, 1.0, 2.0 };

	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Element* element = element_create(&nodes->nodes[0], ELEMENT_QUAD, 1, field_types, 2);
	EXPECT_NE(element, nullptr);



	Faces* faces = faces_create_from_element(element);
	EXPECT_NE(faces, nullptr);

	Boundary boundary;
	int boundary_response = boundary_create(&faces->face_array[0], &boundary, field_types, 2);

	// TESTS
	int boundary_update_result = boundary_update(NULL, field_types[0], NEUMAN, 100.0);
	EXPECT_EQ(boundary_update_result, 1);

	boundary_update_result = boundary_update(&boundary, N_FIELDS, NEUMAN, 100.0);
	EXPECT_EQ(boundary_update_result, 1);

	boundary_update_result = boundary_update(&boundary, field_types[0], N_BOUNDARIES, 100.0);
	EXPECT_EQ(boundary_update_result, 1);

	boundary_update_result = boundary_update(&boundary, FIELD_VELOCITY_Y, NEUMAN, 100.0);
	EXPECT_EQ(boundary_update_result, 1);

}



TEST(Boundary_Test, Boundary_Calculate_Flux) {
	float nodes_position[] = {	0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								0.0,	1.0,	0.0,
								1.0,	1.0,	0.0};

	int node_index[] = { 1,	2,	4,	3};
	float material_data[] = { 1.0, 1000.0, 2.0, 1.0, 2.0 };

	Materials materials_struct;
	materials_fill(&materials_struct, material_data, 1);

	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	Elements* elements = elements_create(node_index, sizeof(node_index) / sizeof(node_index[0]), ELEMENT_QUAD, nodes, field_types, 2);
	Faces* faces = faces_create_from_elements(elements);

	Interfaces* interfaces = NULL;
	Boundaries* boundaries = NULL;
	int clasify_response = faces_clasify(faces, &interfaces, &boundaries, field_types, 2);
	EXPECT_EQ(clasify_response, 0);


	// CHECK NUMBER OF BOUNDARIES
	EXPECT_EQ(boundaries->n_boundaries, 4);

	// STABLISH A DIRICHLET OF VALUE 100
	//resultant flux should be 200
	boundaries->boundary_array[0].BC_type[0] = DIRICHLET;
	boundaries->boundary_array[0].fixed_values->physical_fields_array[0].value = 100;
	int boundary_flux_response = boundary_calculate_flux(&boundaries->boundary_array[0], field_types[0], &materials_struct);
	EXPECT_EQ(boundary_flux_response, 0);
	EXPECT_EQ(boundaries->boundary_array[0].flux->physical_fields_array[0].value, -200);
	EXPECT_EQ(boundaries->boundary_array[0].flux->physical_fields_array[1].value, 0);

	// STABLISH A NEUMAN OF VALUE 100
	//resultant flux should be 100
	boundaries->boundary_array[1].BC_type[0] = NEUMAN;
	boundaries->boundary_array[1].fixed_values->physical_fields_array[0].value = 100;
	boundary_flux_response = boundary_calculate_flux(&boundaries->boundary_array[1], field_types[0], &materials_struct);
	EXPECT_EQ(boundary_flux_response, 0);
	EXPECT_EQ(boundaries->boundary_array[1].flux->physical_fields_array[0].value, -100);
	EXPECT_EQ(boundaries->boundary_array[1].flux->physical_fields_array[1].value, 0);

}


TEST(Boundary_Test, Boundary_Calculate_Flux_ErrorHandeling) {
	float nodes_position[] = { 0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								0.0,	1.0,	0.0,
								1.0,	1.0,	0.0 };

	int node_index[] = { 1,	2,	4,	3 };
	float material_data[] = { 1.0, 1000.0, 2.0, 1.0, 2.0 };

	Materials materials_struct;
	materials_fill(&materials_struct, material_data, 1);

	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	Elements* elements = elements_create(node_index, sizeof(node_index) / sizeof(node_index[0]), ELEMENT_QUAD, nodes, field_types, 2);
	Faces* faces = faces_create_from_elements(elements);

	Interfaces* interfaces = NULL;
	Boundaries* boundaries = NULL;
	int clasify_response = faces_clasify(faces, &interfaces, &boundaries, field_types, 2);
	EXPECT_EQ(clasify_response, 0);





	boundaries->boundary_array[0].BC_type[0] = DIRICHLET;
	int boundary_flux_response = boundary_calculate_flux(NULL, field_types[0], &materials_struct);
	EXPECT_EQ(boundary_flux_response, 1);

	boundary_flux_response = boundary_calculate_flux(&boundaries->boundary_array[1], N_FIELDS, &materials_struct);
	EXPECT_EQ(boundary_flux_response, 1);

	boundary_flux_response = boundary_calculate_flux(&boundaries->boundary_array[1], field_types[0], NULL);
	EXPECT_EQ(boundary_flux_response, 1);

	Element* del_element = boundaries->boundary_array[1].element;
	boundaries->boundary_array[1].BC_type[0] = DIRICHLET;
	boundaries->boundary_array[1].element = NULL;
	boundary_flux_response = boundary_calculate_flux(&boundaries->boundary_array[1], field_types[0], &materials_struct);
	EXPECT_EQ(boundary_flux_response, 1);


	boundaries->boundary_array[1].element = del_element;
	boundaries->boundary_array[1].face = NULL;
	boundary_flux_response = boundary_calculate_flux(&boundaries->boundary_array[1], field_types[0], &materials_struct);
	EXPECT_EQ(boundary_flux_response, 1);
}




TEST(Boundary_Test, Boundary_Update_Element_Value) {
	float nodes_position[] = {	0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								1.0,	1.0,	0.0,
								0.0,	1.0,	0.0 };

	int node_index[] = { 1,	2,	3,	4 };

	float material_data[] = { 1.0, 1000.0, 2.0, 1.0, 2.0 };
	float solver_data[] = { 1, 0.0, 1.0, 1.0 };
	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };



	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Elements* elements = elements_create(node_index, sizeof(node_index) / sizeof(node_index[0]), ELEMENT_QUAD, nodes, field_types, 2);
	EXPECT_NE(elements, nullptr);

	Faces* faces = faces_create_from_element(elements->elements[0]);
	EXPECT_NE(faces, nullptr);

	Materials materials_struct;
	materials_fill(&materials_struct, material_data, 1);

	Solver_Config solver_struct;
	solver_config_fill(&solver_struct, solver_data);

	Boundary boundary;
	int boundary_response = boundary_create(&faces->face_array[0], &boundary, field_types, 2);
	EXPECT_EQ(boundary_response, 0);

	int boundary_update_response = boundary_update(&boundary, FIELD_TEMPERATURE, DIRICHLET, 10.0);
	EXPECT_EQ(boundary_update_response, 0);

	boundary_calculate_flux(&boundary, FIELD_TEMPERATURE, &materials_struct);


	// DIRICHLET
	int response = boundary_update_element_value(&boundary, FIELD_TEMPERATURE, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 0);
	EXPECT_NEAR(elements->elements[0]->physical_fields->physical_fields_array[0].value, 0.01, 0.001);

	// NEUMAN
	boundary_update(&boundary, FIELD_TEMPERATURE, NEUMAN, 10.0);
	boundary_calculate_flux(&boundary, FIELD_TEMPERATURE, &materials_struct);
	response = boundary_update_element_value(&boundary, FIELD_TEMPERATURE, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 0);
	EXPECT_NEAR(elements->elements[0]->physical_fields->physical_fields_array[0].value, 0.015, 0.001);
}




TEST(Boundary_Test, Boundary_Update_Element_Value_ErrorHandeling) {
	float nodes_position[] = {	0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								1.0,	1.0,	0.0,
								0.0,	1.0,	0.0 };

	int node_index[] = { 1,	2,	3,	4 };

	float material_data[] = { 1.0, 1000.0, 2.0, 1.0, 2.0 };
	float solver_data[] = { 0.0, 1.0, 1.0 };

	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };


	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Elements* elements = elements_create(node_index, sizeof(node_index) / sizeof(node_index[0]), ELEMENT_QUAD, nodes, field_types, 2);
	EXPECT_NE(elements, nullptr);

	Faces* faces = faces_create_from_element(elements->elements[0]);
	EXPECT_NE(faces, nullptr);

	Materials materials_struct;
	materials_fill(&materials_struct, material_data, 1);

	Solver_Config solver_struct;
	solver_config_fill(&solver_struct, solver_data);

	Boundary boundary;
	int boundary_response = boundary_create(&faces->face_array[0], &boundary, field_types, 2);
	EXPECT_EQ(boundary_response, 0);

	int boundary_update_response = boundary_update(&boundary, FIELD_TEMPERATURE, DIRICHLET, 10.0);
	EXPECT_EQ(boundary_update_response, 0);

	boundary_calculate_flux(&boundary, FIELD_TEMPERATURE, &materials_struct);

	/// TEST
	int response = boundary_update_element_value(NULL, FIELD_TEMPERATURE, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);

	response = boundary_update_element_value(&boundary, N_FIELDS, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);

	response = boundary_update_element_value(&boundary, FIELD_VELOCITY_Z, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);

	response = boundary_update_element_value(&boundary, FIELD_TEMPERATURE, NULL, &solver_struct);
	EXPECT_EQ(response, 1);

	response = boundary_update_element_value(&boundary, FIELD_TEMPERATURE, &materials_struct, NULL);
	EXPECT_EQ(response, 1);

	solver_struct.dt = 0.0;
	response = boundary_update_element_value(&boundary, FIELD_TEMPERATURE, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);
	solver_struct.dt = 1.0;

	Element* element_del = boundary.element;
	boundary.element = NULL;
	response = boundary_update_element_value(&boundary, FIELD_TEMPERATURE, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);
	boundary.element = element_del;

	Face* face_del = boundary.face;
	boundary.face = NULL;
	response = boundary_update_element_value(&boundary, FIELD_TEMPERATURE, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);

	boundary.face = face_del;
	materials_struct.material_array[0]->density = 0.0;
	response = boundary_update_element_value(&boundary, FIELD_TEMPERATURE, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);
}






TEST(Boundary_Test, Boundaries_Update_Element_Values) {
	float nodes_data[] = {	1.0,	0.0,	0.0,	0.0,
							2.0,	1.0,	0.0,	0.0,
							3.0,	0.0,	1.0,	0.0,
							4.0,	1.0,	1.0,	0.0 };

	int elements_data[] = { 1,	1,	2,	4,	3 };

	float material_data[] = { 1.0, 1000.0, 2.0, 1.0, 2.0 };

	float solver_data[] = {1.0, 0.0, 1.0, 0.001 };
	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes nodes;
	nodes_fill(&nodes, nodes_data, 4);

	Elements elements;
	elements_fill(&elements, elements_data, 1, ELEMENT_QUAD, &nodes, field_types, 2);

	Materials materials_struct;
	materials_fill(&materials_struct, material_data, 1);

	Solver_Config solver_struct;
	solver_config_fill(&solver_struct, solver_data);



	Faces* faces = faces_create_from_elements(&elements);


	Interfaces* interfaces = NULL;
	Boundaries* boundaries = NULL;
	int faces_clasify_result = faces_clasify(faces, &interfaces, &boundaries, field_types, 2);
	EXPECT_EQ(faces_clasify_result, 0);


	// CHECK NUMBER OF BOUNDARIES
	EXPECT_EQ(boundaries->n_boundaries, 4);

	// STABLISH A DIRICHLET OF VALUE 100
	//resultant flux should be 200
	boundaries->boundary_array[0].BC_type[0] = DIRICHLET;
	boundaries->boundary_array[0].fixed_values->physical_fields_array[0].value = 100;
	// first update to the element should be 0.0001
	int response = boundaries_calculate_flux(boundaries, &materials_struct);
	EXPECT_EQ(response, 0);
	response = boundaries_update_element_values(boundaries, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 0);
	EXPECT_NEAR(elements.elements[0]->physical_fields->physical_fields_array[0].value, 0.0001, 1e-7);

	// second update to the element should be 0.00019999959
	response = boundaries_calculate_flux(boundaries, &materials_struct);
	EXPECT_EQ(response, 0);
	response = boundaries_update_element_values(boundaries, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 0);
	EXPECT_NEAR(elements.elements[0]->physical_fields->physical_fields_array[0].value, 0.00019999959, 1e-7);

	// STABLISH A NEUMAN OF VALUE 100
	//resultant flux should be 100
	boundaries->boundary_array[0].BC_type[0] = NEUMAN;
	boundaries->boundary_array[0].fixed_values->physical_fields_array[0].value = 100;
	// first update to the element should be 0.00024999959
	boundaries_calculate_flux(boundaries, &materials_struct);
	boundaries_update_element_values(boundaries, &materials_struct, &solver_struct);
	EXPECT_NEAR(elements.elements[0]->physical_fields->physical_fields_array[0].value, 0.00024999999, 1e-4);
	// second update to the element should be 0.00024999959
	boundaries_calculate_flux(boundaries, &materials_struct);
	boundaries_update_element_values(boundaries, &materials_struct, &solver_struct);
	EXPECT_NEAR(elements.elements[0]->physical_fields->physical_fields_array[0].value, 0.00029999999, 1e-4);
}




TEST(Boundary_Test, boundary_Find_By_Id) {
	float nodes_data[] = {	1.0,	0.0,	0.0,	0.0,
							2.0,	1.0,	0.0,	0.0,
							3.0,	0.0,	1.0,	0.0,
							4.0,	1.0,	1.0,	0.0 };

	int elements_data[] = { 1,	1,	2,	4,	3 };
	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes nodes;
	nodes_fill(&nodes, nodes_data, 4);

	Elements elements;
	elements_fill(&elements, elements_data, 1, ELEMENT_QUAD, &nodes, field_types, 2);

	Faces* faces = faces_create_from_elements(&elements);


	Interfaces* interfaces = NULL;
	Boundaries* boundaries = NULL;
	int faces_clasify_result = faces_clasify(faces, &interfaces, &boundaries, field_types, 2);
	EXPECT_EQ(faces_clasify_result, 0);


	// TESTS
	int nodes_ids[] = { 1, 2 };
	Boundary* found_boundary = boundary_find_by_id(boundaries, nodes_ids, 2);
	EXPECT_NE(found_boundary, nullptr);
	EXPECT_EQ(found_boundary->element->id, 1);
	EXPECT_EQ(found_boundary->face->nodes_id_sorted[0], 2);
	EXPECT_EQ(found_boundary->face->nodes_id_sorted[1], 1);
}




TEST(Boundary_Test, boundary_Find_By_Id_ErrorHandeling) {
	float nodes_data[] = {	1.0,	0.0,	0.0,	0.0,
							2.0,	1.0,	0.0,	0.0,
							3.0,	0.0,	1.0,	0.0,
							4.0,	1.0,	1.0,	0.0 };

	int elements_data[] = { 1,	1,	2,	4,	3 };

	Nodes nodes;
	nodes_fill(&nodes, nodes_data, 4);
	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Elements elements;
	elements_fill(&elements, elements_data, 1, ELEMENT_QUAD, &nodes, field_types, 2);

	Faces* faces = faces_create_from_elements(&elements);


	Interfaces* interfaces = NULL;
	Boundaries* boundaries = NULL;
	int faces_clasify_result = faces_clasify(faces, &interfaces, &boundaries, field_types, 2);
	EXPECT_EQ(faces_clasify_result, 0);


	// TESTS
	int nodes_ids[] = { 1, 2 };
	Boundary* found_boundary = boundary_find_by_id(NULL, nodes_ids, 2);
	EXPECT_EQ(found_boundary, nullptr);

	found_boundary = boundary_find_by_id(boundaries, NULL, -99);
	EXPECT_EQ(found_boundary, nullptr);

	int n_boundaries = boundaries->n_boundaries;
	boundaries->n_boundaries = -99;
	found_boundary = boundary_find_by_id(boundaries, nodes_ids, 2);
	EXPECT_EQ(found_boundary, nullptr);

	boundaries->n_boundaries = n_boundaries;
	Boundary* boundary_array = boundaries->boundary_array;
	boundaries->boundary_array = NULL;
	found_boundary = boundary_find_by_id(boundaries, nodes_ids, 2);
	EXPECT_EQ(found_boundary, nullptr);


	boundaries->boundary_array = boundary_array;
	nodes_ids[0] = 99;
	found_boundary = boundary_find_by_id(boundaries, nodes_ids, 2);
	EXPECT_EQ(found_boundary, nullptr);


	nodes_ids[0] = 1;
	boundaries->boundary_array[0].element = NULL;
	boundaries->boundary_array[1].element = NULL;
	boundaries->boundary_array[2].element = NULL;
	found_boundary = boundary_find_by_id(boundaries, nodes_ids, 2);
	EXPECT_EQ(found_boundary, nullptr);
}






TEST(Boundary_Test, Boundaries_Update) {

	// INIT
	float nodes_data[] = {	1.0,	0.0,	0.0,	0.0,
							2.0,	1.0,	0.0,	0.0,
							3.0,	0.0,	1.0,	0.0,
							4.0,	1.0,	1.0,	0.0 };

	int elements_data[] = { 1,	1,	2,	4,	3 };
	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes nodes;
	nodes_fill(&nodes, nodes_data, 4);

	Elements elements;
	elements_fill(&elements, elements_data, 1, ELEMENT_QUAD, &nodes, field_types, 2);

	Faces* faces = faces_create_from_elements(&elements);


	Interfaces* interfaces = NULL;
	Boundaries* boundaries = NULL;
	int faces_clasify_result = faces_clasify(faces, &interfaces, &boundaries, field_types, 2);
	EXPECT_EQ(faces_clasify_result, 0);


	// SETUP
	int nodes_1[] = {1, 2};
	int nodes_2[] = {1, 3};
	int* nodes_id[] = { nodes_1, nodes_2 };
	int n_nodes[] = {2 , 2};
	Boundary_Type bc_update[] = {DIRICHLET, NEUMAN};
	float values[] = { 99.0, 10.0 };

	// TESTS
	int response = boundaries_update(boundaries, field_types, bc_update, values, 2, nodes_id, n_nodes, 2);
	EXPECT_EQ(response, 0);

	EXPECT_EQ(boundaries->boundary_array[0].BC_type[0], DIRICHLET);
	EXPECT_EQ(boundaries->boundary_array[1].BC_type[0], DIRICHLET);
	EXPECT_EQ(boundaries->boundary_array[0].BC_type[1], NEUMAN);
	EXPECT_EQ(boundaries->boundary_array[1].BC_type[1], NEUMAN);
	EXPECT_EQ(boundaries->boundary_array[0].fixed_values->physical_fields_array[0].value, 99.0);
	EXPECT_EQ(boundaries->boundary_array[1].fixed_values->physical_fields_array[0].value, 99.0);
	EXPECT_EQ(boundaries->boundary_array[0].fixed_values->physical_fields_array[1].value, 10.0);
	EXPECT_EQ(boundaries->boundary_array[1].fixed_values->physical_fields_array[1].value, 10.0);


	Boundary_Type bc_update_2[] = { NEUMAN, DIRICHLET };
	float values_2[] = { 10.0, 99.0 };
	response = boundaries_update(boundaries, field_types, bc_update_2, values_2, 2, nodes_id, n_nodes, 2);
	EXPECT_EQ(response, 0);

	EXPECT_EQ(boundaries->boundary_array[0].BC_type[0], NEUMAN);
	EXPECT_EQ(boundaries->boundary_array[1].BC_type[0], NEUMAN);
	EXPECT_EQ(boundaries->boundary_array[0].BC_type[1], DIRICHLET);
	EXPECT_EQ(boundaries->boundary_array[1].BC_type[1], DIRICHLET);
	EXPECT_EQ(boundaries->boundary_array[0].fixed_values->physical_fields_array[0].value, 10.0);
	EXPECT_EQ(boundaries->boundary_array[1].fixed_values->physical_fields_array[0].value, 10.0);
	EXPECT_EQ(boundaries->boundary_array[0].fixed_values->physical_fields_array[1].value, 99.0);
	EXPECT_EQ(boundaries->boundary_array[1].fixed_values->physical_fields_array[1].value, 99.0);

}



TEST(Boundary_Test, Boundaries_Update_ErrorHandeling) {

	// INIT
	float nodes_data[] = {	1.0,	0.0,	0.0,	0.0,
							2.0,	1.0,	0.0,	0.0,
							3.0,	0.0,	1.0,	0.0,
							4.0,	1.0,	1.0,	0.0 };

	int elements_data[] = { 1,	1,	2,	4,	3 };
	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes nodes;
	nodes_fill(&nodes, nodes_data, 4);

	Elements elements;
	elements_fill(&elements, elements_data, 1, ELEMENT_QUAD, &nodes, field_types, 2);

	Faces* faces = faces_create_from_elements(&elements);


	Interfaces* interfaces = NULL;
	Boundaries* boundaries = NULL;
	int faces_clasify_result = faces_clasify(faces, &interfaces, &boundaries, field_types, 2);
	EXPECT_EQ(faces_clasify_result, 0);


	// SETUP
	int nodes_1[] = { 1, 2 };
	int nodes_2[] = { 1, 3 };
	int* nodes_id[] = { nodes_1, nodes_2 };
	int n_nodes[] = { 2 , 2 };
	Boundary_Type bc_update[] = { DIRICHLET, NEUMAN };
	float values[] = { 99.0, 10.0 };

	// TESTS
	int response = boundaries_update(NULL, field_types, bc_update, values, 2, nodes_id, n_nodes, 2);
	EXPECT_EQ(response, 1);

	response = boundaries_update(boundaries, NULL, bc_update, values, 2, nodes_id, n_nodes, 2);
	EXPECT_EQ(response, 1);

	response = boundaries_update(boundaries, field_types, NULL, NULL, 2, nodes_id, n_nodes, 2);
	EXPECT_EQ(response, 1);

	response = boundaries_update(boundaries, field_types, bc_update, values, -2, nodes_id, n_nodes, 2);
	EXPECT_EQ(response, 1);

	response = boundaries_update(boundaries, field_types, bc_update, values, 2, NULL, n_nodes, 2);
	EXPECT_EQ(response, 1);

	response = boundaries_update(boundaries, field_types, bc_update, values, 2, nodes_id, n_nodes, -2);
	EXPECT_EQ(response, 1);



}