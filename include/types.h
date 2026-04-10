#ifndef TYPES_H_
#define TYPES_H_

#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>

/// @brief Opaque datatype for a list element
typedef struct s_dl_list_element dl_list_element_t;

/// @brief Opaque datatype for a doubly linked list
typedef struct s_dl_list dl_list_t;

/**
 * Create a new doubly linked list
 * @return List data structure
 */
dl_list_t* dlist_create(void);

/**
 * Free a doubly linked list and all contained data
 * @param list a doubly linked list to free with all its elements
 */
void dlist_free(dl_list_t* list);

/**
 * Adds a new element on to the end of the list.
 * @param list a doubly linked list
 * @param data the data for the new element
 */
void dlist_append(dl_list_t *list, void *data);

/**
 * Adds a new element on to the start of the list.
 * @param list a doubly linked list
 * @param data the data for the new element
 */
void dlist_prepend(dl_list_t *list, void *data);

/**
 * Inserts a new element into the list at the given position
 * @param list a doubly linked list
 * @param data the data for the new element
 * @param position the position to insert the element. If this is negative, or is larger than the number of elements in the list, the new element is added on to the end of the list.
 */
void dlist_insert(dl_list_t *list, void *data, int position);

/**
 * Inserts a node before sibling containing given data .
 * @param list a doubly linked list
 * @param sibling node to insert data before (maybe NULL to append the data to the list)
 * @param data data to put in the newly-inserted node
 */
void dlist_insert_before(dl_list_t *list, dl_list_element_t *sibling, void *data);

/**
 * Inserts a node after sibling containing given data .
 * @param list a doubly linked list
 * @param sibling node to insert data before  (maybe NULL to prepend the data to the list)
 * @param data data to put in the newly-inserted node
 */
void dlist_insert_after(dl_list_t *list, dl_list_element_t *sibling, void *data);

/**
 * Removes an element from the doubly linked list at the given position.
 * If the position is not valid the list remains unchanged and no element is deleted.
 * @param list a doubly linked list
 * @param position Position of the element to remove
 */
void dlist_remove(dl_list_t *list, int position);

/**
 * Removes all elements from a linked list
 * @param list a doubly linked list
 */
void dlist_remove_all(dl_list_t *list);

/**
 * Return the data stored at the list element at the given position
 * @param list a doubly linked list
 * @param position Position of the element to get data for
 * @return Data stored in the list element at the given position
 */
void* dlist_get(dl_list_t *list, int position);

/**
 * Return the list element at the given position
 * @param list a doubly linked list
 * @param position Position of the element to get. 
 * @return List element at the given position. If the position is not valid NULL is returned.
 */
dl_list_element_t* dlist_element_at(dl_list_t *list, int position);

/**
 * Return the data stored at the given list element
 * @param list a doubly linked list
 * @param element The element to get the data from
 * @return Data stored in the list element
 */
void* dlist_element_data(dl_list_t *list, dl_list_element_t* element);

/**
 * Return the successor element to the given one.
 * @param list a doubly linked list
 * @param element The element to get the successor for or NULL if this element is the last one in the list
 * @return successor or NULL
 */
dl_list_element_t* dlist_element_next(dl_list_t *list, dl_list_element_t* element);

/**
 * Return the predecessor element to the given one.
 * @param list a doubly linked list
 * @param element The element to get the predecessor for or NULL if this element is the first one in the list
 * @return predecessor or NULL
 */
dl_list_element_t* dlist_element_previous(dl_list_t *list, dl_list_element_t* element);

/**
 * Return the number of elements in the list
 * @param list a doubly linked list
 * @returns the number of elements in the list
 */
size_t dlist_length(const dl_list_t *list);

/**
 * Copies a doubly linked list.
 * @param list List to copy
 * @return the new list with the same data elements
 */
dl_list_t* dlist_copy(const dl_list_t *list);

/**
 * Reverses a doubly linked list.
 * @param list List to reverse
 */
void dlist_reverse(dl_list_t *list);

/**
 * Adds the second doubly linked list onto the end of the first doubly linked list. 
 * Note that the elements of the second list are not copied. They are used directly
 * and removed from the second list (which will therefore be empty after this function has been run)
 * @param list1 a doubly linked list
 * @param list2 the linked list to add to the end of the first list
 */
