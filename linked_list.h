#ifndef LINKED_LIST_H
#define LINKED_LIST_H

typedef struct Node Node;
typedef struct LinkedList LinkedList;

LinkedList *create_linked_list(void);
bool prepend(LinkedList *list, int value);
bool append(LinkedList *list, int value);
int remove_head(LinkedList *list);
bool remove_value(LinkedList *list, int value);
bool find_value(LinkedList *list, int value);
void print_list(LinkedList *list);
int size(LinkedList *list);
bool destroy(LinkedList *list);

#endif