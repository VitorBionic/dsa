
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "trees/bitrees/traverse.h"

static void build_default_bitree(BiTree *bitree);
static void assert_list_values(List *list, const int expected[], int size);

static void test_preorder(void);
static void test_inorder(void);
static void test_postorder(void);
static void test_traverse_empty_tree(void);

int main(void) {

    test_preorder();
    test_inorder();
    test_postorder();
    test_traverse_empty_tree();

    puts("All tree traversal tests passed!");

    return 0;
}

static void test_preorder(void) {

    BiTree bitree;
    List list;

    const int expected[] = {42, 24, 1, 15};

    build_default_bitree(&bitree);
    list_init(&list, NULL);

    assert(preorder(bitree_root(&bitree), &list) == 0);

    assert_list_values(&list, expected, 4);

    list_destroy(&list);
    bitree_destroy(&bitree);
}

static void test_inorder(void) {

    BiTree bitree;
    List list;

    const int expected[] = {24, 42, 15, 1};

    build_default_bitree(&bitree);
    list_init(&list, NULL);

    assert(inorder(bitree_root(&bitree), &list) == 0);

    assert_list_values(&list, expected, 4);

    list_destroy(&list);
    bitree_destroy(&bitree);
}

static void test_postorder(void) {

    BiTree bitree;
    List list;

    const int expected[] = {24, 15, 1, 42};

    build_default_bitree(&bitree);
    list_init(&list, NULL);

    assert(postorder(bitree_root(&bitree), &list) == 0);

    assert_list_values(&list, expected, 4);

    list_destroy(&list);
    bitree_destroy(&bitree);
}

static void test_traverse_empty_tree(void) {

    BiTree bitree;
    List list;

    bitree_init(&bitree, free);
    list_init(&list, NULL);

    assert(preorder(bitree_root(&bitree), &list) == 0);
    assert(list_size(&list) == 0);

    assert(inorder(bitree_root(&bitree), &list) == 0);
    assert(list_size(&list) == 0);

    assert(postorder(bitree_root(&bitree), &list) == 0);
    assert(list_size(&list) == 0);

    list_destroy(&list);
    bitree_destroy(&bitree);
}

static void assert_list_values(List *list, const int expected[], int size) {

    ListElmt *element = list_head(list);

    assert(list_size(list) == size);

    for (int i = 0; i < size; i++) {
        assert(element != NULL);
        assert(*(int *)list_data(element) == expected[i]);

        element = list_next(element);
    }

    assert(element == NULL);
}

static void build_default_bitree(BiTree *bitree) {

    int *value1 = (int *)malloc(sizeof(int));
    int *value2 = (int *)malloc(sizeof(int));
    int *value3 = (int *)malloc(sizeof(int));
    int *value4 = (int *)malloc(sizeof(int));

    assert(value1 != NULL);
    assert(value2 != NULL);
    assert(value3 != NULL);
    assert(value4 != NULL);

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

