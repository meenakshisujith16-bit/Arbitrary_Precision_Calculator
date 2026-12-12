
#include "apc.h"

int insert_first(node **head, node **tail, int data)
{
    // Allocate memory for new node
    node *new = malloc(sizeof(node));

    if (new == NULL)
    {
        return FAILURE;
    }

    // Initialize new node
    new->data = data;
    new->prev = NULL;
    new->next = *head;

    // If list is not empty
    if (*head != NULL)
    {
        (*head)->prev = new;
    }

    // Update head
    *head = new;

    // If list was empty, update tail also
    if (*tail == NULL)
    {
        *tail = new;
    }

    return SUCCESS;
}



int delete_list(node **head, node **tail)
{
    node *temp = *head;

    while (temp != NULL)
    {
        *head = temp->next;
        free(temp);
        temp = *head;
    }

    *tail = NULL;

    return SUCCESS;
}



void remove_pre_zeros(node **head)
{
    while (*head && (*head)->data == 0 && (*head)->next)
    {
        node *temp = *head;

        *head = (*head)->next;

        (*head)->prev = NULL;

        free(temp);
    }
}


int insert_last(node **head, node **tail, int data)
{
    // Allocate memory for new node
    node *new = malloc(sizeof(node));

    if (new == NULL)
    {
        return FAILURE;
    }

    // Initialize new node
    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    // If list is empty
    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*tail)->next = new;
        *tail = new;
    }

    return SUCCESS;
}


int cla_validation(int argc, char *argv[])
{
    // Check argument count
    if (argc != 4)
    {
        printf("Usage: ./apc operand1 operator operand2\n");
        return FAILURE;
    }

    // Validate operator
    if (strcmp(argv[2], "+") != 0 &&
        strcmp(argv[2], "-") != 0 &&
        strcmp(argv[2], "*") != 0 &&
        strcmp(argv[2], "x") != 0 &&
        strcmp(argv[2], "X") != 0 &&
        strcmp(argv[2], "/") != 0)
    {
        printf("Invalid operator\n");
        return FAILURE;
    }

    // Validate first operand
    int i = 0;

    if (argv[1][i] == '-')
        i++;

    if (argv[1][i] == '\0')
    {
        printf("Invalid first operand\n");
        return FAILURE;
    }

    for (; argv[1][i] != '\0'; i++)
    {
        if (argv[1][i] < '0' || argv[1][i] > '9')
        {
            printf("Invalid first operand\n");
            return FAILURE;
        }
    }

    // Validate second operand
    i = 0;

    if (argv[3][i] == '-')
        i++;

    if (argv[3][i] == '\0')
    {
        printf("Invalid second operand\n");
        return FAILURE;
    }

    for (; argv[3][i] != '\0'; i++)
    {
        if (argv[3][i] < '0' || argv[3][i] > '9')
        {
            printf("Invalid second operand\n");
            return FAILURE;
        }
    }

    // Check division by zero
    if (strcmp(argv[2], "/") == 0)
    {
        i = (argv[3][0] == '-') ? 1 : 0;

        while (argv[3][i] == '0')
            i++;

        if (argv[3][i] == '\0')
        {
            printf("Error: Division by zero\n");
            return FAILURE;
        }
    }

    return SUCCESS;
}





void create_list(char *opr, node **head, node **tail)
{
    int i = 0;

    // Remove leading zeros
    while (opr[i] == '0' && opr[i + 1] != '\0')
    {
        i++;
    }

    // Convert each character into integer digit
    while (opr[i] != '\0')
    {
        int digit = opr[i] - '0';

        if (insert_last(head, tail, digit) == FAILURE)
        {
            printf("Memory allocation failed\n");
            delete_list(head, tail);
            return;
        }

        i++;
    }
}



void print_list(node *head)
{
    if (head == NULL)
    {
        printf("0\n"); //Empty list represents 0
        return;
    }

    node *temp = head;

    while (temp != NULL)
    {
        printf("%d", temp->data);
        temp = temp->next;
    }
}


int list_len(node *head)
{
    int count = 0;

    node *temp = head;

    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }

    return count;
}



int compare_list(node *head1, node *head2)
{
    int len1 = list_len(head1);
    int len2 = list_len(head2);

    // Compare lengths first
    if (len1 > len2)
    {
        return OPERAND1;
    }
    else if (len1 < len2)
    {
        return OPERAND2;
    }

    // If lengths are equal, compare digit by digit
    node *temp1 = head1;
    node *temp2 = head2;

    while (temp1 != NULL && temp2 != NULL)
    {
        if (temp1->data > temp2->data)
        {
            return OPERAND1;
        }
        else if (temp1->data < temp2->data)
        {
            return OPERAND2;
        }

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return SAME;
}



