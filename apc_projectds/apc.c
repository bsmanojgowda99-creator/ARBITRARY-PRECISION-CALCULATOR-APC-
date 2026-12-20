
#include "apc.h"

// Create a new node
Dlist *create_node(int digit)
{
    Dlist *newnode = malloc(sizeof(Dlist));

    if (newnode == NULL)
        return NULL;

    newnode->data = digit;
    newnode->prev = NULL;
    newnode->next = NULL;

    return newnode;
}

// Insert at last
int insert_at_last(Dlist **head, Dlist **tail, int digit)
{
    Dlist *newnode = create_node(digit);

    if (newnode == NULL)
        return 0;

    if (*head == NULL)
    {
        *head = newnode;
        *tail = newnode;
    }
    else
    {
        newnode->prev = *tail;
        (*tail)->next = newnode;
        *tail = newnode;
    }

    return 1;
}

// Display number
void display(Dlist *head)
{
    Dlist *temp = head;

    while (temp != NULL)
    {
        printf("%d", temp->data);
        temp = temp->next;
    }

    printf("\n");
}

// Delete linked list
void delete_list(Dlist **head, Dlist **tail)
{
    Dlist *temp;

    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }

    *tail = NULL;
}

// Read number
int read_number(char *num, Dlist **head, Dlist **tail)
{
    int i;

    for (i = 0; num[i] != '\0'; i++)
    {
        if (num[i] < '0' || num[i] > '9')
        {
            delete_list(head, tail);
            return 0;
        }

        if (!insert_at_last(head, tail, num[i] - '0'))
        {
            delete_list(head, tail);
            return 0;
        }
    }

    if (i == 0)
        return 0;

    return 1;
}

// Compare two numbers
int compare(Dlist *head1, Dlist *head2)
{
    Dlist *temp1 = head1;
    Dlist *temp2 = head2;

    int count1 = 0, count2 = 0;

    while (temp1 != NULL)
    {
        count1++;
        temp1 = temp1->next;
    }

    while (temp2 != NULL)
    {
        count2++;
        temp2 = temp2->next;
    }

    if (count1 > count2)
        return 1;

    if (count1 < count2)
        return -1;

    temp1 = head1;
    temp2 = head2;

    while (temp1 != NULL)
    {
        if (temp1->data > temp2->data)
            return 1;

        if (temp1->data < temp2->data)
            return -1;

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 0;
}
