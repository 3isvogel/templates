#pragma once

// Move to <utils/utils.h>
#include <utils/types.h>

typedef char* PageData;
typedef int (*PageAcces)(PageData data, uint index);

typedef struct LRU LRU;
typedef LRU* Lru;

/**
 * @brief Initialize lru cache data structure
 *
 * @param page_number number of pages in the cache
 * @param page_size cache page size
 * @param f_load_page function to load pages (must return < 0 on fail)
 * @param f_store_page function to store pages (must return < 0 on fail)
 * @return pointer to LRU structure, NULL on fail
 */
Lru  lru_init(uint page_number, uint page_size, PageAcces f_load_page, PageAcces f_store_page);

/**
 * @brief Stores all active pages and destroys LRU
 *
 * @param lru lru reference
 * @return positive on success, 0 otherwise (f_store_page fails)
 */
int lru_destroy(Lru lru);

/**
 * @brief Loads content of page `index` into dest
 *
 * @param lru lru reference
 * @param id unique page id (passed to f_load_page and f_store_page)
 * @return address of page on success, NULL otherwise
 */
void* lru_get_page(Lru lru, uint id);

/* Example

#define PAGE_SIZE 1024
#define CACHE_SIZE 128
#define FILENAME_SIZE 32
static char* file_name[FILENAME_SIZE];

// Load a cache page from file_<HEX>.cache
int load_page(char* data, uint index) {
    if (snprintf(file_name, FILENAME_SIZE, "cache/file_%04X.cache", index) < 0) return -1;
    // When page is loaded file might be created
    int fd = open(file_name, O_CREAT | O_RDONLY, S_IRUSR | S_IWUSR);
    if (fd < 0) return -1;
    // Loading an empty file will result in junk page (uninitialized)
    int res = read(fd, data, PAGE_SIZE);
    if (close(fd) < 0) return -1;
    return res;
}

// Store a page into file_<HEX>.cache
int store_page(char* data, uint index) {
    if (snprintf(file_name, FILENAME_SIZE, "cache/file_%04X.cache", index) < 0) return -1;
    // When page is stored file might be created (if deleted)
    int fd = open(file_name, O_CREAT | O_WRONLY, S_IRUSR | S_IWUSR);
    if (fd < 0) return -1;
    // Write page to file
    int res = write(fd, data, PAGE_SIZE);
    if (close(fd) < 0) return -1;
    return res;
}

int main(int argc, char* argv[]) {
    // Creates lru cache with 128 pages, each page is 1kB
    Lru cache = lru_init(CACHE_SIZE, PAGE_SIZE, load_page, store_page);
    if (!cache) return -1;

    // Access to up to CACHE_SIZE pages of size PAGE_SIZE, loaded with LRU policy
    char* page = lru_get_page(lru, (unsigned int)random());
    if (page)
    {
        page[PAGE_SIZE - 1] = 'x'; // Is a valid assignment
    }

    if (!lru_destroy(cache)) return -1;
}

*/
