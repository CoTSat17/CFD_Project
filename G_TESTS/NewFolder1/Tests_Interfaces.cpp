#include "pch.h"

#include "gtest/gtest.h"

extern "C" {
#include <interface.h>
#include <solver_config.h>
}

TEST(Interface_Test, Interface_Create) {
	float nodes_position[] = {	0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								0.0,	1.0,	0.0,
								1.0,	1.0,	0.0,
								2.0,	0.0,	0.0,
								2.0,	1.0,	0.0};

	int node_index[] = {	1,	2,	4,	3,
							2,	5,	6,	4};

	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Elements* elements = elements_create(node_index, 8,ELEMENT_QUAD, nodes, field_types, 2);
	EXPECT_NE(elements, nullptr);

	Faces* faces = faces_create_from_elements(elements);
	EXPECT_NE(faces, nullptr);

	Interface interface;
	int interface_response = interface_create(elements->elements[0], elements->elements[1], &faces->face_array[2], &interface, field_types, 2);
	EXPECT_EQ(interface_response, 0);


	// TESTS
	EXPECT_EQ(interface.flux->physical_fields_array[0].value, 0.0);
	EXPECT_EQ(interface.element_1->id, 1);
	EXPECT_EQ(interface.element_2->id, 2);
	EXPECT_EQ(interface.face->face_id, 3);
	 
}


TEST(Interface_Test, Interface_Create_ErrorHandeling) {
	float nodes_position[] = {	0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								0.0,	1.0,	0.0,
								1.0,	1.0,	0.0,
								2.0,	0.0,	0.0,
								2.0,	1.0,	0.0 };

	int node_index[] = { 1,	2,	4,	3,
							2,	5,	6,	4 };

	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Elements* elements = elements_create(node_index, 8, ELEMENT_QUAD, nodes, field_types, 2);
	EXPECT_NE(elements, nullptr);

	Faces* faces = faces_create_from_elements(elements);
	EXPECT_NE(faces, nullptr);



	// TESTS
	Interface interface;
	int interface_response = interface_create(NULL, elements->elements[1], &faces->face_array[2], &interface, field_types, 2);
	EXPECT_EQ(interface_response, 1);

	interface_response = interface_create(elements->elements[0], NULL, &faces->face_array[2], &interface, field_types, 2);
	EXPECT_EQ(interface_response, 1);

	interface_response = interface_create(elements->elements[0], elements->elements[1], NULL, &interface, field_types, 2);
	EXPECT_EQ(interface_response, 1);

	interface_response = interface_create(elements->elements[0], elements->elements[1], &faces->face_array[2], NULL, field_types, 2);
	EXPECT_EQ(interface_response, 1);


}



TEST(Interface_Test, Interface_Calculate_Flux) {
	float nodes_position[] = {	0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								0.0,	1.0,	0.0,
								1.0,	1.0,	0.0,
								2.0,	0.0,	0.0,
								2.0,	1.0,	0.0 };

	int node_index[] = { 1,	2,	4,	3,
							2,	5,	6,	4 };

	float material_data[] = { 1.0, 1000.0, 2.0, 1.0, 2.0 };


	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };


	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Elements* elements = elements_create(node_index, 8, ELEMENT_QUAD, nodes, field_types, 2);
	EXPECT_NE(elements, nullptr);

	Materials materials_struct;
	materials_fill(&materials_struct, material_data, 1);

	Faces* faces = faces_create_from_elements(elements);
	EXPECT_NE(faces, nullptr);

	Interface interface;
	int interface_response = interface_create(elements->elements[0], elements->elements[1], &faces->face_array[2], &interface, field_types, 2);
	EXPECT_EQ(interface_response, 0);


	// TESTS
	EXPECT_EQ(interface.flux->physical_fields_array[0].value, 0.0);

	elements->elements[0]->physical_fields[0].physical_fields_array[0].value = 10.0;
	int interface_calculate_flux_response = interface_calculate_flux(&interface, field_types[0], &materials_struct);
	EXPECT_EQ(interface_calculate_flux_response, 0);
	EXPECT_NEAR(interface.flux->physical_fields_array[0].value, 10.0, 0.001);

	elements->elements[1]->physical_fields[0].physical_fields_array[0].value = 20.0;
	interface_calculate_flux_response = interface_calculate_flux(&interface, field_types[0], &materials_struct);
	EXPECT_EQ(interface_calculate_flux_response, 0);
	EXPECT_NEAR(interface.flux->physical_fields_array[0].value, -10.0, 0.001);

}


