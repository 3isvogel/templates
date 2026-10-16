#include "dyna.h"
#include <utils/utils.h>

#ifndef DA_INIT_CAP
#define DA_INIT_CAP (1<<5)
#endif

int da_reserve(Dyna *da, unsigned int n)
{
    unsigned int capacity = da->capacity;
    // Penalizes First insertion and relocation (which are slow anyway)
    if (unlikely(n > capacity)) {
        if(unlikely(capacity == 0)) {
            logDebug("da - init");
            capacity = DA_INIT_CAP;
        } else {
            logDebug("da - resize");
        }
        // You do you, be sure not to plug absurd values
        while(capacity < n) {
            capacity *= 2;
        }
    }
    const void* data = realloc(da->data, capacity * da->_size);
    // If realloc failed, notify and return
    if (unlikely(!data)) return 0;
    // Else assign
    da->data = (void*)data;
    da->capacity = capacity;

    return 1;
}
