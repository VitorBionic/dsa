#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hashtables/ohtbl.h"
#include "hashes/hash_pjw.h"

#define TABLE_SIZE 11

typedef struct {
    char *key;
    int value;
} Entry;

static size_t h1_entry(const void *data);
static size_t h2_entry(const void *data);
static int match_entry(const void *key1, const void *key);
static char *duplicate_string(const char *str);

static void build_default_ohtbl(OHTbl *htbl);

static void test_ohtbl_init(void);
static void test_insert_one_element(void);
static void test_insert_four_elements(void);
static void test_insert_duplicate(void);
static void test_lookup_existing_element(void);
static void test_lookup_nonexistent_element(void);
static void test_remove_one_element(void);
static void test_remove_four_elements(void);
static void test_remove_nonexistent_element(void);
static void test_ohtbl_destroy(void);

int main(void) {

    test_ohtbl_init();
    test_insert_one_element();
    test_insert_four_elements();
    test_insert_duplicate();
    test_lookup_existing_element();
    test_lookup_nonexistent_element();
    test_remove_one_element();
    test_remove_four_elements();
    test_remove_nonexistent_element();
    test_ohtbl_destroy();

    puts("All open addressed hash table tests passed!");

    return 0;
}

static size_t h1_entry(const void *data) {
    const Entry *entry = data;

    return hash_pjw(entry->key);
}

static size_t h2_entry(const void *data) {
    const Entry *entry = data;

    return 1 + (hash_pjw(entry->key) % (TABLE_SIZE - 1));
}

static int match_entry(const void *key1, const void *key2) {
    const Entry *entry1 = key1;
    const Entry *entry2 = key2;

    return strcmp(entry1->key, entry2->key) == 0;
}

static void destroy_entry(void *data) {
    Entry *entry = data;

    free(entry->key);
    free(entry);
}

static char *duplicate_string(const char *str) {
    char *copy = malloc(strlen(str) + 1);

    assert(copy != NULL);

    strcpy(copy, str);

    return copy;
}

static void test_ohtbl_init(void) {

    OHTbl htbl;

    assert(ohtbl_init(
        &htbl,
        TABLE_SIZE,
        h1_entry,
        h2_entry,
        match_entry,
        destroy_entry
    ) == 0);
    
    assert(ohtbl_size(&htbl) == 0);
    assert(htbl.positions == 11);

    ohtbl_destroy(&htbl);
}

static void test_insert_one_element(void) {
    OHTbl htbl;

    void *data;

    Entry *entry = malloc(sizeof(Entry));
    assert(entry != NULL);

    entry->key = duplicate_string("Vitor");
    entry->value = 20;

    assert(ohtbl_init(
        &htbl,
        TABLE_SIZE,
        h1_entry,
        h2_entry,
        match_entry,
        destroy_entry
    ) == 0);

    assert(ohtbl_insert(&htbl, entry) == 0);

    assert(ohtbl_size(&htbl) == 1);

    Entry query; 
    query.key = "Vitor";

    data = &query;

    assert(ohtbl_lookup(&htbl, &data) == 0);

    Entry *entry2 = data;

    assert(entry == entry2);
    assert(strcmp(entry2->key, "Vitor") == 0);
    assert(entry2->value == 20);

    ohtbl_destroy(&htbl);
}

static void test_insert_four_elements(void) {
    OHTbl htbl;

    Entry *entry1 = malloc(sizeof(Entry));
    assert(entry1 != NULL);
    entry1->key = duplicate_string("Vitor");
    entry1->value = 20;

    Entry *entry2 = malloc(sizeof(Entry));
    assert(entry2 != NULL);
    entry2->key = duplicate_string("Joao");
    entry2->value = 30;

    Entry *entry3 = malloc(sizeof(Entry));
    assert(entry3 != NULL);
    entry3->key = duplicate_string("Maria");
    entry3->value = 40;

    Entry *entry4 = malloc(sizeof(Entry));
    assert(entry4 != NULL);
    entry4->key = duplicate_string("Carlos");
    entry4->value = 50;

    assert(ohtbl_init(
        &htbl,
        TABLE_SIZE,
        h1_entry,
        h2_entry,
        match_entry,
        destroy_entry
    ) == 0);

    assert(ohtbl_insert(&htbl, entry1) == 0);
    assert(ohtbl_insert(&htbl, entry2) == 0);
    assert(ohtbl_insert(&htbl, entry3) == 0);
    assert(ohtbl_insert(&htbl, entry4) == 0);

    assert(ohtbl_size(&htbl) == 4);

    ohtbl_destroy(&htbl);
}

static void test_insert_duplicate(void) {
    OHTbl htbl;

    Entry *entry1 = malloc(sizeof(Entry));
    assert(entry1 != NULL);
    entry1->key = duplicate_string("Vitor");
    entry1->value = 20;

    Entry *entry2 = malloc(sizeof(Entry));
    assert(entry2 != NULL);
    entry2->key = duplicate_string("Vitor");
    entry2->value = 30;

    assert(ohtbl_init(
        &htbl,
        TABLE_SIZE,
        h1_entry,
        h2_entry,
        match_entry,
        destroy_entry
    ) == 0);

    assert(ohtbl_insert(&htbl, entry1) == 0);
    assert(ohtbl_size(&htbl) == 1);

    assert(ohtbl_insert(&htbl, entry2) == 1);
    assert(ohtbl_size(&htbl) == 1);

    destroy_entry(entry2);

    ohtbl_destroy(&htbl);
}

