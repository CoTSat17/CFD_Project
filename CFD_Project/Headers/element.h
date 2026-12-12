#pragma once
#include <node.h>
#include <aux_math.h>
#include <physical_fields.h>

typedef struct Face Face;


typedef enum {
	ELEMENT_TRI,
	ELEMENT_QUAD,
	ELEMENT_HEXA,
	N_ELEMENTS

}Element_Types_Avialable;


#define MAX_NODES_PER_ELEM 8
#define MAX_FACES_PER_ELEM 6
#define MAX_NODES_PER_FACE 4

/// <summary>
/// Struct with info of each of the element types.
/// <para> Contains info like number of nodes or which elements form each face.</para>
/// </summary>
typedef struct Element_Type {
	int n_nodes;
	int n_faces;
	int face_nodes[MAX_FACES_PER_ELEM][MAX_NODES_PER_ELEM];
	int node_per_face;
	int dimmension;
	Element_Types_Avialable type;
}Element_Type;


extern Element_Type element_type_data[N_ELEMENTS];





typedef struct Element {
	Node** nodes;
	Physical_Fields* physical_fields;
	Element_Type*    element_type;
	int    id;
	float volume;
	int material_id;
}Element;

/// <summary>
/// Create a new element
/// 
/// <para> By default the material_id = 1</para>
/// </summary>
/// <param name="nodes">Array of pointer to the nodes that form the element</param>
/// <param name="element_type">Type of element: ELEMENT_TRI,ELEMENT_QUAD & ELEMENT_HEXA </param>
/// <param name="id">Element id</param>
/// <param name="physical_fields_types">Physical fields values that the element stores </param>
/// <param name="n_fields">Number of physical fields</param>
/// <returns>Element pointer: Pointer to the new element</returns>
Element* element_create(Node** nodes, Element_Types_Avialable element_type, int id, 
	Physical_Fields_Types physical_fields_types[], int n_fields);

/// <summary>
/// Frees the memory allocated to the element
/// </summary>
/// <param name="element">Element to desrtoy</param>
void element_destroy(Element** element);



/// <summary>
/// Calculates the distance between the center of 2 nodes
/// </summary>
/// <param name="element_1">First Element</param>
/// <param name="element_2">Second Element</param>
/// <returns>Float: Distance between the centers</returns>
float element_dist(Element* element_1, Element* element_2);

/// <summary>
/// Calculates distance between center of element and face
/// </summary>
/// <param name="element">element struct to be used</param>
/// <param name="face">face struct to be used</param>
/// <returns>Float: Distance</returns>
float element_dist_to_face(Element* element, Face* face);


/// <summary>
/// Calculates the position of the center of an element 
/// #TODO: For now it does a vertex average so it induces error at deformed elements
/// </summary>
/// <param name="element_1">Element to where the position is calculated</param>
/// <param name="center_point">Pointer to "point" that stores the center</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int element_center(Element* element_1, Point* center_point);



/// <summary>
/// Calculates the volume of a given element.
/// </summary>
/// <param name="element_struct">Pointer to the Element structure for which the volume is calculated.</param>
/// <returns>0: OK  ||  1: ERROR</returns>
int element_volume(Element* element_struct);




typedef struct Elements {
	Element** elements;
	int n_elements;
} Elements;

/// <summary>
/// Creates the elements defined by an array of indexes of nodes.
///      
/// Automatically gives a ID for each element
/// </summary>
/// <param name="nodes_index">Array of nodes ids that define which nodes form each element</param>
/// <param name="size_array">Number of values that are in the "nodes_index" array</param>
/// <param name="element_type">Type of element: ELEMENT_TRI,ELEMENT_QUAD & ELEMENT_HEXA </param>
/// <param name="nodes_list">Nodes list with the created nodes</param>
/// <param name="physical_fields_types">Physical fields values that the element stores </param>
/// <param name="n_fields">Number of physical fields</param>
/// <returns>Returns a "elements" struct with all the new elemnts and the quantity  || NULL: if error detected</returns>
Elements* elements_create(int* nodes_index, int size_array, Element_Types_Avialable element_type, Nodes* nodes_list,
	Physical_Fields_Types physical_fields_types[], int n_fields);



/// <summary>
/// From a already existing elements struct, its filled with the corresponding data
///      
/// Takes the ID from the input file
/// </summary>
/// <param name="elements_struct">Struct to be filled</param>
/// <param name="elements_data">Array with the structure: [ id, node_id_1, node_id_2, node_id_3, ...]</param>
/// <param name="n_elements">Number of values that are in the "nodes_index" array</param>
/// <param name="element_type">Type of element: ELEMENT_TRI,ELEMENT_QUAD & ELEMENT_HEXA </param>
/// <param name="nodes_list">Nodes struct that contains nodes info</param>
/// <param name="physical_fields_types">Physical fields values that the element stores </param>
/// <param name="n_fields">Number of physical fields</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int elements_fill(Elements* elements_struct,int* elements_data, int n_elements, Element_Types_Avialable element_type, 
	Nodes* nodes_list, Physical_Fields_Types physical_fields_types[], int n_fields);


/// <summary>
/// Updates the initial values of the elements
/// </summary>
/// <param name="elements_struct">Struct to be filled</param>
/// <param name="physical_fields_type">Physical field to update</param>
/// <param name="init_data">Array with the needed data: [element_id, value, ...] </param>
/// <param name="n_elements">Number of elements to update</param>
/// <returns> 0: OK  ||  1: ERROR </returns>
int elements_init_conditions(Elements* elements_struct, Physical_Fields_Types physical_fields_type,
	double init_data[], int n_elements);


/// <summary>
/// Destroys and frees the memory of all the "elements" struct and all the "element" in it
/// </summary>
/// <param name="elements_struct">Elements struct to be deleted</param>
void elements_destroy(Elements** elements_struct);


/// <summary>
/// Clears a elements struct
/// </summary>
/// <param name="elements_struct">elements_struct to be cleared</param>
void elements_clear(Elements* elements_struct);


/// <summary>
/// Searches the Elements structs for the element with the given id
/// </summary>
/// <param name="elements_struct">Elements Struct where the search will be performed</param>
/// <param name="id">Id to search</param>
/// <returns>Pointer to the element that has the indicated ID</returns>
Element* elements_search_id(Elements* elements_struct, int id);


/// <summary>
/// Calculates and updates the value of the given Elements structure.
/// </summary>
/// <param name="elements_struct">Pointer to the Elements structure whose value will be calculated.</param>
void elements_calc_volume(Elements* elements_struct);
