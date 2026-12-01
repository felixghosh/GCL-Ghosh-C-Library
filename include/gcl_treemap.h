/**
 * @file
 * @brief A type generic tree map implementation in C.
 */

#ifndef TREE_MAP_H
#define TREE_MAP_H

#include <stdbool.h>
#include <string.h>

/**
 * @brief Tree map node.
 */
typedef struct tree_map tree_map_t;

/** 
 * @brief Allocates and initializes a new tree map.
 * 
 * The map does not take ownership of and allocate storage for the key value pair data.
 * The map is initialized with the key value pair parameters, and the comparison function is stored to traverse the tree.
 * If the cmp function pointer is NULL, a default comparison function will be used.
 * This function casts the keys as char pointers and compares their values.
 * 
 * The tree_map can later be freed using free_tree_map()
 * 
 * @param key   Pointer to the initial key. Can be NULL.
 * @param value Pointer to the initial value. Can be NULL.
 * @param cmp   Pointer to comparison function used to traverse the tree. Can be NULL, in which case the default comparison function will be used.
 * 
 * @return Pointer to the new tree_map struct.
 * @see free_tree_map()
*/
tree_map_t* new_tree_map(void* key, void* value, int (*cmp)(void*, void*));

/** 
 * @brief Frees an allocated tree map.
 * 
 * This will free all the nodes in the tree map, but not the data contained within each node.
 * 
 * @param map   Pointer to map to be freed. Can NOT be NULL.
 * @see new_tree_map()
*/
void free_tree_map(tree_map_t* map);

/**
 * @brief Inserts a value at the specified key.
 * 
 * If the key already exists in the map, the existing value is updated.
 * 
 * @param map   Pointer to map to insert key/value pair into. can NOT be NULL.
 * @param key   Pointer to key for to insert value at. Can NOT be NULL.
 * @param value Pointer to the initial value. Can be NULL.
 * @see remove_tree_map()
 */
void insert_tree_map(tree_map_t* map, void* key, void* value);

/**
 * @brief Removes a key/value pair from the map
 * 
 * If the key does not exist in the map, the function does nothing.
 * 
 * @param map   Pointer to map to remove key/value pair from.
 * @param key   Pointer to key for to remove from the map. Can NOT be NULL.
 * @see insert_tree_map()
 */
void remove_tree_map(tree_map_t* map, void* key);

/**
 * @brief Checks if the map contains a specific Key
 * 
 * If the key does not exist in the map, the function does nothing.
 * 
 * @param map   Pointer to map that will be inspected. Can NOT be NULL.
 * @param key   Pointer to key that is checked against the map. Can NOT be NULL.
 * @returns true if the map contains the supplied key, else false.
 * @see insert_tree_map()
 * @see remove_tree_map()
 */
bool contains_tree_map(tree_map_t* map, void* key);

/**
 * @brief Prints contents of tree map
 * 
 * This will be done in a list sort of format.
 * 
 * @param map   Pointer to map that will be printed. Can NOT be NULL.
 * @param format   Formatting string applied to the key and entry. Must contain TWO formatting identifiers. Can NOT be NULL.
 * @see print_structure_tree_map()
 */
void print_tree_map(tree_map_t* map, const char* format);

/**
 * @brief Prints contents and structure of tree map
 * 
 * This will try to visualize how the nodes fit together.
 * 
 * @param map   Pointer to map that will be printed. Can NOT be NULL.
 * @param format   Formatting string applied to the key and entry. Must contain TWO formatting identifiers. Can NOT be NULL.
 * @see print_tree_map()
 */
void print_structure_tree_map(tree_map_t* map, const char* format);

/**
 * @brief Gets the value associated with a key in the map.
 * 
 * @param map   Pointer to map to fetch from.. Can NOT be NULL.
 * @param key   Pointer to key that is checked against the map. Can NOT be NULL.
 * @returns Pointer to value of the key if it is contained in the map, or NULL otherwise.
 */
void* get_tree_map(tree_map_t* map, void* key);

#endif