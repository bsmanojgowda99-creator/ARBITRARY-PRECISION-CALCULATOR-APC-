#include "apc.h"

/* Check whether a number is zero */
static int check_zero(Dlist *head)
{
    while (head != NULL)
    {
        if (head->data != 0)
            return 0;

        head = head->next;
    }

    return 1;
}

/* Find the last node */
static Dlist *get_tail(Dlist *head)
{
    if (head == NULL)
        return NULL;

    while (head->next != NULL)
        head = head->next;

    return head;
}

/* Insert digit at beginning */
static int insert_begin(Dlist **head, Dlist **tail, int digit)
{
    Dlist *new = create_node(digit);

    if (new == NULL)
        return 0;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        new->next = *head;
        (*head)->prev = new;
        *head = new;
    }

    return 1;
}

/* Remove leading zeros */
static void remove_zeros(Dlist **head, Dlist **tail)
{
    while (*head != NULL && (*head)->data == 0 &&
           (*head)->next != NULL)
    {
        Dlist *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }

    if (*head == NULL)
        *tail = NULL;
}

/* Subtract b from a. Assumes a >= b. */
static int subtract_numbers(Dlist *a, Dlist *b,
                            Dlist **result, Dlist **resultTail)
{
    int borrow = 0;
    int digit;

    *result = NULL;
    *resultTail = NULL;

    while (a != NULL)
    {
        digit = a->data - borrow;

        if (b != NULL)
        {
            digit = digit - b->data;
            b = b->prev;
        }

        if (digit < 0)
        {
            digit = digit + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        if (!insert_begin(result, resultTail, digit))
        {
            delete_list(result, resultTail);
            return 0;
        }

        a = a->prev;
    }

    remove_zeros(result, resultTail);

    return 1;
}

/* Division operation */
int division(Dlist *head1, Dlist *head2,
             Dlist **headR, Dlist **tailR)
{
    Dlist *remHead = NULL;
    Dlist *remTail = NULL;

    Dlist *tempHead = NULL;
    Dlist *tempTail = NULL;

    Dlist *divisorTail;
    Dlist *p;

    int quotientDigit;

    *headR = NULL;
    *tailR = NULL;

    /* Division by zero */
    if (check_zero(head2))
    {
        printf("Error: Division by zero\n");
        return 0;
    }

    divisorTail = get_tail(head2);

    /* Process dividend digits */
    p = head1;

    while (p != NULL)
    {
        /* Bring down one digit */
        if (!insert_at_last(&remHead, &remTail, p->data))
            goto error;

        remove_zeros(&remHead, &remTail);

        quotientDigit = 0;

        /* Find quotient digit */
        while (compare(remHead, head2) >= 0)
        {
            if (!subtract_numbers(remTail, divisorTail,
                                  &tempHead, &tempTail))
                goto error;

            delete_list(&remHead, &remTail);

            remHead = tempHead;
            remTail = tempTail;

            tempHead = NULL;
            tempTail = NULL;

            quotientDigit++;
        }

        /* Store quotient digit */
        if (!insert_at_last(headR, tailR, quotientDigit))
            goto error;

        p = p->next;
    }

    remove_zeros(headR, tailR);

    delete_list(&remHead, &remTail);

    return 1;

error:
    delete_list(&remHead, &remTail);
    delete_list(&tempHead, &tempTail);
    delete_list(headR, tailR);

    return 0;
}

