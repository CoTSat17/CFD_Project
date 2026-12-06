#include "pch.h"

#include "gtest/gtest.h"

extern "C" {
#include <file_reader.h>
#include <interface.h>
}



TEST(FileReader_Test, Init_test) {
	Nodes nodes;
	Elements elements;
	Materials materials_struct;
	Solver_Config solver_struct;
	Faces faces;
	Interfaces* interfaces;
	Boundaries* boundaries;

	int file_read_response = file_read(&nodes, &elements, &materials_struct, &solver_struct, &faces, &boundaries, &interfaces);




}