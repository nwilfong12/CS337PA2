/**************************************************************************************************************************************
*
* Description: This program tests the functionality of a static and dynamic stack implementation.
*
* How to Compile and execute the program:
* make
* ./mystack
**************************************************************************************************************************************/

#include "dslib.h"
#include <assert.h>

int failed_tests = 0; 
int testcase = 1;

void custom_assert(int testcase, int condition, const char *msg, int expected, int actual) {
    if (condition) {
        printf("Testcase %d succeeded: %s (Expected: %d, Actual: %d)\n", testcase, msg, expected, actual);
    } else {
        printf("\033[31mTestcase %d failed: %s (Expected: %d, Actual: %d)\033[0m\n", testcase, msg, expected, actual);
        failed_tests++;
    }

}

void custom_assert_ptr(int testcase, int condition, const char *msg, void* expected, void* actual) {
    if (condition) {
        printf("Testcase %d succeeded: %s (Expected: %p, Actual: %p)\n", testcase, msg, expected, actual);
    } else {
        printf("\033[31mTestcase %d failed: %s (Expected: %p, Actual: %p)\033[0m\n", testcase, msg, expected, actual);
        failed_tests++;
    }
}

int main() { 

    printf("\n*********************************************************************************\nTESTING STATIC STACK\n*********************************************************************************\n\n");
    
    // TESTCASE: 1. Initializing and then popping from an empty static stack
    static_stack_init();
    int popped_value = static_stack_pop();   
    custom_assert(testcase++, popped_value == -1, "Empty Stack should return -1 on pop", -1, popped_value);

    // TESTCASE: 2. Push items 10, 20, 30, 40, 50 in static stack
    for (int item = 10; item <= 50; item += 10) {
        static_stack_push(item);
    }
    
    custom_assert(testcase++, static_stack_top_index == STATIC_STACK_CAPACITY, "Full Stack. Stack top should equal capacity", STATIC_STACK_CAPACITY, static_stack_top_index);
    
    // TESTCASE: 3. Attempt to push into a full static stack
    int previous_top = static_stack_top_index;
    static_stack_push(60);
    custom_assert(testcase++, static_stack_top_index == previous_top, "Static stack overflow: top index should not exceed capacity", previous_top, static_stack_top_index);

    // TESTCASE: 4. Pop values and check
    int expected_values[] = {50, 40, 30, 20, 10};
    for (int i = 0; i < STATIC_STACK_CAPACITY; i++) {
        popped_value = static_stack_pop();
        custom_assert(testcase++, popped_value == expected_values[i], "Popped value", expected_values[i], popped_value);
    }
    
    // TESTCASE: 5. Attempting to pop from an empty static stack
    popped_value = static_stack_pop();
    custom_assert(testcase++, popped_value == -1, "Empty Stack should return -1 on pop", -1, popped_value);

    printf("\n*********************************************************************************\nTESTING DYNAMIC STACK\n*********************************************************************************\n\n");
    // Initializing and then popping from an empty dynamic stack
    dynamic_stack_init();
    popped_value = dynamic_stack_pop();   
    custom_assert(testcase++, popped_value == -1, "Empty Stack should return -1 on pop", -1, popped_value);

    // Push items 10, 20, 30, 40, 50, 60, 70 in stack
    for (int item = 10; item <= 70; item += 10) {
        dynamic_stack_push(item);
    }

    custom_assert(testcase++, dynamic_stack_current_capacity >= DYNAMIC_STACK_INITIAL_CAPACITY * 2,
              "Dynamic stack capacity should be doubled after overflow",
              DYNAMIC_STACK_INITIAL_CAPACITY * 2, dynamic_stack_current_capacity);

    // Pop values, should come out in LIFO order
    int dyn_expected_values[] = {70, 60, 50, 40, 30, 20, 10};
    for (int i = 0; i < 7; i++) {
        popped_value = dynamic_stack_pop();
        custom_assert(testcase++, popped_value == dyn_expected_values[i], "Popped value", dyn_expected_values[i], popped_value);
    }

    // Attempting to pop from an empty stack
    popped_value = dynamic_stack_pop();
    custom_assert(testcase++, popped_value == -1, "Empty stack should return -1 on pop", -1, popped_value);

    // Popping after freeing the stack
    dynamic_stack_clear();
    custom_assert_ptr(testcase++, dynamic_stack == NULL, "Stack should be NULL after clear", NULL, dynamic_stack);

    printf("\n============== SUMMARY =======================\n");
    printf("TESTCASES PASSED: %d out of %d\n", (testcase - 1 - failed_tests), (testcase-1));
    printf("==============================================\n");

    return (failed_tests == 0) ? 0 : 1;

}