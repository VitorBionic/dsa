#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "trees/bitrees/bitree.h"

static void build_default_bitree(BiTree *bitree);

static void test_bitree_init(void);
static void test_insert_left_node(void);
static void test_insert_right_node(void);
static void test_insert_four_nodes(void);
static void test_remove_left_node(void);
static void test_remove_right_node(void);
static void test_remove_four_nodes(void);
static void test_bitree_merge(void);
static void test_destroy_bitree(void);

int main(void) {
    
    test_bitree_init();
    test_insert_left_node();
    test_insert_right_node();
    test_insert_four_nodes();
    test_remove_left_node();
    test_remove_right_node();
    test_remove_four_nodes();
    test_bitree_merge();
    test_destroy_bitree();

    puts("All binary tree tests passed!");
}

static void test_bitree_init(void) {

    BiTree bitree;

    bitree_init(&bitree, free);

    assert(bitree_size(&bitree) == 0);
    assert(bitree_root(&bitree) == NULL);

    bitree_destroy(&bitree);
}

static void test_insert_left_node(void) {

    BiTree bitree;

    int *value;
    assert((value = (int *)malloc(sizeof(int))) != NULL);
    *value = 42;

    bitree_init(&bitree, free);

    assert(bitree_ins_left(&bitree, NULL, value) == 0);

    assert(bitree_size(&bitree) == 1);
    assert(bitree_root(&bitree) != NULL);
    assert(bitree_is_leaf(bitree_root(&bitree)));
    assert(*(int *)bitree_data(bitree_root(&bitree)) == 42);
    assert(bitree_left(bitree_root(&bitree)) == NULL);
    assert(bitree_right(bitree_root(&bitree)) == NULL);
    
    bitree_destroy(&bitree);
}

static void test_insert_right_node(void) {

    BiTree bitree;

    int *value;
    assert((value = (int *)malloc(sizeof(int))) != NULL);
    *value = 42;

    bitree_init(&bitree, free);

    assert(bitree_ins_right(&bitree, NULL, value) == 0);

    assert(bitree_size(&bitree) == 1);
    assert(bitree_root(&bitree) != NULL);
    assert(bitree_is_leaf(bitree_root(&bitree)));
    assert(*(int *)bitree_data(bitree_root(&bitree)) == 42);
    assert(bitree_left(bitree_root(&bitree)) == NULL);
    assert(bitree_right(bitree_root(&bitree)) == NULL);
    
    bitree_destroy(&bitree);
}

