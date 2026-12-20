#include "apc.h"

// Insert node at beginning
int insert_at_beginning(Dlist **head, Dlist **tail, int digit)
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
        newnode->next = *head;
        (*head)->prev = newnode;
        *head = newnode;
    }

    return 1;
}

// Add two linked lists
int add_lists(Dlist *head1, Dlist *tail1,
              Dlist *head2, Dlist *tail2,
              Dlist **headR, Dlist **tailR)
{
    int sum, carry = 0;

    *headR = NULL;
    *tailR = NULL;

    while (tail1 != NULL || tail2 != NULL || carry != 0)
    {
        sum = carry;

        if (tail1 != NULL)
        {
            sum += tail1->data;
            tail1 = tail1->prev;
        }

        if (tail2 != NULL)
        {
            sum += tail2->data;
            tail2 = tail2->prev;
        }

        if (!insert_at_beginning(headR, tailR, sum % 10))
        {
            delete_list(headR, tailR);
            return 0;
        }

        carry = sum / 10;
    }

    return 1;
}

// Multiplication operation
int multiplication(Dlist *head1, Dlist *head2,
                   Dlist **headR, Dlist **tailR)
{
    Dlist *temp1, *temp2;

    Dlist *pHead = NULL, *pTail = NULL;
    Dlist *sHead = NULL, *sTail = NULL;

    int product, carry = 0;
    int digit, shift = 0, i;

    *headR = NULL;
    *tailR = NULL;

    // Start from last digit of second number
    temp2 = head2;

    while (temp2->next != NULL)
        temp2 = temp2->next;

    while (temp2 != NULL)
    {
        temp1 = head1;

        while (temp1->next != NULL)
            temp1 = temp1->next;

        carry = 0;

        // Multiply each digit
        while (temp1 != NULL)
        {
            product = temp1->data * temp2->data + carry;

            digit = product % 10;
            carry = product / 10;

            if (!insert_at_beginning(&pHead, &pTail, digit))
                goto error;

            temp1 = temp1->prev;
        }

        // Insert remaining carry
        if (carry != 0)
        {
            if (!insert_at_beginning(&pHead, &pTail, carry))
                goto error;
        }

        // Add zeros according to position
        for (i = 0; i < shift; i++)
        {
            if (!insert_at_last(&pHead, &pTail, 0))
                goto error;
        }

        // Add partial result to final result
        if (!add_lists(*headR, *tailR,
                       pHead, pTail,
                       &sHead, &sTail))
            goto error;

        // Free old temporary lists
        delete_list(headR, tailR);
        delete_list(&pHead, &pTail);

        // Store new result
        *headR = sHead;
        *tailR = sTail;

        sHead = NULL;
        sTail = NULL;

        temp2 = temp2->prev;
        shift++;
    }

    // Remove leading zeros
    while (*headR != NULL &&
           (*headR)->data == 0 &&
           (*headR)->next != NULL)
    {
        Dlist *temp = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp);
    }

    return 1;

error:
    delete_list(&pHead, &pTail);
    delete_list(&sHead, &sTail);
    delete_list(headR, tailR);

    return 0;
}
