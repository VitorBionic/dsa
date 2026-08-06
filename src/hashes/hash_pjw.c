#include "hashes/hash_pjw.h"
#include <stddef.h>
#include <stdint.h>

size_t hash_pjw(const void *str) {
    const char *ptr;
    uint32_t val;

    val = 0;
    ptr = str;

    while (*ptr != '\0') {

        uint32_t tmp;

        val = (val << 4) + *ptr;

        tmp = val & 0xf0000000;

        if (tmp != 0) {

            val = val ^ (tmp >> 24);
            val = val ^ tmp;

        }

        ptr++;
    }

    return (size_t)val;

}
