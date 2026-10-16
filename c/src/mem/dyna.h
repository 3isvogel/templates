/********************************************
 *                                          *
 *  ~~Heavily inspired by~~ Stolen from "da"*
 *  from https://github.com/tsoding/nob.h   *
 *                                          *
 ********************************************/

#pragma once

#include <stdlib.h>
#include <string.h>
#include <utils/utils.h>

#define da_def(name, Type)\
    /* Defines dynamic array typed structure */\
\
typedef struct {\
    Type *data;\
    unsigned int size, capacity;\
    const unsigned int _size;\
} (name);

#define da_cast(da, DaType)\
    /* Cast dynamic array typed structure */\
\
(*((DaType*)(&(da))))

#define da_address(da, index)\
    /* Returns address of the element */\
\
((void *)(((char*)(da)->data) + ((index) * (da)->_size)))

#define da_element(da, index, Type)\
    /* Returns the element */\
\
((Type*)(da)->data)[index]

// Define generic "void" da array
da_def(Dyna, void);

////////////////////////////////////////////////////////////////////////////////
// Declared functions for generic "void" dynamic array
////////////////////////////////////////////////////////////////////////////////

#define da_type(Type)\
/* Returns dynamic array with implicit type */\
\
da_type_t(sizeof(Type))

/**
 * @brief Create dynamic array with implicit type
 *
 * @param type_size Size of the implicit type
 * @return Dynamic array typed
 */
static inline Dyna da_type_t(unsigned int type_size) {
    return (Dyna){
        .data = NULL,
        .size = 0,
        .capacity = 0,
        ._size = type_size
    };
}

/**
 * @brief Reserves at least n elements for the array
 *
 * @param da Dynamic array
 * @param n Number of elements to reserve
 * @return 1 on success, 0 on fail
 */
int da_reserve(Dyna* da, unsigned int n);

/**
 * @brief Append n contiguous elements to the array
 *
 * @param da Dynamic array
 * @param data vector of data to copy
 * @param n number of elements
 * @return 1 on sucess, 0 on fail
 */
static inline int da_append_many(Dyna *da, void* data, unsigned int n) {
    logDebug("da - append %d", n);
    const int value = da_reserve(da, da->size + n);
    if(unlikely(!value)) return 0;
    // Avoid complex arguments in memcpy macro
    // TODO: would really love me some type
    const void *dst = ((char*)da->data) + (da->size * da->_size);
    const void *src = data;
    const uint size = da->_size * n;
    memcpy((void*)dst, src, size);
    da->size += n;
    return 1;
}

/**
 * @brief Append one element to the array
 *
 * @param da Dynamic array
 * @param data pointer to data
 * @return 1 on success, 0 on fail
 */
static inline int da_append(Dyna *da, void* data) {
    // The implementation was inline anyway
    // TODO: consider using second implementation to avoid multiplications
    return da_append_many(da, data, 1);
}

/**
 * @brief Remove last element of the array
 *
 * @param da Dynamic array
 */
static inline void da_pop(Dyna* da) {
    if(likely(da->size != 0))
        --da->size;
}

/**
 * @brief Remove element from the array without preserving order
 *
 * @param da dynamic array
 * @param i index of the element
 */
static inline void da_remove_unordered(Dyna* da, unsigned int i) {
    // Also covers da->size == 0, as i being unsigned is always >= 0
    if(unlikely(i >= da->size)) return;
    // Avoid calling memcpy if possible,
    // Unlikely as probability of removing the last one with this function is
    // low, if you need to always remove the last one in a loop and you know
    // beforehand, use da_pop() instead
    else if (unlikely(i == da->size-1)) { --da->size; return; }
    // Avoid complex arguments in memcpy macro
    const void *dst = ((char*)da->data) + da->_size * i;
    const void *src = ((char*)da->data) + da->_size * --da->size;
    const uint size = da->_size;
    memcpy((void*)dst, src, size);
}

/**
 * @brief Destroy dynamic array
 *
 * @param da dynamic array reference
 */
static inline void da_destroy(Dyna *da) {
    free(da->data);
}

#define da_foreach(Type, it, da)\
    /* Iterator "it" over array "da" */\
\
for(Type *it = (Type*)(da)->data; it < ((Type*)((da)->data)) + (da)->size; ++it)
