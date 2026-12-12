#include <pch.h>

#include "gtest/gtest.h"
extern "C" {
#include <element.h>
#include <faces.h>
}














TEST(Element_Test, Element_Struct) {
	int n_nodes = 3;
	float test_value = 4.5;
	int id = 1;

	Node** nodes= (Node**)malloc(sizeof(Node*) * n_nodes);

	
	Node* node_1 = node_create(1, 2, 3, 0);
	Node* node_2 = node_create(1, 2, 3, 1);
	Node* node_3 = node_create(1, 2, 3, 2);
	nodes[0] = node_1;
	nodes[1] = node_2;
	nodes[2] = node_3;

	Element_Type element_type = element_type_data[ELEMENT_TRI];
	
	Physical_Field field = { .type = FIELD_DENSITY, .value = 1.0 };
	Physical_Fields fields = { .n_fields = 1, .physical_fields_array = field };


	Element element = { nodes, &fields, &element_type, id, 1.0, 1};

	for (int i = 0; i < n_nodes; i++) {
		EXPECT_EQ(element.nodes[i]->id, i);
	}
	EXPECT_EQ(element.element_type->n_nodes, n_nodes);
	EXPECT_EQ(element.element_type->n_faces, 3);
	EXPECT_EQ(element.physical_fields->n_fields, 1);
	EXPECT_EQ(element.physical_fields->physical_fields_array->type, FIELD_DENSITY);
	EXPECT_EQ(element.physical_fields->physical_fields_array->value, 1.0);
	EXPECT_EQ(element.id, id);
	EXPECT_EQ(element.volume, 1.0);
	EXPECT_EQ(element.material_id, 1);


	node_destroy(&node_1);
	node_destroy(&node_2);
	node_destroy(&node_3);
	free(nodes);
}



TEST(Element_Test, Element_Create) {
	int id = 1;

	float node_data[] = {	1.0,	0.0,	0.0,	0.0,
							2.0,	0.0,	1.0,	0.0,
							3.0,	1.0,	0.0,	0.0 };

	Nodes* nodes = (Nodes*)malloc(sizeof(Nodes));
	if (nodes == NULL) return;


	nodes_fill(nodes, node_data, 3);

	Physical_Fields_Types types[] = {FIELD_DENSITY, FIELD_PRESSURE};
	Element* element = element_create(nodes->nodes, ELEMENT_TRI, id, types, 2);
	EXPECT_NE(element, nullptr);


	/// -----
	/// TESTS 
	/// -----
	for (int i = 0; i < 3; i++) {
		EXPECT_EQ(element->nodes[i]->id, i+1);
	}

	EXPECT_EQ(element->element_type->n_nodes, 3);
	EXPECT_EQ(element->element_type->n_faces, 3);
	EXPECT_EQ(element->physical_fields->n_fields, 2);
	EXPECT_EQ(element->physical_fields->physical_fields_array[0].type, FIELD_DENSITY);
	EXPECT_EQ(element->physical_fields->physical_fields_array[0].value, 0.0);
	EXPECT_EQ(element->physical_fields->physical_fields_array[1].type, FIELD_PRESSURE);
	EXPECT_EQ(element->physical_fields->physical_fields_array[1].value, 0.0);
	EXPECT_EQ(element->volume, 0.5);
	EXPECT_EQ(element->id, id);

	element_destroy(&element);
	nodes_destroy(&nodes);
	EXPECT_EQ(element, nullptr);
	EXPECT_EQ(nodes, nullptr);


}





