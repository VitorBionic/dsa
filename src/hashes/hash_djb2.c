#include "hashes/hash_djb2.h"
#include <stddef.h>

size_t hash_djb2(const void *str) {
    const unsigned char *ptr = str;

    size_t hash = 5381;

    while (*ptr != '\0')
        hash = ((hash << 5) + hash) + *ptr++;

    return hash;
}

