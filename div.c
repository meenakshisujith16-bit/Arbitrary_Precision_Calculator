
#include "apc.h"

// Check whether a list represents zero
static int is_zero(node *head)
{
    while (head != NULL)
    {
        if (head->data != 0)
            return 0;

        head = head->next;
    }

    return 1;
}

void division(node *head1, node *head2,
              node **headR, node **tailR)
{
    node *remHead = NULL, *remTail = NULL;
    node *tempHead = NULL, *tempTail = NULL;
    node *divisorTail = head2;
    node *temp = head1;

    int count;

    // Check division by zero
    if (is_zero(head2))
    {
        printf("Error: Division by zero\n");
        return;
    }

    // Find divisor tail
    while (divisorTail->next != NULL)
    {
        divisorTail = divisorTail->next;
    }

    // Traverse dividend digit by digit
    while (temp != NULL)
    {
        // Bring down the next digit
        if (remHead == NULL)
        {
            if (insert_last(&remHead, &remTail, temp->data) == FAILURE)
                goto memory_error;
        }
        else if (remHead->data == 0 && remHead->next == NULL)
        {
            remHead->data = temp->data;
        }
        else
        {
            if (insert_last(&remHead, &remTail, temp->data) == FAILURE)
                goto memory_error;
        }

        count = 0;

        // Repeated subtraction
        while (compare_list(remHead, head2) != OPERAND2)
        {
            subtraction(remTail, divisorTail,
                        &tempHead, &tempTail);

            if (tempHead == NULL)
                goto memory_error;

            // Replace old remainder
            delete_list(&remHead, &remTail);

            remHead = tempHead;
            remTail = tempTail;

            tempHead = NULL;
            tempTail = NULL;

            count++;
        }

        // Insert quotient digit only once
        if (insert_last(headR, tailR, count) == FAILURE)
            goto memory_error;

        // Move to next dividend digit
        temp = temp->next;
    }

    // Remove leading zeros from quotient
    remove_pre_zeros(headR);

    // Free temporary lists
    delete_list(&remHead, &remTail);

    return;

memory_error:

    printf("Memory allocation failed in division\n");

    delete_list(&remHead, &remTail);
    delete_list(&tempHead, &tempTail);
    delete_list(headR, tailR);
}
