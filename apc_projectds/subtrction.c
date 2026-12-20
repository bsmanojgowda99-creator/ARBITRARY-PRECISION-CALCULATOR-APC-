
#include "apc.h"

int subtraction(Dlist *head1, Dlist *head2,
                Dlist **headR, Dlist **tailR)
{
    Dlist *temp1, *temp2, *newnode;
    int borrow = 0, digit1, digit2, digit;
    int result;

    *headR = NULL;
    *tailR = NULL;

    // Compare both numbers
    result = compare(head1, head2);

    // Select the greater number for subtraction
    if (result >= 0)
    {
        temp1 = head1;
        temp2 = head2;
    }
    else
    {
        temp1 = head2;
        temp2 = head1;

    }

    // Move to last digit
    while (temp1->next != NULL)
        temp1 = temp1->next;

    while (temp2->next != NULL)
        temp2 = temp2->next;

    // Subtract from right to left
    while (temp1 != NULL)
    {
        digit1 = temp1->data - borrow;
        digit2 = 0;

        if (temp2 != NULL)
        {
            digit2 = temp2->data;
            temp2 = temp2->prev;
        }

        if (digit1 < digit2)
        {
            digit1 += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        digit = digit1 - digit2;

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

        temp1 = temp1->prev;
    }

    // Remove leading zeros
    while (*headR != NULL &&
           (*headR)->data == 0 &&
           (*headR)->next != NULL)
    {
        newnode = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(newnode);
    }

    return 1;
}
