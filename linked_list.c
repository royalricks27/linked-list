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
    LinkedList *list = malloc(sizeof(LinkedList));
    if(list != NULL){
        list->head = NULL;
        list->tail = NULL;
        list->size = 0;
        return list;
    }
    return NULL;
}

bool prepend(LinkedList *list, int value){
    Node *new_node = malloc(sizeof(Node));
    if(list != NULL && new_node != NULL){
        new_node->value = value;
        new_node->next = list->head;
        if(list->head != NULL && list->tail == NULL){
            list->tail = list->head;
        }
        list->head = new_node;
        list->size++;
        return true;
    }else{
        free(new_node);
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
        free(new_node);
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
                if(current == list->head){
                    list->head = list->head->next;
                    if(list->head == list->tail){
                        list->tail = NULL;
                    }
                } else if(current == list->tail){
                    list->tail = prev;
                    list->tail->next = NULL;
                    if(list->tail == list->head){
                        list->tail = NULL;
                        list->head->next = NULL;
                    }
                    
                } else{
                    prev->next = current->next;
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

bool find_value(LinkedList *list, int value){
    if(list != NULL && list->head != NULL){
        Node *current = list->head;
        while(current->value != value && current->next != NULL){
            current = current->next;
        }
        if(current->value == value){
            return true;
        }
    }
    return false;
}

void print_list(LinkedList *list){
    if(list != NULL){
        if(list->head == NULL){
            printf("%p: <empty>\n", (void *)list);
        } else{
            printf("%p: ", (void *)list);
            Node *current = list->head;
            while(current->next != NULL){
                printf("%d -> ", current->value);
                current = current->next;
            }
            printf("%d\n", current->value);
        }
    } else{
        printf("Error: NULL pointer\n");
    }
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
    return true;
}