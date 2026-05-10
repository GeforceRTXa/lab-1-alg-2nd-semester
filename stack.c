#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
typedef struct node node;
struct node {
    void* val;
    node *next;
};
typedef struct stack {
    node *first;
}stack;
stack* stack_init() {
    stack *s = malloc(sizeof(stack));
    s->first = NULL;
    return s;
}
bool is_empty(stack *s) {
    return s->first == NULL;
}
void stack_free(stack *s) {
    free(s);
}
void stack_push(stack *s, void* val) {
    node *new_node = malloc(sizeof(node));
    new_node->val = val;
    new_node->next = s->first;
    s->first = new_node;
}
void* stack_pop(stack *s) {
    if (is_empty(s)) {
        exit(EXIT_FAILURE);
    }
    void* value = s->first->val;
    s->first = s->first->next;
    return value;
}

void* stack_peek(stack *s) {
    if (is_empty(s)) {
        exit(EXIT_FAILURE);
    }
    return s->first->val;
}