#include <stdlib.h>
#include <stdbool.h>
#include "stack.h"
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
tree tree_init() {
    tree init_tree = {.tree_node = NULL};
    return init_tree;
}
void tree_set(tree *t, double val) {
    t->tree_node = malloc(sizeof(tree_node));
    t->tree_node->val = val;
    t->tree_node->left = NULL;
    t->tree_node->right = NULL;
    t->tree_node->parent = NULL;
}
elem tree_get_left(tree *t) {
    if (t->tree_node->left != NULL) {
        return (elem){.is_nan = false, .val = t->tree_node->left->val};
    }
    return (elem){.is_nan = true, .val = 0};
}
bool node_has_left(tree_node* t) {
    return (t->left != NULL);
}
bool node_has_right(tree_node* t) {
    return (t->right != NULL);
}
tree_node* tree_get_node(tree *t) {
    return t->tree_node;
}
tree_node* node_go_left(tree_node *t) {
    return t->left;
}
tree_node* node_go_right(tree_node *t) {
    return t->right;
}
elem tree_get_right(tree *t) {
    if (t->tree_node->right != NULL) {
        return (elem){.is_nan = false, .val = t->tree_node->right->val};
    }
    return (elem){.is_nan = true, .val = 0};
}
elem tree_get_parent(tree *t) {
    if (t->tree_node->parent != NULL) {
        return (elem){.is_nan = false, .val = t->tree_node->parent->val};
    }
    return (elem){.is_nan = true, .val = 0};
}
elem tree_get_elem(tree *t) {
    if (t->tree_node != NULL) {
        return (elem){.is_nan = false, .val = t->tree_node->val};
    }
    return (elem){.is_nan = true, .val = 0};
}
error_msg tree_goto(tree *cur, char path[]) {
    tree t = *cur;
    for (int i = 0; path[i] != '\0'; i++) {
        if (path[i] == 'l') {
            if (cur->tree_node->left != NULL) {
                cur->tree_node = cur->tree_node->left;
            }
            else {
                *cur = t;
                return (error_msg){.code = 1, .msg = "Incorrect path"};
            }
        }
        else if (path[i] == 'p') {
            if (cur->tree_node->parent != NULL) {
                cur->tree_node = cur->tree_node->parent;
            }
            else {
                *cur = t;
                return (error_msg){.code = 1, .msg = "Incorrect path"};
            }
        }
        else if (path[i] == 'r') {
            if (cur->tree_node->right != NULL) {
                cur->tree_node = cur->tree_node->right;
            }
            else {
                *cur = t;
                return (error_msg){.code = 1, .msg = "Incorrect path"};
            }
        }
        else {
            *cur = t;
            return (error_msg){.code = 1, .msg = "error"};
        }
    }
    return (error_msg){.code = 0, .msg = "goto"};
}

error_msg tree_delete(tree* t, char path, bool recursive) {
    tree_node* cur = t->tree_node;
    if (path == 'l') {
        if (cur->left != NULL) {
            cur = cur->left;
        }
        else {
            return (error_msg){.code = 1, .msg = "error"};
        }
    }
    else if (path == 'r') {
        if (cur->right != NULL) {
            cur = cur->right;
        }
        else {
            return (error_msg){.code = 1, .msg = "error"};
        }
    }
    else {
        return (error_msg){.code = 1, .msg = "error"};
    }
    if (recursive) {
        stack *nodes = stack_init();
        stack_push(nodes, cur);
        while (!is_empty(nodes)) {
            tree_node* cur_node = stack_pop(nodes);
            if (cur_node->left != NULL) {
                stack_push(nodes, cur_node->left);
            }
            if (cur_node->right != NULL) {
                stack_push(nodes, cur_node->right);
            }
            free(cur_node);
        }
        stack_free(nodes);
    }
    else {
        if (cur->left != NULL || cur->right != NULL) {
            return (error_msg){.code = 1, .msg = "Node is not leaf. Use -r"};
        }
        free(cur);
    }
    if (path == 'l') {
        t->tree_node->left = NULL;
    }
    else if (path == 'r') {
        t->tree_node->right = NULL;
    }
    return (error_msg){.code = 0, .msg = "Node deleted"};
}
error_msg tree_add(tree *t, double val, char path) {
    if (path == 'l') {
        if (t->tree_node->left == NULL) {
            tree_node* left_node = malloc(sizeof(tree_node));
            left_node->left = NULL;
            left_node->parent = t->tree_node;
            left_node->val = val;
            left_node->right = NULL;
            t->tree_node->left = left_node;
        }
        else {
            return (error_msg){.code = 1, .msg = "Node already created"};
        }
    }
    else if (path == 'r') {
        if (t->tree_node->right == NULL) {
            tree_node* right_node = malloc(sizeof(tree_node));
            right_node->left = NULL;
            right_node->parent = t->tree_node;
            right_node->val = val;
            right_node->right = NULL;
            t->tree_node->right = right_node;
        }
        else {
            return (error_msg){.code = 1, .msg = "Node already created"};
        }
    }
    else {
        return (error_msg){.code = 1, .msg = "error, incorrect path"};
    }
    return (error_msg){.code = 0, .msg = "success"};
}
error_msg tree_edit(tree *t, char path, double val) {
    if (path == 'l') {
        if (t->tree_node->left != NULL) {
            t->tree_node->left->val = val;
        }
        else {
            return (error_msg){.code = 1, .msg = "error"};
        }
    }
    else if (path == 'r') {
        if (t->tree_node->right != NULL) {
            t->tree_node->right->val = val;
        }
        else {
            return (error_msg){.code = 1, .msg = "error"};
        }
    }
    else if (path == 'p') {
        if (t->tree_node->parent != NULL) {
            t->tree_node->parent->val = val;
        }
        else {
            return (error_msg){.code = 1, .msg = "error"};
        }
    }
    else if (path == 'c'){
        t->tree_node->val = val;
    }
    else {
        return (error_msg){.code = 1, .msg = "error"};
    }
    return (error_msg){.code = 0, .msg = "success"};
}