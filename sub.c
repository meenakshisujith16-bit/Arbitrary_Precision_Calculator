
#include "apc.h"

void subtraction(node *tail1, node *tail2,
                 node **headR, node **tailR)
{
    int borrow = 0;
    int val1, val2;

    while (tail1 != NULL)
    {
        val1 = tail1->data;
        val2 = (tail2 != NULL) ? tail2->data : 0;

        val1 = val1 - val2 - borrow;

        if (val1 < 0)
        {
            val1 = val1 + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        if (insert_first(headR, tailR, val1) == FAILURE)
        {
            printf("Memory allocation failed\n");
            delete_list(headR, tailR);
            return;
        }

        tail1 = tail1->prev;

        if (tail2 != NULL)
        {
            tail2 = tail2->prev;
        }
    }

    remove_pre_zeros(headR);
}