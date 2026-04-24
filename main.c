#include "header.h"

/**
 * main - Entry point of the big number calculator
 * @argc: Number of command line arguments
 * @argv: Array of command line arguments
 *
 * This program performs arithmetic operations (+, -, *, /)
 * on arbitrarily large numbers using doubly linked lists.
 *
 * Usage:
 *   ./calc <number1> <operator> <number2>
 * Example:
 *   ./calc 123 + 456
 *
 * Return:
 *   SUCCESS (0) if the program runs successfully
 *   FAILURE (-1) if there are invalid arguments
 */
int main(int argc, char *argv[])
{
    // ===== Step 1: Validate command line arguments =====
    if (validate(argc, argv) == FAILURE)
    {
        printf("Invalid command line arguments\n");
        printf("Usage: %s <number1> <operator> <number2>\n", argv[0]);
        printf("Operators: + - * /\n");
        printf("Example: %s 123 + 456\n", argv[0]);
        return FAILURE;
    }

    // ===== Step 2: Initialize doubly linked list pointers =====
    Dlist *head1 = NULL, *tail1 = NULL;  // List for first number
    Dlist *head2 = NULL, *tail2 = NULL;  // List for second number
    Dlist *res_h = NULL, *res_t = NULL;  // List for result

    // ===== Step 3: Convert input strings to linked lists =====
    convert(argv[1], &head1, &tail1);  // Convert first number
    convert(argv[3], &head2, &tail2);  // Convert second number

    // ===== Step 4: Perform the requested arithmetic operation =====
    switch (argv[2][0])
    {
        case '+': // Addition
            add(head1, head2, &res_h, &res_t);
            print_list(res_h);
            break;

        case '-': // Subtraction
            if (compare(head1, head2) >= 0)
            {
                // number1 >= number2
                Dlist *t1 = tail1;
                Dlist *t2 = tail2;
                subtract(t1, t2, &res_h, &res_t);
                print_list(res_h);
            }
            else
            {
                // number1 < number2 → result will be negative
                Dlist *t1 = tail2;
                Dlist *t2 = tail1;
                subtract(t1, t2, &res_h, &res_t);
                printf("-");
                print_list(res_h);
            }
            break;

        case '*': // Multiplication
            multiply(head1, head2, &res_h, &res_t);
            print_list(res_h);
            break;

        case '/': // Division (1 decimal precision)
            division_with_decimal(head1, head2);
            break;

        default: // Invalid operator
            printf("Invalid operator\n");
            return FAILURE;
    }

    // ===== Step 5: Print newline at the end =====
    printf("\n");

    return SUCCESS;
}
