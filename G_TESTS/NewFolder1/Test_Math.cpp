
#include <pch.h>

#include "gtest/gtest.h"
extern "C" {
#include <aux_math.h>
}


TEST(Math_Test, Matrix_Create) {

	float values[] = {	1.0,	2.0,	3.0,
						2.0,	3.0,	1.0 };

	Matrix* matrix = matrix_create(values, 3, 2);

	//TESTS
	EXPECT_NE(matrix, nullptr);

	EXPECT_EQ(matrix->n_col, 3);
	EXPECT_EQ(matrix->n_row, 2);
	EXPECT_FLOAT_EQ(matrix->values[0], 1.0);
	EXPECT_FLOAT_EQ(matrix->values[1], 2.0);
}

TEST(Math_Test, Matrix_Create_ErrorHandeling) {

	float values[] = {	1.0,	2.0,	3.0,
						2.0,	3.0,	1.0 };

	//TESTS

	Matrix* matrix = matrix_create(NULL, 3, 2);
	EXPECT_EQ(matrix, nullptr);

	matrix = matrix_create(values, 0, 2);
	EXPECT_EQ(matrix, nullptr);

	matrix = matrix_create(values, 3, 0);
	EXPECT_EQ(matrix, nullptr);
}



TEST(Math_Test, Matrix_Product) {

	float values_1[] = {	1.0,	2.0,	3.0,
							2.0,	3.0,	1.0 };

	float values_2[] = {	1.0,	2.0,
							1.0,	2.0,
							4.0,	1.0};


	Matrix* matrix_1 = matrix_create(values_1, 3, 2);
	EXPECT_NE(matrix_1, nullptr);
	Matrix* matrix_2 = matrix_create(values_2, 2, 3);
	EXPECT_NE(matrix_2, nullptr);

	Matrix* matrix_3 = matrix_product(matrix_1, matrix_2);
	EXPECT_NE(matrix_3, nullptr);


	EXPECT_FLOAT_EQ(matrix_3->n_col, 2);
	EXPECT_FLOAT_EQ(matrix_3->n_row, 2);
	EXPECT_FLOAT_EQ(matrix_3->values[0], 15);
	EXPECT_FLOAT_EQ(matrix_3->values[1], 9);
	EXPECT_FLOAT_EQ(matrix_3->values[2], 9);
	EXPECT_FLOAT_EQ(matrix_3->values[3], 11);
}


TEST(Math_Test, Matrix_Product_ErrorHandeling) {

	float values_1[] = {	1.0,	2.0,	3.0,
							2.0,	3.0,	1.0 };

	float values_2[] = {	1.0,	2.0,
							1.0,	2.0,
							4.0,	1.0 };


	Matrix* matrix_1 = matrix_create(values_1, 3, 2);
	EXPECT_NE(matrix_1, nullptr);
	Matrix* matrix_2 = matrix_create(values_2, 2, 3);
	EXPECT_NE(matrix_2, nullptr);

	// TEST
	Matrix* matrix_3 = matrix_product(NULL, matrix_2);
	EXPECT_EQ(matrix_3, nullptr);

	matrix_3 = matrix_product(matrix_1, NULL);
	EXPECT_EQ(matrix_3, nullptr);

	matrix_1->n_col = 99;
	matrix_3 = matrix_product(matrix_1, matrix_2);
	EXPECT_EQ(matrix_3, nullptr);

}






TEST(Math_Test, Matrix_Transpose) {

	float values[] = { 1.0,	2.0,	3.0,
						2.0,	3.0,	1.0 };

	Matrix* matrix = matrix_create(values, 3, 2);


	Matrix* transposed_mat = matrix_transpose(matrix);

	EXPECT_EQ(transposed_mat->n_col, 2);
	EXPECT_EQ(transposed_mat->n_row, 3);
	EXPECT_FLOAT_EQ( matrix_value(transposed_mat, 0, 0), 1.0);
	EXPECT_FLOAT_EQ( matrix_value(transposed_mat, 0, 1), 2.0);
	EXPECT_FLOAT_EQ( matrix_value(transposed_mat, 2, 0), 3.0);
}