TEST(Element_Test, Element_Create_ErrorHandeling) {


	float node_data[] = {	1.0,	0.0,	0.0,	0.0,
							2.0,	0.0,	1.0,	0.0,
							3.0,	1.0,	0.0,	0.0 };

	Nodes* nodes = (Nodes*)malloc(sizeof(Nodes));
	if (nodes == NULL) return;

	Physical_Fields_Types types[] = { FIELD_DENSITY, FIELD_PRESSURE };
	nodes_fill(nodes, node_data, 3);

	Element* element = element_create(NULL, ELEMENT_TRI, 1, types, 2); 
	EXPECT_EQ(element, nullptr);

	element = element_create(nodes->nodes, N_ELEMENTS, 1, types, 2);
	EXPECT_EQ(element, nullptr);

	element = element_create(nodes->nodes, ELEMENT_TRI, -1, types, 2);
	EXPECT_EQ(element, nullptr);

	element = element_create(nodes->nodes, ELEMENT_TRI, 1, NULL, 2);
	EXPECT_EQ(element, nullptr);

	element = element_create(nodes->nodes, ELEMENT_TRI, 1, types, -2);
	EXPECT_EQ(element, nullptr);

	nodes->nodes[1] = NULL;
	Element* element_3 = element_create(nodes->nodes, ELEMENT_TRI, 1, types, 2);
	EXPECT_EQ(element, nullptr);




}

TEST(Element_Test, Element_Destroy) {
	int id = 1;

	float node_data[] = { 1.0,	0.0,	0.0,	0.0,
							2.0,	0.0,	1.0,	0.0,
							3.0,	1.0,	0.0,	0.0 };

	Nodes* nodes = (Nodes*)malloc(sizeof(Nodes));
	if (nodes == NULL) return;

	nodes_fill(nodes, node_data, 3);

	Physical_Fields_Types types[] = { FIELD_DENSITY, FIELD_PRESSURE };
	Element* element = element_create(nodes->nodes, ELEMENT_TRI, id, types, 2);
	EXPECT_NE(element, nullptr);


	element_destroy(&element);
	EXPECT_EQ(element, nullptr);

}







TEST(Element_Test, Element_Dist) {
	int n_nodes = 3;
	int id = 1;

	Node** nodes_1 = (Node**)malloc(sizeof(Node*) * n_nodes);
	Node** nodes_2 = (Node**)malloc(sizeof(Node*) * n_nodes);

	Node* node_1 = node_create(0, 0, 0, 0);
	Node* node_2 = node_create(1, 0, 0, 1);
	Node* node_3 = node_create(0, 1, 0, 2);
	Node* node_4 = node_create(0, 0, 1, 2);
	nodes_1[0] = node_1;
	nodes_1[1] = node_2;
	nodes_1[2] = node_3;

	nodes_2[0] = node_1;
	nodes_2[1] = node_2;
	nodes_2[2] = node_4;

	Physical_Fields_Types types[] = { FIELD_DENSITY, FIELD_PRESSURE };

	Element* element_1 = element_create(nodes_1, ELEMENT_TRI, 1, types, 2);
	Element* element_2 = element_create(nodes_2, ELEMENT_TRI, 2, types, 2);

	float dist = element_dist(element_1, element_2);
	
	EXPECT_NEAR(dist, 0.47114, 0.001);

}




TEST(Element_Test, Element_Center) {

	float node_data[] = {	1.0,	0.0,	0.0,	0.0,
							2.0,	0.0,	1.0,	0.0,
							3.0,	1.0,	0.0,	0.0 };

	Nodes* nodes = (Nodes*)malloc(sizeof(Nodes));
	if (nodes == NULL) return;

	nodes_fill(nodes, node_data, 3);


	Physical_Fields_Types types[] = { FIELD_DENSITY, FIELD_PRESSURE };

	Element* element = element_create(nodes->nodes, ELEMENT_TRI, 1, types, 2);
	EXPECT_NE(element, nullptr);

	Point center; 
	int function_answer = element_center(element, &center);


	// TEST
	EXPECT_EQ(function_answer, 0);

	EXPECT_NEAR(center.x, 0.3333, 0.001);
	EXPECT_NEAR(center.y, 0.3333, 0.001);
	EXPECT_FLOAT_EQ(center.z, 0.0);
	EXPECT_FLOAT_EQ(center.z, 0.0);


}


