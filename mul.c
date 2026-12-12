#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1;
    node *temp2 = tail2;

    node *headP = NULL;
    node *tailP = NULL;

    node *headS = NULL;
    node *tailS = NULL;

    int carry, count = 0;

    while (temp2 != NULL)
    {
        int digit2 = temp2->data;
        carry = 0;

        temp1 = tail1;

        // Generate one partial product
        while (temp1 != NULL)
        {
            int product = (temp1->data * digit2) + carry;

            int digit = product % 10;
            carry = product / 10;

            if (insert_first(&headP, &tailP, digit) == FAILURE)
                goto memory_error;

            temp1 = temp1->prev;
        }

        if (carry != 0)
        {
            if (insert_first(&headP, &tailP, carry) == FAILURE)
                goto memory_error;
        }

        // Append zeros according to position
        for (int i = 0; i < count; i++)
        {
            if (insert_last(&headP, &tailP, 0) == FAILURE)
                goto memory_error;
        }

        // Add partial product to previous result
        addition(tailP, *tailR, &headS, &tailS);

        delete_list(&headP, &tailP);
        delete_list(headR, tailR);

        *headR = headS;
        *tailR = tailS;

        headP = NULL;
        tailP = NULL;
        headS = NULL;
        tailS = NULL;

        count++;
        temp2 = temp2->prev;
    }

    remove_pre_zeros(headR);
    return;

memory_error:
    printf("Memory allocation failed in multiplication\n");
    delete_list(&headP, &tailP);
    delete_list(&headS, &tailS);
    delete_list(headR, tailR);
}