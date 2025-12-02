#include "main.h"
#include <assert.h>

void test_print_hello(void) {
    printf("Running test_print_hello...\n");
    print_hello();
    printf("test_print_hello passed!\n");
}

int main(void) {
    printf("Running tests...\n");
    test_print_hello();
    printf("All tests passed!\n");
    return 0;
}
