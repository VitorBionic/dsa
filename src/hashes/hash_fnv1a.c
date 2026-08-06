#include <stdint.h>
#include <stddef.h>
#include <string.h>

#include "hashes/hash_fnv1a.h"

#if SIZE_MAX == UINT32_MAX

#define FNV_OFFSET_BASIS 0x811C9DC5U
#define FNV_PRIME 0x01000193U

#elif SIZE_MAX == UINT64_MAX

#define FNV_OFFSET_BASIS 0xCBF29CE484222325ULL
#define FNV_PRIME 0x100000001B3ULL

#else
#error "Unsupported size_t width."
#endif

size_t hash_fnv1a(const void *data, size_t size) {
    
    const unsigned char *ptr = data;
    size_t hash = FNV_OFFSET_BASIS;

    while (size--) {
        hash ^= *ptr++;
        hash *= FNV_PRIME;
    }

    return hash;
}

size_t hash_fnv1a_str(const void *str) {
    return hash_fnv1a(str, strlen(str));
}

