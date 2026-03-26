#ifndef DSLIB_H
#define DSLIB_H

#include <stdio.h>
#include <stdlib.h>

// Static stack constants, global variables and prototypes
#define STATIC_STACK_CAPACITY 5
extern int static_stack[STATIC_STACK_CAPACITY];
extern int static_stack_top_index;

void static_stack_init();
void static_stack_push(int value);
int  static_stack_pop();

// Dynamic stack constants, global variables and prototypes
#define DYNAMIC_STACK_INITIAL_CAPACITY 5
extern int *dynamic_stack;
extern int dynamic_stack_top_index, dynamic_stack_current_capacity;

void dynamic_stack_init();
void dynamic_stack_push(int value);
int  dynamic_stack_pop();
void dynamic_stack_clear();

#endif