TEST(Element_Test, Element_Center_ErrorHandeling) {

	float node_data[] = {	1.0,	0.0,	0.0,	0.0,
							2.0,	0.0,	1.0,	0.0,
							3.0,	1.0,	0.0,	0.0 };

	Nodes* nodes = (Nodes*)malloc(sizeof(Nodes));
	if (nodes == NULL) return;

	nodes_fill(nodes, node_data, 3);
	Physical_Fields_Types types[] = { FIELD_DENSITY, FIELD_PRESSURE };

	Element* element = element_create(nodes->nodes, ELEMENT_TRI, 1, types, 2);
	EXPECT_NE(element, nullptr);

	Point center;
	int function_answer_1 = element_center(NULL, &center);
	int function_answer_2 = element_center(element, NULL);
	element->nodes[1] = NULL;
	int function_answer_3 = element_center(element, &center);


	// TEST
	EXPECT_EQ(function_answer_1, 1);
	EXPECT_EQ(function_answer_2, 1);
	EXPECT_EQ(function_answer_3, 1);



}





TEST(Element_Test, Elements_Create) {
	float positions[] = {	0.0,	0.0,	0.0,
							1.0,	0.0,	0.0,
							0.0,	1.0,	0.0,
							1.0,	1.0,	0.0 };

	int element_index[] = { 1,		2,		3,
							2,		3,		4 };


	Nodes* nodes = nodes_create(positions, 12);
	EXPECT_NE(nodes, nullptr);
	Physical_Fields_Types types[] = { FIELD_DENSITY, FIELD_PRESSURE };

	Elements* elements = elements_create(element_index, 6, ELEMENT_TRI, nodes, types, 2);
	EXPECT_NE(elements, nullptr);


	// Test size
	EXPECT_EQ(elements->n_elements, 2);

	// Test elements
	EXPECT_EQ(elements->elements[0]->id, 1);
	EXPECT_EQ(elements->elements[0]->nodes[1]->id, 2);
	EXPECT_EQ(elements->elements[0]->physical_fields->n_fields, 2);
	EXPECT_EQ(elements->elements[0]->physical_fields->physical_fields_array[0].type, FIELD_DENSITY);
	EXPECT_EQ(elements->elements[0]->physical_fields->physical_fields_array[1].type, FIELD_PRESSURE);
	EXPECT_EQ(elements->elements[0]->physical_fields->physical_fields_array[0].value, 0.0);
	EXPECT_EQ(elements->elements[0]->physical_fields->physical_fields_array[1].value, 0.0);


}



TEST(Element_Test, Elements_Create_ErrorHandeling) {
	float positions[] = {	0.0,	0.0,	0.0,
							1.0,	0.0,	0.0,
							0.0,	1.0,	0.0,
							1.0,	1.0,	0.0 };

	int element_index[] = { 1,		2,		3,
							2,		3,		4 };


	Nodes* nodes = nodes_create(positions, 12);
	EXPECT_NE(nodes, nullptr);

	Physical_Fields_Types types[] = { FIELD_DENSITY, FIELD_PRESSURE };

	Elements* elements = elements_create(NULL, 6, ELEMENT_TRI, nodes, types, 2);
	EXPECT_EQ(elements, nullptr);

	elements = elements_create(element_index, -6, ELEMENT_TRI, nodes, types, 2);
	EXPECT_EQ(elements, nullptr);

	elements = elements_create(element_index, -6, N_ELEMENTS, nodes, types, 2);
	EXPECT_EQ(elements, nullptr);

	elements = elements_create(element_index, 6, ELEMENT_TRI, NULL, types, 2);
	EXPECT_EQ(elements, nullptr);

	elements = elements_create(element_index, 6, ELEMENT_TRI, nodes, NULL, 2);
	EXPECT_EQ(elements, nullptr);

	elements = elements_create(element_index, 6, ELEMENT_TRI, nodes, NULL, -2);
	EXPECT_EQ(elements, nullptr);

}


