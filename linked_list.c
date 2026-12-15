#include "linked_list.h"
#include<stdio.h>

struct LinkedList{
    Node *head;
    Node *tail;
    int size;
};

struct Node{
    int value;
    Node *next;
};