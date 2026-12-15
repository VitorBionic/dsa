#ifndef TRAVERSE_H
#define TRAVERSE_H

#include "lists/list.h"
#include "trees/bitrees/bitree.h"

int preorder(const BiTreeNode *node, List *list);
int inorder(const BiTreeNode *node, List *list);
int postorder(const BiTreeNode *node, List *list);

#endif