TEST(Interface_Test, Interface_Calculate_Flux_ErrorHandeling) {
	float nodes_position[] = {	0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								0.0,	1.0,	0.0,
								1.0,	1.0,	0.0,
								2.0,	0.0,	0.0,
								2.0,	1.0,	0.0 };

	int node_index[] = {	1,	2,	4,	3,
							2,	5,	6,	4 };

	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	float material_data[] = { 1.0, 1000.0, 2.0, 1.0, 2.0 };

	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Elements* elements = elements_create(node_index, 8, ELEMENT_QUAD, nodes, field_types, 2);
	EXPECT_NE(elements, nullptr);

	Materials materials_struct;
	materials_fill(&materials_struct, material_data, 1);

	Faces* faces = faces_create_from_elements(elements);
	EXPECT_NE(faces, nullptr);

	Interface interface;
	int interface_response = interface_create(elements->elements[0], elements->elements[1], &faces->face_array[2], &interface, field_types, 2);
	EXPECT_EQ(interface_response, 0);


	// TESTS
	EXPECT_EQ(interface.flux->physical_fields_array[0].value, 0.0);
	EXPECT_EQ(interface.flux->physical_fields_array[0].type, FIELD_TEMPERATURE);
	EXPECT_EQ(interface.flux->physical_fields_array[1].value, 0.0);
	EXPECT_EQ(interface.flux->physical_fields_array[1].type, FIELD_VELOCITY_X);

	int response = interface_calculate_flux(NULL, interface.flux->physical_fields_array[0].type, &materials_struct);
	EXPECT_EQ(response, 1);

	response = interface_calculate_flux(&interface, N_FIELDS, &materials_struct);
	EXPECT_EQ(response, 1);

	response = interface_calculate_flux(&interface, interface.flux->physical_fields_array[0].type, NULL);
	EXPECT_EQ(response, 1);

	response = interface_calculate_flux(&interface, FIELD_VELOCITY_Y, &materials_struct);
	EXPECT_EQ(response, 1);


	Element* element_1 = interface.element_1;
	interface.element_1 = NULL;
	response = interface_calculate_flux(&interface, interface.flux->physical_fields_array[0].type, &materials_struct);
	EXPECT_EQ(response, 1);

	interface.element_1 = element_1;
	materials_struct.material_array[0]->id = 99;
	response = interface_calculate_flux(&interface, interface.flux->physical_fields_array[0].type, &materials_struct);
	EXPECT_EQ(response, 1);

}



TEST(Interface_Test, Interface_Update_Element_Value) {
	float nodes_position[] = {	0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								0.0,	1.0,	0.0,
								1.0,	1.0,	0.0,
								2.0,	0.0,	0.0,
								2.0,	1.0,	0.0 };

	int node_index[] = {	1,	2,	4,	3,
							2,	5,	6,	4 };

	float material_data[] = { 1.0, 1000.0, 2.0, 1.0, 2.0 };
	float solver_data[] = {1.0, 0.0, 1.0, 1.0 };

	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Elements* elements = elements_create(node_index, 8, ELEMENT_QUAD, nodes, field_types ,2);
	EXPECT_NE(elements, nullptr);

	Faces* faces = faces_create_from_elements(elements);
	EXPECT_NE(faces, nullptr);

	Materials materials_struct;
	int response = materials_fill(&materials_struct, material_data, 1);
	EXPECT_EQ(response, 0);

	Solver_Config solver_struct;
	response = solver_config_fill(&solver_struct, solver_data);
	EXPECT_EQ(response, 0);

	Interfaces* interfaces = NULL;
	Boundaries* boundaries = NULL;
	faces_clasify(faces, &interfaces, &boundaries, field_types, 2);

	EXPECT_EQ(interfaces->interface_array[0].flux->physical_fields_array[0].value, 0.0);

	elements->elements[0]->physical_fields->physical_fields_array[0].value = 10.0;
	int interface_calculate_flux_response = interface_calculate_flux(&interfaces->interface_array[0], FIELD_TEMPERATURE, &materials_struct);
	EXPECT_EQ(interface_calculate_flux_response, 0);
	EXPECT_NEAR(interfaces->interface_array[0].flux->physical_fields_array[0].value, -10.0, 0.001);
	EXPECT_NEAR(interfaces->interface_array[0].flux->physical_fields_array[1].value, 0.0, 0.001);


	response = interface_update_element_value(&interfaces->interface_array[0], FIELD_TEMPERATURE,
		&materials_struct, &solver_struct);
	EXPECT_EQ(response, 0);
	EXPECT_NEAR(elements->elements[0]->physical_fields->physical_fields_array[0].value, 9.995, 0.001);
	EXPECT_NEAR(elements->elements[1]->physical_fields->physical_fields_array[0].value, 0.005, 0.001);


}