TEST(Element_Test, Elements_Fill) {
	float nodes_data[] = {	1.0,	0.0,	0.0,	0.0,
							2.0,	1.0,	0.0,	0.0,
							3.0,	0.0,	1.0,	0.0,
							4.0,	1.0,	1.0,	0.0 };

	int elements_data[] = { 1,	1,	2,	3,
							2,	2,	3,	4 };

	Physical_Fields_Types types[] = { FIELD_DENSITY, FIELD_PRESSURE };

	Nodes* nodes = (Nodes*)malloc(sizeof(Nodes));
	nodes_fill(nodes, nodes_data, 4);
	EXPECT_NE(nodes, nullptr);

	Elements* elements = (Elements*)malloc(sizeof(Elements));

	elements_fill(elements, elements_data, 2, ELEMENT_TRI, nodes, types, 2);
	EXPECT_NE(elements, nullptr);


	// Test size
	EXPECT_EQ(elements->n_elements, 2);

	// Test elements
	EXPECT_EQ(elements->elements[0]->id, 1);
	EXPECT_EQ(elements->elements[0]->nodes[1]->id, 2);
	EXPECT_EQ(elements->elements[0]->physical_fields->n_fields, 2);
	EXPECT_EQ(elements->elements[0]->physical_fields->physical_fields_array[0].type, FIELD_DENSITY);
	EXPECT_EQ(elements->elements[0]->physical_fields->physical_fields_array[1].type, FIELD_PRESSURE);
	EXPECT_EQ(elements->elements[0]->physical_fields->physical_fields_array[0].value, 0.0);
	EXPECT_EQ(elements->elements[0]->physical_fields->physical_fields_array[1].value, 0.0);


}


TEST(Element_Test, Elements_Fill_ErrorHandeling) {
	float nodes_data[] = {	1.0,	0.0,	0.0,	0.0,
							2.0,	1.0,	0.0,	0.0,
							3.0,	0.0,	1.0,	0.0,
							4.0,	1.0,	1.0,	0.0 };

	int elements_data[] = { 1,	1,	2,	3,
							2,	2,	3,	4 };

	Physical_Fields_Types types[] = { FIELD_DENSITY, FIELD_PRESSURE };

	Nodes* nodes = (Nodes*)malloc(sizeof(Nodes));
	nodes_fill(nodes, nodes_data, 4);

	Elements* elements = (Elements*)malloc(sizeof(Elements));

	int function_return = elements_fill(NULL, elements_data, 2, ELEMENT_TRI, nodes, types, 2);
	EXPECT_EQ(function_return, 1);

	function_return = elements_fill(elements, NULL, 2, ELEMENT_TRI, nodes, types, 2);
	EXPECT_EQ(function_return, 1);

	function_return = elements_fill(elements, elements_data, -2, ELEMENT_TRI, nodes, types, 2);
	EXPECT_EQ(function_return, 1);

	function_return = elements_fill(elements, elements_data, 2, N_ELEMENTS, nodes, types, 2);
	EXPECT_EQ(function_return, 1);

	function_return = elements_fill(elements, elements_data, 2, ELEMENT_TRI, NULL, types, 2);
	EXPECT_EQ(function_return, 1);

	function_return = elements_fill(elements, elements_data, 2, ELEMENT_TRI, nodes, NULL, 2);
	EXPECT_EQ(function_return, 1);

	function_return = elements_fill(elements, elements_data, 2, ELEMENT_TRI, nodes, types, -2);
	EXPECT_EQ(function_return, 1);

	int elements_data_2[] = { 1,	1,	2,	3,
							2,	2,	3,	88 };

	function_return = elements_fill(elements, elements_data_2, 2, ELEMENT_TRI, nodes, types, 2);
	EXPECT_EQ(function_return, 1);
	EXPECT_EQ(elements->n_elements, 0);
	EXPECT_EQ(elements->elements, nullptr);
}


TEST(Element_Test, Element_dist_To_Face) {
	float nodes_data[] = {	1.0,	0.0,	0.0,	0.0,
							2.0,	1.0,	0.0,	0.0,
							3.0,	0.0,	1.0,	0.0,
							4.0,	1.0,	1.0,	0.0 };

	int elements_data[] = { 1,	1,	2,	3,
							2,	2,	3,	4 };
	Physical_Fields_Types types[] = { FIELD_DENSITY, FIELD_PRESSURE };


	Nodes* nodes = (Nodes*)malloc(sizeof(Nodes));
	nodes_fill(nodes, nodes_data, 4);
	EXPECT_NE(nodes, nullptr);

	Elements* elements = (Elements*)malloc(sizeof(Elements));

	elements_fill(elements, elements_data, 2, ELEMENT_TRI, nodes, types, 2);
	EXPECT_NE(elements, nullptr);

	Faces* faces = faces_create_from_elements(elements);



	float distance = element_dist_to_face(elements->elements[0], &faces->face_array[0]);
	EXPECT_FLOAT_EQ(distance, 0.372678);

	distance = element_dist_to_face(elements->elements[0], &faces->face_array[1]);
	EXPECT_FLOAT_EQ(distance, 0.23570225);



}