static void test_insert_four_nodes(void) {

    BiTree bitree;

    int *value1, *value2, *value3, *value4;
    assert((value1 = (int *)malloc(sizeof(int))) != NULL);
    assert((value2 = (int *)malloc(sizeof(int))) != NULL);
    assert((value3 = (int *)malloc(sizeof(int))) != NULL);
    assert((value4 = (int *)malloc(sizeof(int))) != NULL);

    *value1 = 42;
    *value2 = 24;
    *value3 = 1;
    *value4 = 15;

    bitree_init(&bitree, free);

    assert(bitree_size(&bitree) == 0);
    assert(bitree_root(&bitree) == NULL);

    assert(bitree_ins_right(&bitree, NULL, value1) == 0);

    assert(bitree_size(&bitree) == 1);
    assert(bitree_root(&bitree) != NULL);
    assert(bitree_is_leaf(bitree_root(&bitree)));
    assert(*(int *)bitree_data(bitree_root(&bitree)) == 42);
    assert(bitree_left(bitree_root(&bitree)) == NULL);
    assert(bitree_right(bitree_root(&bitree)) == NULL);

    assert(bitree_ins_left(&bitree, bitree_root(&bitree), value2) == 0);

    assert(bitree_size(&bitree) == 2);
    assert(bitree_root(&bitree) != NULL);
    assert(!bitree_is_leaf(bitree_root(&bitree)));
    assert(*(int *)bitree_data(bitree_root(&bitree)) == 42);
    assert(*(int *)bitree_data(bitree_left(bitree_root(&bitree))) == 24);
    assert(bitree_is_leaf(bitree_left(bitree_root(&bitree))));
    assert(bitree_left(bitree_root(&bitree)) != NULL);
    assert(bitree_right(bitree_root(&bitree)) == NULL);

    assert(bitree_ins_right(&bitree, bitree_root(&bitree), value3) == 0);

    assert(bitree_size(&bitree) == 3);
    assert(bitree_root(&bitree) != NULL);
    assert(!bitree_is_leaf(bitree_root(&bitree)));
    assert(*(int *)bitree_data(bitree_root(&bitree)) == 42);
    assert(*(int *)bitree_data(bitree_left(bitree_root(&bitree))) == 24);
    assert(bitree_is_leaf(bitree_left(bitree_root(&bitree))));
    assert(*(int *)bitree_data(bitree_right(bitree_root(&bitree))) == 1);
    assert(bitree_is_leaf(bitree_right(bitree_root(&bitree))));
    assert(bitree_left(bitree_root(&bitree)) != NULL);
    assert(bitree_right(bitree_root(&bitree)) != NULL);

    assert(bitree_ins_left(&bitree, bitree_right(bitree_root(&bitree)), value4) == 0);

    assert(bitree_size(&bitree) == 4);
    assert(bitree_root(&bitree) != NULL);
    assert(!bitree_is_leaf(bitree_root(&bitree)));
    assert(*(int *)bitree_data(bitree_root(&bitree)) == 42);
    assert(*(int *)bitree_data(bitree_left(bitree_root(&bitree))) == 24);
    assert(bitree_is_leaf(bitree_left(bitree_root(&bitree))));
    assert(*(int *)bitree_data(bitree_right(bitree_root(&bitree))) == 1);
    assert(!bitree_is_leaf(bitree_right(bitree_root(&bitree))));
    assert(*(int *)bitree_data(bitree_left(bitree_right(bitree_root(&bitree)))) == 15);
    assert(bitree_is_leaf(bitree_left(bitree_right(bitree_root(&bitree)))));
    assert(bitree_is_eob(bitree_right(bitree_right(bitree_root(&bitree)))));
    assert(bitree_left(bitree_root(&bitree)) != NULL);
    assert(bitree_right(bitree_root(&bitree)) != NULL);

    bitree_destroy(&bitree);
}

static void test_remove_left_node(void) {

    BiTree bitree;

    build_default_bitree(&bitree);

    assert(bitree_size(&bitree) == 4);

    bitree_rem_left(&bitree, bitree_root(&bitree));

    assert(bitree_size(&bitree) == 3);
    assert(bitree_root(&bitree) != NULL);
    assert(*(int *)bitree_data(bitree_root(&bitree)) == 42);

    assert(bitree_left(bitree_root(&bitree)) == NULL);

    assert(bitree_right(bitree_root(&bitree)) != NULL);
    assert(*(int *)bitree_data(bitree_right(bitree_root(&bitree))) == 1);

    assert(bitree_left(bitree_right(bitree_root(&bitree))) != NULL);
    assert(*(int *)bitree_data(bitree_left(bitree_right(bitree_root(&bitree)))) == 15);

    assert(bitree_is_eob(bitree_right(bitree_right(bitree_root(&bitree)))));

    bitree_destroy(&bitree);
}

static void test_remove_right_node(void) {

    BiTree bitree;

    build_default_bitree(&bitree);

    assert(bitree_size(&bitree) == 4);

    bitree_rem_right(&bitree, bitree_root(&bitree));

    assert(bitree_size(&bitree) == 2);
    assert(bitree_root(&bitree) != NULL);
    assert(*(int *)bitree_data(bitree_root(&bitree)) == 42);

    assert(bitree_right(bitree_root(&bitree)) == NULL);

    assert(bitree_left(bitree_root(&bitree)) != NULL);
    assert(*(int *)bitree_data(bitree_left(bitree_root(&bitree))) == 24);
    assert(bitree_is_leaf(bitree_left(bitree_root(&bitree))));

    bitree_destroy(&bitree);
}