TEST(Interface_Test, Interface_Update_Element_Value_ErrorHandeling) {
	float nodes_position[] = { 0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								0.0,	1.0,	0.0,
								1.0,	1.0,	0.0,
								2.0,	0.0,	0.0,
								2.0,	1.0,	0.0 };

	int node_index[] = { 1,	2,	4,	3,
							2,	5,	6,	4 };

	float material_data[] = { 1.0, 1000.0, 2.0, 1.0, 2.0 };
	float solver_data[] = { 0.0, 1.0, 1.0 };

	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Elements* elements = elements_create(node_index, 8, ELEMENT_QUAD, nodes, field_types, 2);
	EXPECT_NE(elements, nullptr);

	Faces* faces = faces_create_from_elements(elements);
	EXPECT_NE(faces, nullptr);

	Materials materials_struct;
	int response = materials_fill(&materials_struct, material_data, 1);
	EXPECT_EQ(response, 0);

	Solver_Config solver_struct;
	response = solver_config_fill(&solver_struct, solver_data);
	EXPECT_EQ(response, 0);

	Interfaces* interfaces = NULL;
	Boundaries* boundaries = NULL;
	faces_clasify(faces, &interfaces, &boundaries, field_types, 2);

	EXPECT_EQ(interfaces->interface_array[0].flux->physical_fields_array[0].value, 0.0);

	elements->elements[0]->physical_fields->physical_fields_array[0].value = 10.0;
	int interface_calculate_flux_response = interface_calculate_flux(&interfaces->interface_array[0], FIELD_TEMPERATURE, &materials_struct);
	EXPECT_EQ(interface_calculate_flux_response, 0);

	
	
	// TESTS

	response = interface_update_element_value(NULL, FIELD_TEMPERATURE,&materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);

	response = interface_update_element_value(&interfaces->interface_array[0], N_FIELDS, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);

	response = interface_update_element_value(&interfaces->interface_array[0], FIELD_TEMPERATURE, NULL, &solver_struct);
	EXPECT_EQ(response, 1);

	response = interface_update_element_value(&interfaces->interface_array[0], FIELD_TEMPERATURE, &materials_struct, NULL);
	EXPECT_EQ(response, 1);

	response = interface_update_element_value(&interfaces->interface_array[0], FIELD_VELOCITY_Y, &materials_struct, NULL);
	EXPECT_EQ(response, 1);

	Element* element_del = interfaces->interface_array[0].element_1;
	interfaces->interface_array[0].element_1 = NULL;
	response = interface_update_element_value(&interfaces->interface_array[0], FIELD_TEMPERATURE, &materials_struct, &solver_struct);
	EXPECT_EQ(response,1);

	interfaces->interface_array[0].element_1 = element_del;
	Face* face_del = interfaces->interface_array[0].face;
	interfaces->interface_array[0].face = NULL;
	response = interface_update_element_value(&interfaces->interface_array[0], FIELD_TEMPERATURE, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);

	interfaces->interface_array[0].face = face_del;
	materials_struct.material_array[0]->density = 0.0;
	response = interface_update_element_value(&interfaces->interface_array[0], FIELD_TEMPERATURE, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);

	interfaces->interface_array[0].face = face_del;
	materials_struct.material_array[0]->id = 99;
	response = interface_update_element_value(&interfaces->interface_array[0], FIELD_TEMPERATURE, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);
}








