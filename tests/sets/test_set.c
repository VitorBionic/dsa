#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "sets/set.h"

static int match_int(const void *key1, const void *key2);

static void build_default_set(Set *set);

static void test_set_init(void);
static void test_insert_one_element(void);
static void test_insert_duplicate(void);
static void test_remove_member(void);
static void test_is_member(void);

static void test_union(void);
static void test_intersection(void);
static void test_difference(void);
static void test_is_subset(void);
static void test_is_equal(void);
static void test_set_destroy(void);

int main(void) {

    test_set_init();
    test_insert_one_element();
    test_insert_duplicate();
    test_remove_member();
    test_is_member();

    test_union();
    test_intersection();
    test_difference();
    test_is_subset();
    test_is_equal();

    test_set_destroy();

    puts("All set tests passed!");

    return 0;
}

static int match_int(const void *key1, const void *key2) {
    return *(const int *)key1 == *(const int *)key2;
}

static void test_set_init(void) {

    Set set;

    set_init(&set, match_int, free);

    assert(set_size(&set) == 0);
    assert(list_head(&set) == NULL);
    assert(list_tail(&set) == NULL);

    set_destroy(&set);
}

static void test_insert_one_element(void) {

    Set set;

    int *value;

    value = malloc(sizeof(int));
    assert(value != NULL);

    *value = 42;

    set_init(&set, match_int, free);

    assert(set_insert(&set, value) == 0);

    assert(set_size(&set) == 1);
    assert(set_is_member(&set, value));

    set_destroy(&set);
}

static void test_insert_duplicate(void) {

    Set set;

    int *value1;
    int *value2;

    value1 = malloc(sizeof(int));
    value2 = malloc(sizeof(int));

    assert(value1 != NULL);
    assert(value2 != NULL);

    *value1 = 42;
    *value2 = 42;

    set_init(&set, match_int, free);

    assert(set_insert(&set, value1) == 0);

    assert(set_insert(&set, value2) == 1);

    free(value2);

    assert(set_size(&set) == 1);

    set_destroy(&set);
}

static void test_remove_member(void) {

    Set set;

    build_default_set(&set);

    int key = 24;
    void *data = &key;

    assert(set_remove(&set, &data) == 0);

    assert(*(int *)data == 24);

    free(data);

    assert(set_size(&set) == 3);

    assert(!set_is_member(&set, &key));

    set_destroy(&set);
}

static void test_is_member(void) {

    Set set;

    build_default_set(&set);

    int value = 52;

    assert(set_is_member(&set, &value));

    value = 999;

    assert(!set_is_member(&set, &value));

    set_destroy(&set);
}

static void test_union(void) {

    Set set1, set2, result;

    build_default_set(&set1);

    set_init(&set2, match_int, free);

    int *value1 = malloc(sizeof(int));
    int *value2 = malloc(sizeof(int));

    assert(value1 != NULL);
    assert(value2 != NULL);

    *value1 = 24;
    *value2 = 99;

    assert(set_insert(&set2, value1) == 0);
    assert(set_insert(&set2, value2) == 0);

    assert(set_union(&result, &set1, &set2) == 0);

    assert(set_size(&result) == 5);

    int value;

    value = 42;
    assert(set_is_member(&result, &value));

    value = 24;
    assert(set_is_member(&result, &value));

    value = 52;
    assert(set_is_member(&result, &value));

    value = 10;
    assert(set_is_member(&result, &value));

    value = 99;
    assert(set_is_member(&result, &value));

    set_destroy(&result);
    set_destroy(&set1);
    set_destroy(&set2);
}

static void test_intersection(void) {

    Set set1, set2, result;

    build_default_set(&set1);

    set_init(&set2, match_int, free);

    int *value1 = malloc(sizeof(int));
    int *value2 = malloc(sizeof(int));

    assert(value1 != NULL);
    assert(value2 != NULL);

    *value1 = 24;
    *value2 = 99;

    assert(set_insert(&set2, value1) == 0);
    assert(set_insert(&set2, value2) == 0);

    assert(set_intersection(&result, &set1, &set2) == 0);

    assert(set_size(&result) == 1);

    int value = 24;

    assert(set_is_member(&result, &value));

    set_destroy(&result);
    set_destroy(&set1);
    set_destroy(&set2);
}

static void test_difference(void) {

    Set set1, set2, result;

    build_default_set(&set1);

    set_init(&set2, match_int, free);

    int *value = malloc(sizeof(int));

    assert(value != NULL);

    *value = 24;

    assert(set_insert(&set2, value) == 0);

    assert(set_difference(&result, &set1, &set2) == 0);

    assert(set_size(&result) == 3);

    int key;

    key = 42;
    assert(set_is_member(&result, &key));

    key = 52;
    assert(set_is_member(&result, &key));

    key = 10;
    assert(set_is_member(&result, &key));

    key = 24;
    assert(!set_is_member(&result, &key));

    set_destroy(&result);
    set_destroy(&set1);
    set_destroy(&set2);
}

static void test_is_subset(void) {

    Set set1, set2;

    build_default_set(&set2);

    set_init(&set1, match_int, free);

    int *value1 = malloc(sizeof(int));
    int *value2 = malloc(sizeof(int));

    assert(value1 != NULL);
    assert(value2 != NULL);

    *value1 = 42;
    *value2 = 10;

    assert(set_insert(&set1, value1) == 0);
    assert(set_insert(&set1, value2) == 0);

    assert(set_is_subset(&set1, &set2));

    set_destroy(&set1);
    set_destroy(&set2);
}

static void test_is_equal(void) {

    Set set1, set2;

    build_default_set(&set1);
    build_default_set(&set2);

    assert(set_is_equal(&set1, &set2));

    int key = 10;
    void *data = &key;

    assert(set_remove(&set2, &data) == 0);

    free(data);

    assert(!set_is_equal(&set1, &set2));

    set_destroy(&set1);
    set_destroy(&set2);
}

static void test_set_destroy(void) {

    Set set;

    build_default_set(&set);

    assert(set_size(&set) == 4);

    set_destroy(&set);

    assert(set_size(&set) == 0);
    assert(list_head(&set) == NULL);
    assert(list_tail(&set) == NULL);
}

static void build_default_set(Set *set) {

    int *value1;
    int *value2;
    int *value3;
    int *value4;

    value1 = malloc(sizeof(int));
    assert(value1 != NULL);
    *value1 = 42;

    value2 = malloc(sizeof(int));
    assert(value2 != NULL);
    *value2 = 24;

    value3 = malloc(sizeof(int));
    assert(value3 != NULL);
    *value3 = 52;

    value4 = malloc(sizeof(int));
    assert(value4 != NULL);
    *value4 = 10;

    set_init(set, match_int, free);

    assert(set_insert(set, value1) == 0);
    assert(set_insert(set, value2) == 0);
    assert(set_insert(set, value3) == 0);
    assert(set_insert(set, value4) == 0);
}