TEST(Math_Test, Matrix_Det3) {

	float values[] = {	1.0,	2.0,	3.0,
						2.0,	3.0,	1.0,
						2.0,	3.0,	1.0};


	Matrix* matrix = matrix_create(values, 3, 3);

	float det = 0;
	int det_response = matrix_det3(matrix, &det);
	EXPECT_EQ(det_response, 0);

	EXPECT_FLOAT_EQ(det, 0.0);




	float values_2[] = {
	1, 2, 3,
	0, 1, 4,
	5, 6, 0
	};

	Matrix* matrix_2 = matrix_create(values_2, 3, 3);

	ASSERT_NE(matrix_2, nullptr);

	det = 0;
	det_response = matrix_det3(matrix_2, &det);

	EXPECT_EQ(det_response, 0);
	EXPECT_FLOAT_EQ(det, 1.0);

	free(matrix);

}


TEST(Math_Test, Matrix_Det3_ErrorHandeling) {

	float values[] = {	1.0,	2.0,	3.0,
						2.0,	3.0,	1.0,
						2.0,	3.0,	1.0 };


	Matrix* matrix = matrix_create(values, 3, 3);

	float det = 0;

	// TESTS
	int det_response = matrix_det3(NULL, &det);
	EXPECT_EQ(det_response, 1);

	det_response = matrix_det3(matrix, NULL);
	EXPECT_EQ(det_response, 1);

	matrix->n_col = 99;
	det_response = matrix_det3(matrix, &det);
	EXPECT_EQ(det_response, 1);


}



TEST(Math_Test, Matrix_Det2) {

	float values[] = {	1.0,	2.0,	
						2.0,	3.0};


	Matrix* matrix = matrix_create(values, 2, 2);


	float det = 0;
	int det_response = matrix_det2(matrix, &det);
	EXPECT_EQ(det_response, 0);


	EXPECT_FLOAT_EQ(det, -1.0);
}


TEST(Math_Test, Matrix_Det2_ErrorHandeling) {

	float values[] = { 1.0,	2.0,
						2.0,	3.0 };


	Matrix* matrix = matrix_create(values, 2, 2);


	float det = 0;


	int det_response = matrix_det2(NULL, &det);
	EXPECT_EQ(det_response, 1);

	det_response = matrix_det2(matrix, NULL);
	EXPECT_EQ(det_response, 1);

	matrix->n_col = 99;
	det_response = matrix_det2(matrix, &det);
	EXPECT_EQ(det_response, 1);
}


TEST(Math_Test, Matrix_Det) {
	float values_3[] = { 1.0,	2.0,	3.0,
						2.0,	3.0,	1.0,
						2.0,	3.0,	1.0 };


	Matrix* matrix_3 = matrix_create(values_3, 3, 3);



	float values_2[] = { 1.0,	2.0,
						2.0,	3.0 };


	Matrix* matrix_2 = matrix_create(values_2, 2, 2);

	/// TESTS

	float det_3 = 0;
	int det_response_3 = matrix_det(matrix_3, &det_3);
	EXPECT_EQ(det_response_3, 0);
	EXPECT_EQ(det_3, 0);


	float det_2 = 0;
	int det_response_2 = matrix_det(matrix_2, &det_2);
	EXPECT_EQ(det_response_2, 0);
	EXPECT_FLOAT_EQ(det_2, -1.0);
}




TEST(Math_Test, Matrix_Det_ErrorHandeling) {
	float values_3[] = { 1.0,	2.0,	3.0,
						2.0,	3.0,	1.0,
						2.0,	3.0,	1.0 };


	Matrix* matrix_3 = matrix_create(values_3, 3, 3);



	float values_2[] = { 1.0,	2.0,
						2.0,	3.0 };


	Matrix* matrix_2 = matrix_create(values_2, 2, 2);

	/// TESTS

	float det_3 = 0;
	int det_response = matrix_det(NULL, &det_3);
	EXPECT_EQ(det_response, 1);

	det_response = matrix_det(matrix_3, NULL);
	EXPECT_EQ(det_response, 1);

	matrix_3->n_col = 99;
	det_response = matrix_det(matrix_3, &det_3);
	EXPECT_EQ(det_response, 1);

	float det_2 = 0;
	matrix_2->n_col = 99;
	det_response = matrix_det(matrix_2, &det_2);
	EXPECT_EQ(det_response, 1);

}