TEST(Interface_Test, Interfaces_Calculate_Flux) {
	float nodes_position[] = { 0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								0.0,	1.0,	0.0,
								1.0,	1.0,	0.0,
								2.0,	0.0,	0.0,
								2.0,	1.0,	0.0 };

	int node_index[] = { 1,	2,	4,	3,
							2,	5,	6,	4 };

	float material_data[] = { 1.0, 1000.0, 2.0, 1.0, 2.0 };
	float solver_data[] = { 0.0, 1.0, 1.0 };

	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Elements* elements = elements_create(node_index, 8, ELEMENT_QUAD, nodes, field_types, 2);
	EXPECT_NE(elements, nullptr);

	Faces* faces = faces_create_from_elements(elements);
	EXPECT_NE(faces, nullptr);

	Materials materials_struct;
	int response = materials_fill(&materials_struct, material_data, 1);
	EXPECT_EQ(response, 0);

	Solver_Config solver_struct;
	response = solver_config_fill(&solver_struct, solver_data);
	EXPECT_EQ(response, 0);

	Interfaces* interfaces = NULL;
	Boundaries* boundaries = NULL;
	faces_clasify(faces, &interfaces, &boundaries, field_types, 2);



	// TESTS
	EXPECT_EQ(interfaces->interface_array[0].flux->physical_fields_array[0].value, 0.0);
	EXPECT_EQ(interfaces->interface_array[0].flux->physical_fields_array[1].value, 0.0);
	EXPECT_EQ(interfaces->interface_array[0].flux->physical_fields_array[0].type, FIELD_TEMPERATURE);
	EXPECT_EQ(interfaces->interface_array[0].flux->physical_fields_array[1].type, FIELD_VELOCITY_X);


	elements->elements[0]->physical_fields[0].physical_fields_array[0].value = 10.0;
	response = interfaces_calculate_flux(interfaces, &materials_struct);
	EXPECT_EQ(response, 0);
	EXPECT_NEAR(interfaces->interface_array[0].flux->physical_fields_array[0].value, -10.0, 0.001);
	EXPECT_NEAR(interfaces->interface_array[0].flux->physical_fields_array[1].value, 0.0, 0.001);

	elements->elements[1]->physical_fields[0].physical_fields_array[0].value = 20.0;
	response = interfaces_calculate_flux(interfaces, &materials_struct);
	EXPECT_EQ(response, 0);
	EXPECT_NEAR(interfaces->interface_array[0].flux->physical_fields_array[0].value, 10.0, 0.001);
	EXPECT_NEAR(interfaces->interface_array[0].flux->physical_fields_array[1].value, 0.0, 0.001);


}


TEST(Interface_Test, Interfaces_Calculate_Flux_ErrorHandeling) {
	float nodes_position[] = { 0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								0.0,	1.0,	0.0,
								1.0,	1.0,	0.0,
								2.0,	0.0,	0.0,
								2.0,	1.0,	0.0 };

	int node_index[] = { 1,	2,	4,	3,
							2,	5,	6,	4 };

	float material_data[] = { 1.0, 1000.0, 2.0, 1.0, 2.0 };
	float solver_data[] = { 0.0, 1.0, 1.0 };

	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Elements* elements = elements_create(node_index, 8, ELEMENT_QUAD, nodes, field_types, 2);
	EXPECT_NE(elements, nullptr);

	Faces* faces = faces_create_from_elements(elements);
	EXPECT_NE(faces, nullptr);

	Materials materials_struct;
	int response = materials_fill(&materials_struct, material_data, 1);
	EXPECT_EQ(response, 0);

	Solver_Config solver_struct;
	response = solver_config_fill(&solver_struct, solver_data);
	EXPECT_EQ(response, 0);

	Interfaces* interfaces = NULL;
	Boundaries* boundaries = NULL;
	faces_clasify(faces, &interfaces, &boundaries, field_types, 2);

	EXPECT_EQ(interfaces->interface_array[0].flux->physical_fields_array[0].value, 0.0);




	// TESTS
	response = interfaces_calculate_flux(NULL, &materials_struct);
	EXPECT_EQ(response, 1);

	response = interfaces_calculate_flux(interfaces, NULL);
	EXPECT_EQ(response, 1);

	materials_struct.material_array[0]->id = 99;
	response = interfaces_calculate_flux(interfaces, &materials_struct);
	EXPECT_EQ(response, 1);

	materials_struct.material_array[0]->id = 1;
	interfaces->interface_array[0].element_1 = NULL;
	response = interfaces_calculate_flux(interfaces, &materials_struct);
	EXPECT_EQ(response, 1);
}



