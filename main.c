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

static void test_single_element_ops(void){
    printf("\n[test_single_element_ops]\n");
    LinkedList *list = create_linked_list();
    append(list, 1);
    CHECK(!remove_value(list, 2));
    CHECK(!find_value(list, 2));
    CHECK(remove_value(list, 1));
    SHOW(list, "<empty>");
    CHECK(!remove_value(list, 1));
    CHECK(!find_value(list, 1));
    CHECK(remove_head(list) == INT_MIN);
    CHECK(size(list) == 0);
    prepend(list, 9);
    append(list, 10);
    SHOW(list, "9 -> 10");
    destroy(list);
}

static void test_mixed_prepend_append(void){
    printf("\n[test_mixed_prepend_append]\n");
    LinkedList *list = create_linked_list();
    prepend(list, 2);
    append(list, 3);
    prepend(list, 1);
    append(list, 4);
    prepend(list, 0);
    SHOW(list, "0 -> 1 -> 2 -> 3 -> 4");
    CHECK(size(list) == 5);
    destroy(list);
}

static void test_duplicates(void){
    printf("\n[test_duplicates]\n");
    LinkedList *list = create_linked_list();
    append(list, 5); append(list, 7); append(list, 5); append(list, 5);
    CHECK(remove_value(list, 5));            // removes only the first 5
    SHOW(list, "7 -> 5 -> 5");
    CHECK(find_value(list, 5));
    CHECK(remove_value(list, 5));
    CHECK(remove_value(list, 5));
    CHECK(!find_value(list, 5));
    SHOW(list, "7");
    append(list, 8);
    append(list, 9);
    SHOW(list, "7 -> 8 -> 9");
    CHECK(size(list) == 3);
    destroy(list);
}

static void test_large_list(void){
    printf("\n[test_large_list]\n");
    LinkedList *list = create_linked_list();
    for(int i = 0; i < 10000; i++) append(list, i);
    for(int i = 0; i < 10000; i++) prepend(list, -i);
    CHECK(size(list) == 20000);
    CHECK(find_value(list, 9999));
    CHECK(find_value(list, -9999));
    CHECK(remove_head(list) == -9999);
    CHECK(remove_value(list, 9999));         // remove the tail of a long list
    append(list, 12345);
    CHECK(find_value(list, 12345));
    CHECK(size(list) == 19999);
    destroy(list);                           // LeakSanitizer checks this freed everything
}

static void test_remove_from_back_then_reuse(void){
    printf("\n[test_remove_from_back_then_reuse]\n");
    LinkedList *list = create_linked_list();
    append(list, 1); append(list, 2); append(list, 3);
    CHECK(remove_value(list, 3));
    CHECK(remove_value(list, 2));
    CHECK(remove_value(list, 1));
    SHOW(list, "<empty>");
    append(list, 4);
    append(list, 5);
    SHOW(list, "4 -> 5");
    destroy(list);
}

static void test_remove_tail_then_remove_head(void){
    printf("\n[test_remove_tail_then_remove_head]\n");
    LinkedList *list = create_linked_list();
    append(list, 1); append(list, 2);
    CHECK(remove_value(list, 2));
    CHECK(remove_head(list) == 1);
    SHOW(list, "<empty>");
    append(list, 3);
    append(list, 4);
    SHOW(list, "3 -> 4");
    destroy(list);
}

static void test_remove_tail_then_prepend_then_drain(void){
    printf("\n[test_remove_tail_then_prepend_then_drain]\n");
    LinkedList *list = create_linked_list();
    append(list, 1); append(list, 2);
    CHECK(remove_value(list, 2));
    prepend(list, 0);
    SHOW(list, "0 -> 1");
    CHECK(remove_value(list, 1));
    CHECK(remove_value(list, 0));
    append(list, 7);
    append(list, 8);
    SHOW(list, "7 -> 8");
    destroy(list);
}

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
    list = NULL;
    printf("  expected: Error: NULL pointer\n  actual:   ");
    print_list(list);
    printf("\n");
}

int main(void){
    test_single_element_ops();
    test_mixed_prepend_append();
    test_duplicates();
    test_large_list();
    test_remove_from_back_then_reuse();         
    test_remove_tail_then_remove_head();        
    test_remove_tail_then_prepend_then_drain(); 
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