static void test_lookup_existing_element(void) {
    OHTbl htbl;
    void *data;

    build_default_ohtbl(&htbl);

    Entry query;
    query.key = "Maria";

    data = &query;

    assert(ohtbl_lookup(&htbl, &data) == 0);

    Entry *entry = data;

    assert(strcmp(entry->key, "Maria") == 0);
    assert(entry->value == 40);

    ohtbl_destroy(&htbl);
}

static void test_lookup_nonexistent_element(void) {
    OHTbl htbl;
    void *data;

    build_default_ohtbl(&htbl);

    Entry query;

    query.key = "Pedro";

    data = &query;

    assert(ohtbl_lookup(&htbl, &data) == -1);

    assert(data == &query);

    ohtbl_destroy(&htbl);
}

static void test_remove_one_element(void) {
    OHTbl htbl;
    void *data;

    build_default_ohtbl(&htbl);

    Entry query;

    query.key = "Maria";

    data = &query;

    assert(ohtbl_remove(&htbl, &data) == 0);
    assert(ohtbl_size(&htbl) == 3);

    Entry *removed = data;

    assert(strcmp(removed->key, "Maria") == 0);
    assert(removed->value == 40);

    destroy_entry(removed);

    ohtbl_destroy(&htbl);
}

static void test_remove_four_elements(void) {
    OHTbl htbl;
    void *data;

    build_default_ohtbl(&htbl);

    Entry query;
    Entry *removed;

    query.key = "Vitor";

    data = &query;

    assert(ohtbl_remove(&htbl, &data) == 0);
    removed = data;

    assert(strcmp(removed->key, "Vitor") == 0);
    assert(removed->value == 20);
    assert(ohtbl_size(&htbl) == 3);

    destroy_entry(removed);

    query.key = "Joao";

    data = &query;

    assert(ohtbl_remove(&htbl, &data) == 0);
    removed = data;

    assert(strcmp(removed->key, "Joao") == 0);
    assert(removed->value == 30);
    assert(ohtbl_size(&htbl) == 2);

    destroy_entry(removed);

    query.key = "Maria";

    data = &query;

    assert(ohtbl_remove(&htbl, &data) == 0);
    removed = data;

    assert(strcmp(removed->key, "Maria") == 0);
    assert(removed->value == 40);
    assert(ohtbl_size(&htbl) == 1);

    destroy_entry(removed);

    query.key = "Carlos";

    data = &query;

    assert(ohtbl_remove(&htbl, &data) == 0);
    removed = data;

    assert(strcmp(removed->key, "Carlos") == 0);
    assert(removed->value == 50);
    assert(ohtbl_size(&htbl) == 0);

    destroy_entry(removed);

    ohtbl_destroy(&htbl);
}

static void test_remove_nonexistent_element(void) {
    OHTbl htbl;
    void *data;

    build_default_ohtbl(&htbl);

    Entry query;

    query.key = "Pedro";

    data = &query;

    assert(ohtbl_remove(&htbl, &data) == -1);
    assert(ohtbl_size(&htbl) == 4);

    assert(data == &query);

    ohtbl_destroy(&htbl);
}

static void test_ohtbl_destroy(void) {
    OHTbl htbl;

    build_default_ohtbl(&htbl);

    assert(ohtbl_size(&htbl) == 4);

    ohtbl_destroy(&htbl);

    assert(ohtbl_size(&htbl) == 0);
}

static void build_default_ohtbl(OHTbl *htbl) {
    Entry *entry1;
    Entry *entry2;
    Entry *entry3;
    Entry *entry4;

    entry1 = malloc(sizeof(Entry));
    assert(entry1 != NULL);
    entry1->key = duplicate_string("Vitor");
    entry1->value = 20;

    entry2 = malloc(sizeof(Entry));
    assert(entry2 != NULL);
    entry2->key = duplicate_string("Joao");
    entry2->value = 30;

    entry3 = malloc(sizeof(Entry));
    assert(entry3 != NULL);
    entry3->key = duplicate_string("Maria");
    entry3->value = 40;

    entry4 = malloc(sizeof(Entry));
    assert(entry4 != NULL);
    entry4->key = duplicate_string("Carlos");
    entry4->value = 50;

    assert(ohtbl_init(
        htbl,
        TABLE_SIZE,
        h1_entry,
        h2_entry,
        match_entry,
        destroy_entry
    ) == 0);

    assert(ohtbl_insert(htbl, entry1) == 0);
    assert(ohtbl_insert(htbl, entry2) == 0);
    assert(ohtbl_insert(htbl, entry3) == 0);
    assert(ohtbl_insert(htbl, entry4) == 0);
}
