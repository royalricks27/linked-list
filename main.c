#include "linked_list.h"
#include <stdio.h>

int main(void){
    LinkedList *list = create_linked_list();
    printf("size: %d\n", size(list));

    prepend(list, 1);
    printf("size: %d\n", size(list));

    append(list, 1);
    printf("size: %d\n", size(list));

    destroy(list);
}