#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;
} Dlist;

Dlist *create_node(int digit);

int insert_at_last(Dlist **head, Dlist **tail, int digit);

void display(Dlist *head);

void delete_list(Dlist **head, Dlist **tail);

int read_number(char *num, Dlist **head, Dlist **tail);

int compare(Dlist *head1, Dlist *head2);

int addition(Dlist *head1, Dlist *head2,
             Dlist **headR, Dlist **tailR);

int subtraction(Dlist *head1, Dlist *head2,
                Dlist **headR, Dlist **tailR);

int multiplication(Dlist *head1, Dlist *head2,
                   Dlist **headR, Dlist **tailR);

int division(Dlist *head1, Dlist *head2,
             Dlist **headR, Dlist **tailR);

#endif
