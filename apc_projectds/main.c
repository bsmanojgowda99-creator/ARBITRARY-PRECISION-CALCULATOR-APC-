#include "apc.h"

int main(int argc, char *argv[])
{
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;

    char *num1, *num2;
    char op;

    int sign1 = 1, sign2 = 1;
    int resultSign = 1;
    int cmp, success = 0;

    /* Check command line arguments */
    if (argc != 4)
    {
        printf("Usage: ./a.out number1 operator number2\n");
        return 1;
    }

    num1 = argv[1];
    num2 = argv[3];
    op = argv[2][0];

    /* Validate operator */
    if (argv[2][1] != '\0' ||
        (op != '+' && op != '-' && op != 'x' && op != '/'))
    {
        printf("Invalid operator\n");
        return 1;
    }

    /* Read first number sign */
    if (*num1 == '-')
    {
        sign1 = -1;
        num1++;
    }
    else if (*num1 == '+')
    {
        num1++;
    }

    /* Read second number sign */
    if (*num2 == '-')
    {
        sign2 = -1;
        num2++;
    }
    else if (*num2 == '+')
    {
        num2++;
    }

    /* Check empty numbers */
    if (*num1 == '\0' || *num2 == '\0')
    {
        printf("Invalid number\n");
        goto cleanup;
    }

    /* Remove leading zeros */
    while (*num1 == '0' && num1[1] != '\0')
        num1++;

    while (*num2 == '0' && num2[1] != '\0')
        num2++;

    /* Convert first number into linked list */
    if (!read_number(num1, &head1, &tail1))
    {
        printf("Invalid first number\n");
        goto cleanup;
    }

    /* Convert second number into linked list */
    if (!read_number(num2, &head2, &tail2))
    {
        printf("Invalid second number\n");
        goto cleanup;
    }

    /* Compare both numbers */
    cmp = compare(head1, head2);

    /* ADDITION */
    if (op == '+')
    {
        if (sign1 == sign2)
        {
            resultSign = sign1;
            success = addition(head1, head2, &headR, &tailR);
        }
        else if (cmp >= 0)
        {
            resultSign = sign1;
            success = subtraction(head1, head2, &headR, &tailR);
        }
        else
        {
            resultSign = sign2;
            success = subtraction(head2, head1, &headR, &tailR);
        }
    }

    /* SUBTRACTION */
    else if (op == '-')
    {
        if (sign1 != sign2)
        {
            resultSign = sign1;
            success = addition(head1, head2, &headR, &tailR);
        }
        else if (cmp >= 0)
        {
            resultSign = sign1;
            success = subtraction(head1, head2, &headR, &tailR);
        }
        else
        {
            resultSign = -sign1;
            success = subtraction(head2, head1, &headR, &tailR);
        }
    }

    /* MULTIPLICATION */
    else if (op == 'x')
    {
        resultSign = sign1 * sign2;
        success = multiplication(head1, head2, &headR, &tailR);
    }

    /* DIVISION */
    else if (op == '/')
    {
        resultSign = sign1 * sign2;
        success = division(head1, head2, &headR, &tailR);
    }

    /* Display result */
    if (success)
    {
        printf("Result: ");

        /* Do not print minus for zero */
        if (resultSign < 0 &&
            !(headR->data == 0 && headR->next == NULL))
        {
            printf("-");
        }

        display(headR);
    }
    else if (op != '/')
    {
        printf("Operation failed\n");
    }

cleanup:

    /* Free allocated memory */
    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);

    return 0;
}
