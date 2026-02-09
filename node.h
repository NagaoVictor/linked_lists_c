#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int id;
    int value;
    struct node *next;
} node_t;


node_t* create_node(int id, int value){
    node_t *new_node = (node_t*)malloc(sizeof(node_t));
    if (new_node == NULL){
        perror("Malloc failed");
        exit(1);
    }
    new_node->id = id;
    new_node->value = value;
    new_node->next = NULL;
    return new_node;
}

void insert_front(node_t **head, int id, int value){
    node_t *new_node = create_node(id,value);
    new_node->next = *head;
    *head = new_node;
}

void insert_end(node_t **head, int id, int value){
    node_t *new_node = create_node(id,value);
    if (*head==NULL){
        *head = new_node;
        return;
    }

    node_t *temp = *head;
    while (temp->next != NULL){
        temp = temp->next;
    }
    temp->next =new_node;
}

void print_list(node_t *head){
    node_t *temp=head;
    while(temp!=NULL){
        printf("Node ID: %d, Node value: %c\n", temp->id, temp->value);
        temp = temp->next;
    }
}

node_t* find_node(node_t *head, int id){
    node_t *temp = head;
    while (temp!= NULL){
        if (temp->id==id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

void remove_node(node_t**head, int id){
    node_t *temp = *head;
    node_t *prev = NULL;

    while(temp!=NULL && temp->id != id){
        prev=temp;
        temp=temp->next;
    }

    if (temp==NULL) return ;

    if (prev== NULL) {
        *head = temp -> next;

    } else {
        prev -> next =temp ->next;
    }
    free(temp);
}

void free_list(node_t *head){
    node_t *temp;
    while (head != NULL){
        temp = head;
        head = head->next;
        free(temp);
    }
}