#include <stdio.h>
#include <stdlib.h>

#include "bin_tree.h"
#include "stack.h"
#include <string.h>

int leafs(tree *t) {
    int leafs = 0;
    stack *nodes = stack_init();
    stack_push(nodes, tree_get_node(t));
    while (!is_empty(nodes)) {
        tree_node *cur = stack_pop(nodes);;
        if (node_has_left(cur)) {
            stack_push(nodes, node_go_left(cur));
        }
        if (node_has_right(cur)) {
            stack_push(nodes, node_go_right(cur));
        }
        if (!node_has_left(cur) && !node_has_right(cur)) {
            leafs++;
        }
    }
    free(nodes);
    return leafs;
}
int main(void) {
    tree t = tree_init();
    printf("initialize tree: ");
    double d;
    scanf("%lf\n", &d);
    tree_set(&t, d);
    tree root = t;
    while (true) {
        char string[100];
        fgets(string, 100, stdin);
        string[strcspn(string, "\n")] = 0;
        char command[20], arg1[40], arg2[40];
        int val = sscanf(string, "%s %s %s", command, arg1, arg2);
        if (strcmp(command, "cd") == 0) {
            if (val != 2) {
                printf("Invalid command!\n");
                continue;
            }
            error_msg result = tree_goto(&t, arg1);
            if (result.code == 0) {
                elem current = tree_get_elem(&t);
                printf("Node: %lf\n", current.val);
            } else {
                printf("Error: %s\n", result.msg);
            }
        }
        else if (strcmp(command, "add") == 0) {
            if (val != 3) {
                printf("Invalid command!\n");
                continue;
            }
            if (strlen(arg2) != 1 || (arg2[0] != 'l' && arg2[0] != 'r')) {
                printf("Invalid command\n");
                continue;
            }
            char *end;
            double d = strtod(arg1, &end);
            if (*end == '\0') {
                error_msg msg = tree_add(&t, d, arg2[0]);
                printf("%d %s\n", msg.code, msg.msg);
            }
            else {
                printf("Invalid command\n");
            }
        }
        else if (strcmp(command, "ls") == 0) {
            if (val != 1) {
                printf("Invalid command!\n");
            }
            elem current = tree_get_elem(&t);
            printf("current: %lf\n", current.val);

            elem left = tree_get_left(&t);
            printf("left: ");
            if (left.is_nan) printf("NAN\n");
            else printf("%lf\n", left.val);

            elem right = tree_get_right(&t);
            printf("right: ");
            if (right.is_nan) printf("NAN\n");
            else printf("%lf\n", right.val);

            elem parent = tree_get_parent(&t);
            printf("parent: ");
            if (parent.is_nan) printf("NAN\n");
            else printf("%lf\n", parent.val);
        }
        else if (strcmp(command, "rm") == 0) {
            if (val < 2 || val > 3) {
                printf("Invalid command!\n");
                continue;
            }
            if (strlen(arg1) != 1 || (arg1[0] != 'l' && arg1[0] != 'r')) {
                printf("Invalid command\n");
                continue;
            }
            bool rec = false;
            if (val == 3 && strcmp(arg2, "-r") == 0) {
                rec = true;
            }
            else if (val == 3){
                printf("Invalid command\n");
                continue;
            }
            error_msg msg = tree_delete(&t, arg1[0], rec);
            if (msg.code == 0) {
                printf("Node deleted\n");
            }
            else {
                printf("Error: %s\n", msg.msg);
            }
        }
        else if (strcmp(command, "leafs") == 0) {
            if (val == 1) {
                printf("Leafs: %d\n", leafs(&root));
            }
            else {
                printf("Invalid command\n");
            }
        }
        else if (strcmp(command, "help") == 0) {
            printf("cd <l/r/p> (l - left node, r - right, p - parent)\nadd <double> <l/r>\nrm <l/r> [-r] (-r - recursive)\nhelp\nleafs\nls\n");
        }
        else {
            printf("Invalid command!\n");
        }
    }
}