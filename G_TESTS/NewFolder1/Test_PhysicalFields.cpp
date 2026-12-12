#include <pch.h>

#include "gtest/gtest.h"
extern "C" {
#include <physical_fields.h>
}


TEST(PhysicalField_Test, PhysicalField_Test_Create) {
	Physical_Field field;
	
	int response = physical_field_create(&field, FIELD_DENSITY, 10.0);
	/// TEST
	EXPECT_EQ(response, 0);

	EXPECT_EQ(field.type, FIELD_DENSITY);
	EXPECT_EQ(field.value, 10.0);

}


TEST(PhysicalField_Test, PhysicalField_Test_Create_ErrorHandeling) {
	Physical_Field field;

	int response = physical_field_create(NULL, FIELD_DENSITY, 10.0);
	EXPECT_EQ(response, 1);

	response = physical_field_create(&field, N_FIELDS, 10.0);
	EXPECT_EQ(response, 1);

}


TEST(PhysicalField_Test, Physical_Field_Update_Value) {
	Physical_Field field;

	int response = physical_field_create(&field, FIELD_DENSITY, 10.0);
	EXPECT_EQ(response, 0);

	response = physical_field_update_value(&field, 99.0);
	EXPECT_EQ(response, 0);
	EXPECT_EQ(field.type, FIELD_DENSITY);
	EXPECT_EQ(field.value, 99.0);



}

TEST(PhysicalField_Test, Physical_Field_Update_Value_ErrorHandeling) {
	Physical_Field field;

	int response = physical_field_create(&field, FIELD_DENSITY, 10.0);
	EXPECT_EQ(response, 0);

	response = physical_field_update_value(NULL, 99.0);
	EXPECT_EQ(response, 1);




}

TEST(PhysicalField_Test, Physical_Fields_Create) {
	Physical_Fields* fields;
	Physical_Fields_Types field_types[] = { FIELD_VELOCITY_X, FIELD_VELOCITY_Y, FIELD_VELOCITY_Z };

	// TESTS
	int response = physical_fields_create(&fields, 3, field_types);
	EXPECT_EQ(response, 0);

	EXPECT_EQ((*fields).n_fields, 3);
	EXPECT_EQ(fields->physical_fields_array[0].type, FIELD_VELOCITY_X);
	EXPECT_EQ((*fields).physical_fields_array[1].type, FIELD_VELOCITY_Y);
	EXPECT_EQ((*fields).physical_fields_array[2].type, FIELD_VELOCITY_Z);
	



}



TEST(PhysicalField_Test, Physical_Fields_Create_ErrorHandling) {
	Physical_Fields* fields;
	Physical_Fields_Types field_types[] = { FIELD_VELOCITY_X, FIELD_VELOCITY_Y, FIELD_VELOCITY_Z };

	// TESTS
	int response = physical_fields_create(NULL, 3, field_types);
	EXPECT_EQ(response, 1);

	response = physical_fields_create(&fields, -5, field_types);
	EXPECT_EQ(response, 1);

	response = physical_fields_create(&fields, 3, NULL);
	EXPECT_EQ(response, 1);

	response = physical_fields_create(&fields, 4, field_types);
	EXPECT_EQ(response, 1);

	field_types[0] = N_FIELDS;
	response = physical_fields_create(&fields, 3, field_types);
	EXPECT_EQ(response, 1);
}




TEST(PhysicalField_Test, Physical_Fields_Get_Field) {
	Physical_Fields* fields;
	Physical_Fields_Types field_types[] = { FIELD_VELOCITY_X, FIELD_VELOCITY_Y, FIELD_VELOCITY_Z };

	int response = physical_fields_create(&fields, 3, field_types);
	EXPECT_EQ(response, 0);

	Physical_Field* found_field = physical_fields_get_field(fields, FIELD_VELOCITY_X);
	EXPECT_NE(found_field, nullptr);
	EXPECT_EQ(found_field->type, FIELD_VELOCITY_X);

}


