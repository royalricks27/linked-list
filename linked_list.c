#include "linked_list.h"
#include<stdlib.h>
#include<stdio.h>
#include<limits.h>

struct LinkedList{
    Node *head;
    Node *tail;
    int size;
};

struct Node{
    int value;
    Node *next;
};

LinkedList *create_linked_list(){
    LinkedList *list = malloc(sizeof(Node) * 2 + sizeof(int));
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

bool prepend(LinkedList *list, int value){
    Node *new_node = malloc(sizeof(Node));
    if(list != NULL && new_node != NULL){
        new_node->value = value;
        if(list->head != NULL){
            new_node->next = list->head;
            if(list->tail == NULL){
                list->tail = list->head;
            }
        }
        list->head = new_node;
        list->size++;
        return true;
    }else{
        return false;
    }
}

bool append(LinkedList *list, int value){
    Node *new_node = malloc(sizeof(Node));
    if(list != NULL && new_node != NULL){
        new_node->value = value;
        new_node->next = NULL;
        if(list->head == NULL){
            list->head = new_node;
        } else if(list->tail == NULL){
            list->tail = new_node;
            list->head->next = list->tail;
        } else{
            list->tail->next = new_node;
            list->tail = new_node;
        }
        list->size++;
        return true;
    } else{
        return false;
    }
}

int remove_head(LinkedList *list){
    int value = INT_MIN; //If this function fails, return an error number
    if(list != NULL && list->head != NULL){
        value = list->head->value;
        Node *temp = list->head;
        if(list->head->next == list->tail){
            list->head = list->tail;
            list->tail = NULL;
        } else{
            list->head = list->head->next;
        }
        free(temp);
        list->size--;
    }
    return value;
}

bool remove_value(LinkedList *list, int value){
    if(list != NULL && list->head != NULL){
        Node *current = list->head;
        Node *prev = NULL;
        while(current != NULL){
            if(current->value == value){
                if(prev == NULL){
                    list->head = list->head->next;
                    if(list->head == list->tail){
                        list->tail = NULL;
                    }
                } else{
                    prev->next = current->next;
                    if(current == list->tail){
                        list->tail = NULL;
                    }
                }
                free(current);
                list->size--;
                return true;
            }
            prev = current;
            current = current->next;
        }
    }
    return false;
}

int size(LinkedList *list){
    if(list != NULL){
        return list->size;
    }
    return INT_MIN; //If list has been destroyed or failed to create, return error number
}

bool destroy(LinkedList *list){
    if(list == NULL){ //To prevent double freeing list
        return false;
    } else if(list->head != NULL){
        Node *current = list->head;
        while(current->next != NULL){
            Node *temp = current->next;
            free(current);
            current = temp;
        }
        free(current);
    }
    free(list);
    list = NULL; //list now serves as a sentinel to prevent double free
    return true;
}