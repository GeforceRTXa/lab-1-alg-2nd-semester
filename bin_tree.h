#pragma once

#include <stdbool.h>

typedef struct tree_node tree_node;
struct tree_node {
    double val;
    tree_node *left;
    tree_node *right;
    tree_node *parent;
};

typedef struct elem {
    bool is_nan;
    double val;
} elem;

typedef struct error_msg {
    bool code;
    char msg[127];
} error_msg;

typedef struct tree {
    tree_node *tree_node;
} tree;

tree tree_init(void);
void tree_set(tree *t, double val);
elem tree_get_left(tree *t);
elem tree_get_right(tree *t);
elem tree_get_parent(tree *t);
elem tree_get_elem(tree *t);
error_msg tree_goto(tree *cur, char path[]);
error_msg tree_delete(tree* t, char path, bool recursive);
error_msg tree_add(tree *t, double val, char path);
error_msg tree_edit(tree *t, char path, double val);
tree_node* node_go_left(tree_node*);
tree_node* node_go_right(tree_node*);
tree_node* tree_get_node(tree*);
bool node_has_left(tree_node*);
bool node_has_right(tree_node*);