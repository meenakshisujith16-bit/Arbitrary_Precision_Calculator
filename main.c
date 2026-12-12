/*
Documentation:

Name        : Meenakshi Sujith
Student id  : 26018_105
Batch id    : 26018D
Start Date  : 13-11-2026
End Date    : 23-11-2026
Description : Arbitrary Precision Calculator (APC)


PROJECT DESCRIPTION:

* The Arbitrary Precision Calculator (APC) is a command-line application developed using C programming.
* It performs arithmetic operations on large integers beyond the limits of standard integer data types.
* The project uses a Doubly Linked List (DLL) to store each digit of the operands in separate nodes.
* The application supports addition, subtraction, multiplication and division of large numbers.
* The project demonstrates the use of command-line arguments, structures, pointers, dynamic memory allocation, linked list operations and arithmetic algorithms.
* It also handles positive and negative operands, input validation, leading zeros and division-by-zero errors.


FUNCTIONS USED:

cla_validation() :
→ Validates the command-line arguments, checks the operator and verifies the operands for valid digits and sign placement.

create_list() :
→ Converts the given operand string into a doubly linked list by storing each digit in a separate node.

insert_first() :
→ Creates and inserts a new node at the beginning of the doubly linked list.

insert_last() :
→ Creates and inserts a new node at the end of the doubly linked list.

delete_list() :
→ Deletes all the nodes from the linked list and frees the allocated memory.

print_list() :
→ Displays the digits stored in the linked list.

list_len() :
→ Calculates the number of nodes present in the linked list.

compare_list() :
→ Compares two linked lists based on their lengths and digit values to determine which operand is greater.

remove_pre_zeros() :
→ Removes unnecessary leading zeros from the linked list while preserving at least one zero node.

addition() :
→ Performs addition of two large numbers using digit-by-digit addition and carry propagation.

subtraction() :
→ Performs subtraction of two large numbers using digit-by-digit subtraction and borrow handling.

multiplication() :
→ Performs multiplication of two large numbers using partial products and carry propagation.

division() :
→ Performs integer division using the long division method by processing the dividend digit by digit, repeatedly subtracting the divisor to calculate each quotient digit.


FILES USED:

main.c :
→ Handles command-line arguments, operand signs, arithmetic operation selection, function calls and result display.

apc.c :
→ Contains command-line validation, operand conversion, linked list utility functions, list comparison and leading-zero removal.

add.c :
→ Contains the implementation of the addition operation.

sub.c :
→ Contains the implementation of the subtraction operation.

mul.c :
→ Contains the implementation of the multiplication operation.

div.c :
→ Contains the implementation of the division operation using the long division algorithm.

apc.h :
→ Defines the structures, macros, constants and function declarations shared by the project.


SUPPORTED OPERATIONS:

Addition (+) :
→ Performs addition of two large integers.

Subtraction (-) :
→ Performs subtraction of two large integers.

Multiplication (*, x, X) :
→ Performs multiplication of two large integers.

Division (/) :
→ Performs integer division and returns the quotient.


SAMPLE OUTPUT:

Command:
./apc 123456789 + 987654321

Result: 1111111110


Command:
./apc 1000 - 275

Result: 725


Command:
./apc 123 "*" 45

Result: 5535

Command:
./apc 1234 / 12

Result: 102


Command:
./apc -100 + 50

Result: -50


Command:
./apc 100 / 0

Error: Division by zero

*/


#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL;
    node *head2 = NULL, *tail2 = NULL;
    node *headR = NULL, *tailR = NULL;

    int sign1 = 1;
    int sign2 = 1;
    int sign_flag = 0;

    // Step 1: Validate command-line arguments
    if (cla_validation(argc, argv) == FAILURE)
    {
        return FAILURE;
    }

    // Step 2: Extract operand signs
    if (argv[1][0] == '-')
        sign1 = -1;

    if (argv[3][0] == '-')
        sign2 = -1;

    // Step 3: Create linked lists without negative signs
    create_list(argv[1] + (sign1 == -1), &head1, &tail1);
    create_list(argv[3] + (sign2 == -1), &head2, &tail2);

    // Check whether list creation succeeded
    if (head1 == NULL || head2 == NULL)
    {
        printf("Memory allocation failed\n");
        delete_list(&head1, &tail1);
        delete_list(&head2, &tail2);
        return FAILURE;
    }

    // Step 4: Remove leading zeros
    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    // Normalize negative zero
    if (head1->data == 0 && head1->next == NULL)
        sign1 = 1;

    if (head2->data == 0 && head2->next == NULL)
        sign2 = 1;

    // Step 5: Identify operator
    char oper = argv[2][0];

    // Effective sign of second operand for subtraction
    int effective_sign2 = sign2;

    if (oper == '-')
        effective_sign2 = -sign2;

    // Step 6: Perform arithmetic operation
    switch (oper)
    {
        case '+':
        case '-':
        {
            if (sign1 == effective_sign2)
            {
                // Same signs: perform addition
                addition(tail1, tail2, &headR, &tailR);

                if (sign1 == -1)
                    sign_flag = 1;
            }
            else
            {
                // Different signs: perform subtraction
                int cmp = compare_list(head1, head2);

                if (cmp == SAME)
                {
                    insert_first(&headR, &tailR, 0);
                    sign_flag = 0;
                }
                else if (cmp == OPERAND1)
                {
                    subtraction(tail1, tail2, &headR, &tailR);

                    if (sign1 == -1)
                        sign_flag = 1;
                }
                else
                {
                    subtraction(tail2, tail1, &headR, &tailR);

                    if (effective_sign2 == -1)
                        sign_flag = 1;
                }
            }
            break;
        }

        case '*':
        case 'x':
        case 'X':
        {
            multiplication(tail1, tail2, &headR, &tailR);

            if (sign1 != sign2)
                sign_flag = 1;

            break;
        }

        case '/':
        {
            // Check division by zero
            if (head2->data == 0 && head2->next == NULL)
            {
                printf("Error: Division by zero\n");

                delete_list(&head1, &tail1);
                delete_list(&head2, &tail2);

                return FAILURE;
            }

            division(head1, head2, &headR, &tailR);

            if (sign1 != sign2)
                sign_flag = 1;

            break;
        }

        default:
            printf("Invalid operator\n");

            delete_list(&head1, &tail1);
            delete_list(&head2, &tail2);

            return FAILURE;
    }

    // Step 7: Print result
    printf("Result: ");

    if (sign_flag &&
        !(headR != NULL &&
          headR->data == 0 &&
          headR->next == NULL))
    {
        printf("-");
    }

    print_list(headR);
    printf("\n");

    // Step 8: Free allocated memory
    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);

    return SUCCESS;
}
