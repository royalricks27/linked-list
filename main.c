#include "linked_list.h"
#include <stdio.h>
#include <limits.h>

static int failures = 0;

#define CHECK(cond) do { \
    if (cond) printf("  PASS: %s\n", #cond); \
    else { printf("  FAIL: %s  (main.c:%d)\n", #cond, __LINE__); failures++; } \
} while (0)

#define SHOW(list, expected) do { \
    printf("  expected: %s\n  actual:   ", expected); \
    print_list(list); \
} while (0)

static void test_prepend_empty(void){
    printf("\n[test_prepend_empty]\n");
    LinkedList *list = create_linked_list();
    CHECK(prepend(list, 1));
    CHECK(size(list) == 1);
    CHECK(find_value(list, 1));
    SHOW(list, "1");
    CHECK(prepend(list, 0));
    SHOW(list, "0 -> 1");
    CHECK(append(list, 2));
    SHOW(list, "0 -> 1 -> 2");
    CHECK(size(list) == 3);
    destroy(list);
}

static void test_remove_head_until_empty_then_reuse(void){
    printf("\n[test_remove_head_until_empty_then_reuse]\n");
    LinkedList *list = create_linked_list();
    append(list, 1); append(list, 2); append(list, 3);
    CHECK(remove_head(list) == 1);
    CHECK(remove_head(list) == 2);
    CHECK(remove_head(list) == 3);
    CHECK(remove_head(list) == INT_MIN);
    CHECK(size(list) == 0);
    SHOW(list, "<empty>");
    append(list, 5);
    prepend(list, 4);
    SHOW(list, "4 -> 5");
    CHECK(size(list) == 2);
    destroy(list);
}

static void test_remove_middle_and_head(void){
    printf("\n[test_remove_middle_and_head]\n");
    LinkedList *list = create_linked_list();
    append(list, 1); append(list, 2); append(list, 3); append(list, 4);
    CHECK(remove_value(list, 2));
    SHOW(list, "1 -> 3 -> 4");
    CHECK(remove_value(list, 1));
    SHOW(list, "3 -> 4");
    CHECK(!remove_value(list, 99));
    append(list, 5);
    SHOW(list, "3 -> 4 -> 5");
    CHECK(size(list) == 3);
    destroy(list);
}

static void test_remove_tail_short(void){
    printf("\n[test_remove_tail_short]\n");
    LinkedList *list = create_linked_list();
    append(list, 1); append(list, 2);
    CHECK(remove_value(list, 2));
    append(list, 3);
    SHOW(list, "1 -> 3");
    CHECK(size(list) == 2);
    destroy(list);
}

static void test_remove_tail_long(void){
    printf("\n[test_remove_tail_long]\n");
    LinkedList *list = create_linked_list();
    append(list, 1); append(list, 2); append(list, 3);
    CHECK(remove_value(list, 3));
    SHOW(list, "1 -> 2");
    CHECK(size(list) == 2);
    append(list, 4);
    SHOW(list, "1 -> 2 -> 4");
    CHECK(size(list) == 3);
    CHECK(find_value(list, 2));
    CHECK(find_value(list, 4));
    destroy(list);
}

static void test_null_list(void){
    printf("\n[test_null_list]\n");
    CHECK(!prepend(NULL, 1));
    CHECK(!append(NULL, 1));
    CHECK(remove_head(NULL) == INT_MIN);
    CHECK(!remove_value(NULL, 1));
    CHECK(!find_value(NULL, 1));
    CHECK(size(NULL) == INT_MIN);
    CHECK(!destroy(NULL));
}

static void test_destroy_then_use(void){
    printf("\n[test_destroy_then_use]\n");
    LinkedList *list = create_linked_list();
    append(list, 1);
    destroy(list);
    printf("  expected: Error: NULL pointer\n  actual:   ");
    print_list(list);
    printf("\n");
}

int main(void){
    test_prepend_empty();
    test_remove_head_until_empty_then_reuse();
    test_remove_middle_and_head();
    test_remove_tail_short();
    test_remove_tail_long();
    test_null_list();
    test_destroy_then_use();

    printf("\n%d check(s) failed\n", failures);
    return failures != 0;
}