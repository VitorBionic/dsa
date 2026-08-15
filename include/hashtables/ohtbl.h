#ifndef OHTBL_H
#define OHTBL_H

#include <stdlib.h>
#include <stddef.h>

typedef struct OHTbl_ {
    size_t positions;
    void *vacated;

    size_t (*h1)(const void *key);
    size_t (*h2)(const void *key);
    int (*match)(const void *key1, const void *key2);
    void (*destroy)(void *data);

    size_t size;
    void **table;

} OHTbl;

int ohtbl_init(
        OHTbl *htbl,
        size_t positions,
        size_t (*h1)(const void *key),
        size_t (*h2)(const void *key),
        int (*match)(const void *key1, const void *key2),
        void (*destroy)(void *data));

void ohtbl_destroy(OHTbl *htbl);

int ohtbl_insert(OHTbl *htbl, const void *data);

int ohtbl_remove(OHTbl *htbl, void **data);

int ohtbl_lookup(OHTbl *htbl, void **data);

#define ohtbl_size(htbl) ((htbl)->size)

#endif
