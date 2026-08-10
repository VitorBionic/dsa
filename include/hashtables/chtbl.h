#ifndef CHTBL_H
#define CHTBL_H

#include <stdlib.h>
#include <stddef.h>

#include "lists/list.h"

typedef struct CHTbl_ {
    size_t buckets;

    size_t (*h)(const void *key);
    int (*match)(const void *key1, const void *key2);
    void (*destroy)(void *data);

    size_t size;
    List *table;
} CHTbl;

int chtbl_init(
        CHTbl *htbl,
        size_t buckets,
        size_t (*h)(const void *key),
        int (*match)(const void *key1, const void *key2),
        void (*destroy)(void *data));

void chtbl_destroy(CHTbl *htbl);

int chtbl_insert(CHTbl *htbl, const void *data);

int chtbl_remove(CHTbl *htbl, void **data);

int chtbl_lookup(const CHTbl *htbl, void **data);

#define chtbl_size(htbl) ((htbl)->size)

#endif
