/*********************************************************************
* Author: Nicholas Wilfong
* Created: March 1st, 2026
*
* The program contains a basic push pop algorithm with both and static and dynamic array
**********************************************************************/
#include "dslib.h"
int static_stack[STATIC_STACK_CAPACITY];
int static_stack_top_index;
int *dynamic_stack;
int dynamic_stack_top_index, dynamic_stack_current_capacity;

/*
* Intializes the static stack
* input - Nonthing 
* output - no outputs
*/
void static_stack_init(){
    static_stack_top_index = 0;
}

/*
* Adds a value to the static stack
* input - the value being added to the stack
* output - none
*/
void static_stack_push(int value){
    if(static_stack_top_index < STATIC_STACK_CAPACITY){
        static_stack[static_stack_top_index] = value;
        static_stack_top_index += 1;
    }
}

/*
* Pops an element from the top of the static stack
* input - none
* output - the element that was last on the top of the stack
*/
int static_stack_pop(){
    if(static_stack_top_index == 0){
        return -1;
    }

    static_stack_top_index--;

    return static_stack[static_stack_top_index];
}

/*
* Intializes the dynamic stack
* input - none
* output - none
*/
void dynamic_stack_init(){
    dynamic_stack = (int *)malloc(DYNAMIC_STACK_INITIAL_CAPACITY * sizeof(int));

    if(dynamic_stack == NULL){
        printf("Memory allocation dailed\n");
        exit(1);
    }

    dynamic_stack_top_index = 0;
    dynamic_stack_current_capacity = DYNAMIC_STACK_INITIAL_CAPACITY;
}

/*
* Pushes a value onto the dynamic stack
* input - the new value
* output - none
*/
void dynamic_stack_push(int value){
    if(dynamic_stack_current_capacity == dynamic_stack_top_index){
        int new_capacity = dynamic_stack_current_capacity * 2;
        int *temp = (int *)realloc(dynamic_stack, new_capacity * sizeof(int));
        if(temp == NULL){
            printf("Memory reallocation failed\n");
            exit(1);
        }
        dynamic_stack = temp;
        dynamic_stack_current_capacity = new_capacity;
    }

    dynamic_stack[dynamic_stack_top_index] = value;
    dynamic_stack_top_index++;
}

/*
* Pops an item off of the dynamic stack
* input - none
* output - the top item on the stack or -1 if the stack is already empty
*/
int dynamic_stack_pop(){
    if(dynamic_stack_top_index == 0){
        return -1;
    }
    dynamic_stack_top_index--;
    return dynamic_stack[dynamic_stack_top_index];
}

/*
* To clear the memory that the dynamic stack was using
* input - none
* output - none
*/
void dynamic_stack_clear(){
    free(dynamic_stack);
    dynamic_stack = NULL;
}