#ifndef HASH_FNV1A_H
#define HASH_FNV1A_H

#include <stddef.h>

size_t hash_fnv1a(const void *data, size_t size);
size_t hash_fnv1a_str(const void *str);

#endif