TEST(Element_Test, Elements_Search_Id) {
	float nodes_data[] = {	1.0,	0.0,	0.0,	0.0,
							2.0,	1.0,	0.0,	0.0,
							3.0,	0.0,	1.0,	0.0,
							4.0,	1.0,	1.0,	0.0 };

	int elements_data[] = { 1,	1,	2,	3,
							2,	2,	3,	4 };
	Physical_Fields_Types types[] = { FIELD_DENSITY, FIELD_PRESSURE };


	Nodes* nodes = (Nodes*)malloc(sizeof(Nodes));
	nodes_fill(nodes, nodes_data, 4);

	Elements* elements = (Elements*)malloc(sizeof(Elements));
	elements_fill(elements, elements_data, 2, ELEMENT_TRI, nodes, types, 2);

	// CHECK FOR ID=1
	Element* searched_element = elements_search_id(elements, 1);
	EXPECT_EQ(searched_element->id, 1);

	// CHECK FOR ID=2
	searched_element = elements_search_id(elements, 2);
	EXPECT_EQ(searched_element->id, 2);

}





TEST(Element_Test, Elements_Init_Conditions) {
	float nodes_data[] = {	1.0,	0.0,	0.0,	0.0,
							2.0,	1.0,	0.0,	0.0,
							3.0,	0.0,	1.0,	0.0,
							4.0,	1.0,	1.0,	0.0 };

	int elements_data[] = { 1,	1,	2,	3,
							2,	2,	3,	4 };


	double init_values[] = {	1,	0.0,
								2,	10.0 };

	Physical_Fields_Types types[] = { FIELD_DENSITY, FIELD_PRESSURE };


	Nodes* nodes = (Nodes*)malloc(sizeof(Nodes));
	int response = nodes_fill(nodes, nodes_data, 4);
	EXPECT_EQ(response, 0);

	Elements* elements = (Elements*)malloc(sizeof(Elements));
	response = elements_fill(elements, elements_data, 2, ELEMENT_TRI, nodes, types, 2);
	EXPECT_EQ(response, 0);


	response = elements_init_conditions(elements, FIELD_DENSITY, init_values, 2);
	EXPECT_EQ(response, 0);




	// TEST INITIAL VALUES
	EXPECT_FLOAT_EQ(elements->elements[0]->physical_fields->physical_fields_array[0].value, 0.0);
	EXPECT_FLOAT_EQ(elements->elements[1]->physical_fields->physical_fields_array[0].value, 10.0);


}



TEST(Element_Test, Elements_Cacl_Volume) {
	float nodes_data[] = {  1.0,	0.0,	0.0,	0.0,
							2.0,	1.0,	0.0,	0.0,
							3.0,	0.0,	1.0,	0.0,
							4.0,	1.0,	2.0,	0.0 };

	int elements_data[] = { 1,	1,	2,	3,
							2,	2,	3,	4 };


	Physical_Fields_Types types[] = { FIELD_DENSITY, FIELD_PRESSURE };


	Nodes* nodes = (Nodes*)malloc(sizeof(Nodes));
	nodes_fill(nodes, nodes_data, 4);

	Elements* elements = (Elements*)malloc(sizeof(Elements));
	elements_fill(elements, elements_data, 2, ELEMENT_TRI, nodes, types, 2);


	elements_calc_volume(elements);

	

	// TEST Volumes
	EXPECT_FLOAT_EQ(elements->elements[0]->volume, 0.5);
	EXPECT_FLOAT_EQ(elements->elements[1]->volume, 1.0);

}
