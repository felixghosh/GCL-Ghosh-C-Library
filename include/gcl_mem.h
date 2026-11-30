/*
gcl_mem.h contains checked version of the regular memory allocation functions 
that keep a reference counter of allocations and frees.
Define GCL_DEBUG and use the checked functions throughout your code and run 
check_allocations() at the end to ensure the number of allocations matches the number of frees.
If GCL_DEBUG is not defined, the checked_* functions just map to the regular
memory allocation functions, so the /tiny) overhead dissapears.
*/

#ifndef MEM_H
#define MEM_H

#include <stddef.h>
#include <stdlib.h>

#ifdef GCL_DEBUG
    #define checked_malloc(size)        (internal_checked_malloc ((size), __LINE__, __FILE__))
    #define checked_realloc(ptr, size)  (internal_checked_realloc((ptr), (size), __LINE__, __FILE__))
    #define checked_calloc(nmemb, size) (internal_checked_calloc ((nmemb), (size), __LINE__, __FILE__))
    #define checked_free(ptr)           (internal_checked_free   ((void**)(&ptr), __LINE__, __FILE__))
#else
    #define checked_malloc(size)        (malloc                  ((size)))
    #define checked_realloc(ptr, size)  (realloc                 ((ptr), (size)))
    #define checked_calloc(nmemb, size) (calloc                  ((nmemb), (size)))
    #define checked_free(ptr)           (free                    ((void**)(&ptr)))
#endif



void *internal_checked_malloc (size_t size, int line, const char *file);
void *internal_checked_calloc (size_t nmemb, size_t size, int line, const char *file);
void *internal_checked_realloc(void *ptr, size_t size, int line, const char *file);
void  internal_checked_free   (void **ptr, int line, const char *file);
void  check_allocations();


#endif