TEST(PhysicalField_Test, Physical_Fields_Get_Field_ErrorHandeling) {
	Physical_Fields* fields;
	Physical_Fields_Types field_types[] = { FIELD_VELOCITY_X, FIELD_VELOCITY_Y, FIELD_VELOCITY_Z };

	int response = physical_fields_create(&fields, 3, field_types);
	EXPECT_EQ(response, 0);

	Physical_Field* found_field = physical_fields_get_field(NULL, FIELD_VELOCITY_X);
	EXPECT_EQ(found_field, nullptr);

	found_field = physical_fields_get_field(fields, N_FIELDS);
	EXPECT_EQ(found_field, nullptr);

	found_field = physical_fields_get_field(fields, FIELD_DENSITY);
	EXPECT_EQ(found_field, nullptr);

}





TEST(PhysicalField_Test, Physical_Fields_Update_Field) {
	Physical_Fields* fields;
	Physical_Fields_Types field_types[] = { FIELD_VELOCITY_X, FIELD_VELOCITY_Y, FIELD_VELOCITY_Z };

	int response = physical_fields_create(&fields, 3, field_types);
	EXPECT_EQ(response, 0);

	response = physical_fields_update_field(fields, FIELD_VELOCITY_X, 99.0);
	EXPECT_EQ(response, 0);
	EXPECT_EQ(fields->n_fields, 3);
	EXPECT_EQ(fields->physical_fields_array[0].value, 99.0);



}


TEST(PhysicalField_Test, Physical_Fields_Update_Field_ErrorHandeling) {
	Physical_Fields* fields;
	Physical_Fields_Types field_types[] = { FIELD_VELOCITY_X, FIELD_VELOCITY_Y, FIELD_VELOCITY_Z };

	int response = physical_fields_create(&fields, 3, field_types);
	EXPECT_EQ(response, 0);

	response = physical_fields_update_field(NULL, FIELD_VELOCITY_X, 99.0);
	EXPECT_EQ(response, 1);

	response = physical_fields_update_field(fields, N_FIELDS, 99.0);
	EXPECT_EQ(response, 1);

	response = physical_fields_update_field(fields, FIELD_DENSITY, 99.0);
	EXPECT_EQ(response, 1);

}



TEST(PhysicalField_Test, Physical_Fields_Update_Fields) {
	Physical_Fields* fields;
	Physical_Fields_Types field_types[] = { FIELD_VELOCITY_X, FIELD_VELOCITY_Y, FIELD_VELOCITY_Z };

	int response = physical_fields_create(&fields, 3, field_types);
	EXPECT_EQ(response, 0);


	// TEST
	double new_values[] = { 10.0, 20.0, 30.0 };
	response = physical_fields_update_fields(fields, field_types, new_values);
	EXPECT_EQ(response, 0);
	EXPECT_EQ(fields->physical_fields_array[0].value, 10.0);
	EXPECT_EQ(fields->physical_fields_array[1].value, 20.0);
	EXPECT_EQ(fields->physical_fields_array[2].value, 30.0);

}

TEST(PhysicalField_Test, Physical_Fields_Update_Fields_ErrorHandeling) {
	Physical_Fields* fields;
	Physical_Fields_Types field_types[] = { FIELD_VELOCITY_X, FIELD_VELOCITY_Y, FIELD_VELOCITY_Z };

	int response = physical_fields_create(&fields, 3, field_types);
	EXPECT_EQ(response, 0);


	// TEST
	double new_values[] = { 10.0, 20.0, 30.0 };
	response = physical_fields_update_fields(NULL, field_types, new_values);
	EXPECT_EQ(response, 1);

	response = physical_fields_update_fields(fields, NULL, new_values);
	EXPECT_EQ(response, 1);

	response = physical_fields_update_fields(fields, field_types, NULL);
	EXPECT_EQ(response, 1);



}