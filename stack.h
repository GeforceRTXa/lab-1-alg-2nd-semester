#pragma once
#include <stdbool.h>

typedef struct node node;
struct node {
    void *val;
    node *next;
};
typedef struct stack {
    node *first;
}stack;
stack* stack_init();
void stack_push(stack*, void*);
void* stack_pop(stack*);
void* stack_peek(stack*);
void stack_free(stack*);
bool is_empty(stack*);