TEST(Interface_Test, Interfaces_Update_Element_Values) {
	float nodes_position[] = { 0.0,	0.0,	0.0,
								1.0,	0.0,	0.0,
								0.0,	1.0,	0.0,
								1.0,	1.0,	0.0,
								2.0,	0.0,	0.0,
								2.0,	1.0,	0.0 };

	int node_index[] = { 1,	2,	4,	3,
							2,	5,	6,	4 };

	float material_data[] = { 1.0, 1000.0, 2.0, 1.0, 2.0 };
	float solver_data[] = { 1.0, 0.0, 1.0, 1.0 };

	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Elements* elements = elements_create(node_index, 8, ELEMENT_QUAD, nodes, field_types, 2);
	EXPECT_NE(elements, nullptr);

	Faces* faces = faces_create_from_elements(elements);
	EXPECT_NE(faces, nullptr);

	Materials materials_struct;
	int response = materials_fill(&materials_struct, material_data, 1);
	EXPECT_EQ(response, 0);

	Solver_Config solver_struct;
	response = solver_config_fill(&solver_struct, solver_data);
	EXPECT_EQ(response, 0);

	Interfaces* interfaces = NULL;
	Boundaries* boundaries = NULL;
	faces_clasify(faces, &interfaces, &boundaries, field_types, 2);

	EXPECT_EQ(interfaces->interface_array[0].flux->physical_fields_array[0].value, 0.0);



	elements->elements[0]->physical_fields->physical_fields_array[0].value = 10.0;
	response = interfaces_calculate_flux(interfaces, &materials_struct);
	EXPECT_EQ(response, 0);
	EXPECT_NEAR(interfaces->interface_array[0].flux->physical_fields_array[0].value, -10.0, 0.001);
	EXPECT_NEAR(interfaces->interface_array[0].flux->physical_fields_array[1].value, 0.0, 0.001);


	response = interfaces_update_element_values(interfaces, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 0);
	EXPECT_NEAR(elements->elements[0]->physical_fields->physical_fields_array[0].value, 9.995, 0.001);
	EXPECT_NEAR(elements->elements[1]->physical_fields->physical_fields_array[0].value, 0.005, 0.001);
	EXPECT_NEAR(elements->elements[0]->physical_fields->physical_fields_array[1].value, 0.0, 0.001);
	EXPECT_NEAR(elements->elements[1]->physical_fields->physical_fields_array[1].value, 0.0, 0.001);

}




TEST(Interface_Test, Interfaces_Update_Element_Values_ErrorHandeling) {
	float nodes_position[] = { 0.0,	0.0,	0.0,
									1.0,	0.0,	0.0,
									0.0,	1.0,	0.0,
									1.0,	1.0,	0.0,
									2.0,	0.0,	0.0,
									2.0,	1.0,	0.0 };

	int node_index[] = { 1,	2,	4,	3,
							2,	5,	6,	4 };

	float material_data[] = { 1.0, 1000.0, 2.0, 1.0, 2.0 };
	float solver_data[] = { 0.0, 1.0, 1.0 };

	Physical_Fields_Types field_types[] = { FIELD_TEMPERATURE, FIELD_VELOCITY_X };

	Nodes* nodes = nodes_create(nodes_position, sizeof(nodes_position) / sizeof(nodes_position[0]));
	EXPECT_NE(nodes, nullptr);
	Elements* elements = elements_create(node_index, 8, ELEMENT_QUAD, nodes, field_types, 2);
	EXPECT_NE(elements, nullptr);

	Faces* faces = faces_create_from_elements(elements);
	EXPECT_NE(faces, nullptr);

	Materials materials_struct;
	int response = materials_fill(&materials_struct, material_data, 1);
	EXPECT_EQ(response, 0);

	Solver_Config solver_struct;
	response = solver_config_fill(&solver_struct, solver_data);
	EXPECT_EQ(response, 0);

	Interfaces* interfaces = NULL;
	Boundaries* boundaries = NULL;
	faces_clasify(faces, &interfaces, &boundaries, field_types, 2);

	EXPECT_EQ(interfaces->interface_array[0].flux->physical_fields_array[0].value, 0.0);


	elements->elements[0]->physical_fields->physical_fields_array[0].value = 10.0;
	int interfaces_calculate_flux_response = interfaces_calculate_flux(interfaces, &materials_struct);
	EXPECT_EQ(interfaces_calculate_flux_response, 0);



	// TESTS
	response = interfaces_update_element_values(NULL, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);

	response = interfaces_update_element_values(interfaces, NULL, &solver_struct);
	EXPECT_EQ(response, 1);

	response = interfaces_update_element_values(interfaces, &materials_struct, NULL);
	EXPECT_EQ(response, 1);

	solver_struct.dt = 0.0;
	response = interfaces_update_element_values(interfaces, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);
	solver_struct.dt = 1.0;

	Element* element = interfaces->interface_array[0].element_1;
	interfaces->interface_array[0].element_1 = NULL;
	response = interfaces_update_element_values(interfaces, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);
	interfaces->interface_array[0].element_1 = element;

	interfaces->n_interfaces = 0;
	response = interfaces_update_element_values(interfaces, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);
	interfaces->n_interfaces = 1;

	materials_struct.material_array[0]->id = 0;
	response = interfaces_update_element_values(interfaces, &materials_struct, &solver_struct);
	EXPECT_EQ(response, 1);
	materials_struct.material_array[0]->id = 1;

}