TEST(Math_Test, Calc_Volume) {

	// QUAD4

	float points_QUAD4[] = { 0.0, 0.0, 4.0, 0.0, 3.0, 2.0, 1.0, 2.0 };

	Matrix* points_matrix = matrix_create(points_QUAD4, 2, 4);

	float volume_QUAD4;
	int calc_volume_response = calc_volume(points_matrix, QUAD4, &volume_QUAD4);
	EXPECT_EQ(calc_volume_response, 0);


	EXPECT_FLOAT_EQ(volume_QUAD4, 6.0);
	free(points_matrix);


	// HEX8
	float points_HEX8[] = {  0,0,0,  1,0,0,  1,1,0,  0,1,0,
							 0,0,1,  1,0,1,  1,1,1,  0,1,1 };

	points_matrix = matrix_create(points_HEX8, 3, 8);

	float volume_HEX8;
	calc_volume_response = calc_volume(points_matrix, HEX8, &volume_HEX8);
	EXPECT_EQ(calc_volume_response, 0);



	EXPECT_FLOAT_EQ(volume_HEX8, 1.0);

	// TRI3
	float points_TRI3[] = { 0,0,  1,0,  0,1 };

	points_matrix = matrix_create(points_TRI3, 2, 3);

	float volume_TRI3;
	calc_volume_response = calc_volume(points_matrix, TRI3, &volume_TRI3);
	EXPECT_EQ(calc_volume_response, 0);



	EXPECT_FLOAT_EQ(volume_TRI3, 0.5);

	// TET4
	float points_TET4[] = {		0,0,0,		1,0,0,		0,1,0,		0,0,1};
	points_matrix = matrix_create(points_TET4, 3, 4);

	float volume_TET4;
	calc_volume_response = calc_volume(points_matrix, TET4, &volume_TET4);
	EXPECT_EQ(calc_volume_response, 0);
	
	EXPECT_FLOAT_EQ(volume_TET4, 0.16666667);
}





TEST(Math_Test, Calc_Volume_ErrorHandeling) {


	float points_QUAD4[] = { 0.0, 0.0, 4.0, 0.0, 3.0, 2.0, 1.0, 2.0 };

	Matrix* points_matrix = matrix_create(points_QUAD4, 2, 4);

	float volume_QUAD4;

	int calc_volume_response = calc_volume(NULL, QUAD4, &volume_QUAD4);
	EXPECT_EQ(calc_volume_response, 1);

	calc_volume_response = calc_volume(points_matrix, N_GAUSS_DATA_TYPES, &volume_QUAD4);
	EXPECT_EQ(calc_volume_response, 1);

	calc_volume_response = calc_volume(points_matrix, QUAD4, NULL);
	EXPECT_EQ(calc_volume_response, 1);


}






TEST(Math_Test, Calc_Area) {
	float points[] = {  0,0,0,  1,0,0,  1,1,0,  0,1,0};

	Matrix* points_matrix = matrix_create(points, 3, 4);



	float area;
	int calc_area_response = calc_area(points_matrix, HEX8, &area);
	EXPECT_EQ(calc_area_response, 0);

	EXPECT_FLOAT_EQ(area, 1.0);
}


TEST(Math_Test, Calc_Area_ErrorHandeling) {
	float points[] = { 0,0,0,  1,0,0,  1,1,0,  0,1,0 };

	Matrix* points_matrix = matrix_create(points, 3, 4);
	EXPECT_NE(points_matrix, nullptr);



	float area;
	int calc_area_response = calc_area(NULL, HEX8, &area);
	EXPECT_EQ(calc_area_response, 1);

	calc_area_response = calc_area(points_matrix, N_GAUSS_DATA_TYPES, &area);
	EXPECT_EQ(calc_area_response, 1);

	calc_area_response = calc_area(points_matrix, HEX8, NULL);
	EXPECT_EQ(calc_area_response, 1);


}