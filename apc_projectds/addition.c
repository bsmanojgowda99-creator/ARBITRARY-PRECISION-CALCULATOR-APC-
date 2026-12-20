#include "apc.h"

int addition(Dlist *head1, Dlist *head2,
             Dlist **headR, Dlist **tailR)
{
    Dlist *temp1 = head1;
    Dlist *temp2 = head2;
    Dlist *newnode;

    int sum, carry = 0, digit;

    // Move to the last node of first number
    while (temp1->next != NULL)
    {
        temp1 = temp1->next;
    }

    // Move to the last node of second number
    while (temp2->next != NULL)
    {
        temp2 = temp2->next;
    }

    // Addition from right to left
    while (temp1 != NULL || temp2 != NULL || carry != 0)
    {
        sum = carry;

        if (temp1 != NULL)
        {
            sum = sum + temp1->data;
            temp1 = temp1->prev;
        }

        if (temp2 != NULL)
        {
            sum = sum + temp2->data;
            temp2 = temp2->prev;
        }

        digit = sum % 10;
        carry = sum / 10;

        newnode = create_node(digit);

        if (newnode == NULL)
        {
            delete_list(headR, tailR);
            return 0;
        }

        // Insert result at beginning
        if (*headR == NULL)
        {
            *headR = newnode;
            *tailR = newnode;
        }
        else
        {
            newnode->next = *headR;
            (*headR)->prev = newnode;
            *headR = newnode;
        }
    }

    return 1;
}
