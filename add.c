
#include "apc.h"

void addition(node *tail1, node *tail2,
              node **headR, node **tailR)
{
    int carry = 0;

    while (tail1 != NULL || tail2 != NULL)
    {
        int sum = carry;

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

        carry = sum / 10;
        int digit = sum % 10;

        // Insert calculated digit at the front
        if (insert_first(headR, tailR, digit) == FAILURE)
        {
            printf("Memory allocation failed in addition()\n");
            delete_list(headR, tailR);
            return;
        }
    }

    // Handle remaining carry
    if (carry)
    {
        if (insert_first(headR, tailR, carry) == FAILURE)
        {
            printf("Memory allocation failed in addition()\n");
            delete_list(headR, tailR);
            return;
        }
    }

    // Remove leading zeros
    remove_pre_zeros(headR);
}
