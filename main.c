#include "linked_list.h"
#include <stdio.h>

int main(void){
    LinkedList *list = create_linked_list();
    printf("size: %d\n", size(list)); //0
    printf("remove_head: %d\n", remove_head(list)); //INT_MIN

    prepend(list, 1);
    printf("size: %d\n", size(list)); //1

    append(list, 2);
    printf("size: %d\n", size(list)); //2
    printf("remove_head: %d\n", remove_head(list)); //1
    printf("size: %d\n", size(list)); //1

    printf("remove_value(2): %d\n", remove_value(list, 2)); // true(1)
    printf("remove_value(2): %d\n", remove_value(list, 2)); // false(0)
    printf("size: %d\n", size(list)); //0

    destroy(list);
}