static void test_remove_four_nodes(void) {

    BiTree bitree;

    build_default_bitree(&bitree);

    assert(bitree_size(&bitree) == 4);

    bitree_rem_left(&bitree, bitree_root(&bitree));

    assert(bitree_size(&bitree) == 3);
    assert(bitree_left(bitree_root(&bitree)) == NULL);

    bitree_rem_right(&bitree, bitree_root(&bitree));

    assert(bitree_size(&bitree) == 1);
    assert(bitree_is_leaf(bitree_root(&bitree)));
    assert(*(int *)bitree_data(bitree_root(&bitree)) == 42);

    bitree_rem_left(&bitree, NULL);

    assert(bitree_size(&bitree) == 0);
    assert(bitree_root(&bitree) == NULL);

    bitree_destroy(&bitree);
}

static void test_bitree_merge(void) {

    BiTree merge, left, right;

    int *value;

    build_default_bitree(&left);
    build_default_bitree(&right);

    assert((value = (int *)malloc(sizeof(int))) != NULL);
    *value = 99;

    assert(bitree_size(&left) == 4);
    assert(bitree_size(&right) == 4);

    assert(bitree_merge(&merge, &left, &right, value) == 0);

    assert(bitree_size(&merge) == 9);
    assert(bitree_root(&merge) != NULL);
    assert(*(int *)bitree_data(bitree_root(&merge)) == 99);

    assert(bitree_left(bitree_root(&merge)) != NULL);
    assert(*(int *)bitree_data(bitree_left(bitree_root(&merge))) == 42);

    assert(*(int *)bitree_data(bitree_left(bitree_left(bitree_root(&merge)))) == 24);
    assert(*(int *)bitree_data(bitree_right(bitree_left(bitree_root(&merge)))) == 1);
    assert(*(int *)bitree_data(bitree_left(bitree_right(bitree_left(bitree_root(&merge))))) == 15);

    assert(bitree_right(bitree_root(&merge)) != NULL);
    assert(*(int *)bitree_data(bitree_right(bitree_root(&merge))) == 42);

    assert(*(int *)bitree_data(bitree_left(bitree_right(bitree_root(&merge)))) == 24);
    assert(*(int *)bitree_data(bitree_right(bitree_right(bitree_root(&merge)))) == 1);
    assert(*(int *)bitree_data(bitree_left(bitree_right(bitree_right(bitree_root(&merge))))) == 15);

    assert(bitree_size(&left) == 0);
    assert(bitree_root(&left) == NULL);

    assert(bitree_size(&right) == 0);
    assert(bitree_root(&right) == NULL);

    bitree_destroy(&merge);
    bitree_destroy(&left);
    bitree_destroy(&right);
}

static void test_destroy_bitree(void) {

    BiTree bitree;

    build_default_bitree(&bitree);

    assert(bitree_size(&bitree) == 4);
    assert(bitree_root(&bitree) != NULL);

    bitree_destroy(&bitree);

    assert(bitree_size(&bitree) == 0);
    assert(bitree_root(&bitree) == NULL);
    assert(bitree.destroy == NULL);
}

static void build_default_bitree(BiTree *bitree) {

    int *value1, *value2, *value3, *value4;
    assert((value1 = (int *)malloc(sizeof(int))) != NULL);
    assert((value2 = (int *)malloc(sizeof(int))) != NULL);
    assert((value3 = (int *)malloc(sizeof(int))) != NULL);
    assert((value4 = (int *)malloc(sizeof(int))) != NULL);

    *value1 = 42;
    *value2 = 24;
    *value3 = 1;
    *value4 = 15;

    bitree_init(bitree, free);

    assert(bitree_ins_right(bitree, NULL, value1) == 0);
    assert(bitree_ins_left(bitree, bitree_root(bitree), value2) == 0);
    assert(bitree_ins_right(bitree, bitree_root(bitree), value3) == 0);
    assert(bitree_ins_left(bitree, bitree_right(bitree_root(bitree)), value4) == 0);
}