void dlist_concat(dl_list_t *list1, dl_list_t *list2);

/// Define the more readable type for compare-functions
/// Compare functions take two generic void pointers reflecting the data stored in list elements
typedef int (*compare_function_t)(void *, void *);

/**
 * Sort a doubly linked list using the provided compare function to establish an order between the stored data
 * The list is sorted in-place, so the order of list elements may change. 
 * @param list a doubly linked list to sort
 * @param cmp Compare function to call with element data (a, b) returning a number <1 if a is smaller than b, >1 if a is greater than b and 0 on equality
 */
void dlist_sort(dl_list_t *list, compare_function_t cmp);

/**
 * Insert the given data into a sorted doubly linked list
 * @param list a SORTED doubly linked list to sort
 * @param data Data to insert
 * @param cmp Compare function to call with element data (a, b) returning a number <1 if a is smaller than b, >1 if a is greater than b and 0 on equality
 */
void dlist_insert_sorted(dl_list_t *list, void *data, compare_function_t cmp);

/**
 * Find the given data element in the list and return its index
 * @param list a SORTED doubly linked list to sort
 * @param data Data to look for
 * @param cmp Compare function to call with element data (a, b) returning a number <1 if a is smaller than b, >1 if a is greater than b and 0 on equality
 * @return The index of the located data in the list or -1 if it was not found. If the list contains multiple data that compare equal with the given compare function
 */
int dlist_find_sorted(dl_list_t *list, void *data, compare_function_t cmp);

// Datentyp für eine Prioritätswarteschlange
struct s_pqueue;
typedef struct s_pqueue pqueue_t;

// Datentyp für die Priorität
typedef long priority_t;

/// @brief erzeugt eine neue Vorrangwarteschlange
/// @return Pointer zur neu erzeugten Warteschlange
pqueue_t * pqueue_create();

/// @brief gibt die Vorrangwarteschlange queue frei
/// @param queue Warteschlange, welche freigegeben werden soll
void pqueue_free(pqueue_t *queue);

/// @brief Fügt ein neues Element mit der angegebenen Priorität in die Warteschlange ein
/// @param queue Wartschlange in die eingefügt wird
/// @param data Daten zum einfügen
/// @param priority Priorität der Daten
void pqueue_insert(pqueue_t *queue, const void *data, priority_t priority);

/// @brief Die Funktion gibt den Zeiger auf die Daten auf das Element zurück, 
/// welches aktuell mit der geringsten Priorität in der Warteschlange enthalten ist. 
/// Dieses Element wird dabei auch aus der Warteschlange entfernt. 
/// Ist kein Element in der Warteschlange enthalten ist dies ein Fehler, welcher zum Absturz der Anwendung 
/// führen soll (Verwenden Sie hierfür die Funktion assert aus dem Header <assert.h>).
/// @param queue Wartschlange, aus welcher das kleinste Element abgerufen wird
/// @return Daten des elements mit der höchsten (kleinsten) Priorität
const void * pqueue_extract_min(pqueue_t *queue);

/// @brief Die Funktion gibt true zurück, wenn kein Element in der Warteschlange enthalten ist.
/// Befindet sich mind. ein Element in der Warteschlange wird false zurückgegeben.
/// @param queue Wartschlange, welche geprüft wird ob sie leer ist
/// @return true wenn mind. ein Element in der Warteschlange enthalten ist, sonst false
bool pqueue_empty(pqueue_t *queue);

/// @brief gibt die Anzahl Elemente in der Warteschlange zurück.
/// @param queue Wartschlange, deren Anzahl Elemente bestimmt werden soll
/// @return Anzahl Element in der Warteschlange
size_t pqueue_size(pqueue_t *queue);

/// @brief Die Funktion gibt den Zeiger auf die Daten auf das Element zurück, welches aktuell 
/// mit der geringsten Priorität in der Warteschlange enthalten ist. Das Element wird nicht entfernt. 
/// Ist die Warteschlange leer wird der NULL-Pointer zurückgegeben.
/// @param queue Wartschlange, aus welcher das kleinste Element abgerufen wird
/// @return Daten des elements mit der höchsten (kleinsten) Priorität oder NULL wenn die Warteschlange leer ist
const void * pqueue_peek(pqueue_t *queue);

#endif  // TYPES_H_
