#include "header.h"

/* ================= Validation ================= */

/**
 * validate - Validates command line arguments for the calculator
 * @argc: Number of arguments
 * @argv: Array of argument strings
 *
 * Checks:
 *   - Exactly 3 arguments are provided (number1, operator, number2)
 *   - Both numbers contain only digits
 *   - Operator is one of '+', '-', '*', '/'
 *
 * Return: SUCCESS (0) if valid, FAILURE (-1) otherwise
 */
int validate(int argc, char *argv[])
{
    if (argc != 4)
        return FAILURE;

    for (int i = 0; argv[1][i]; i++)
        if (!isdigit(argv[1][i])) 
            return FAILURE;

    for (int i = 0; argv[3][i]; i++)
        if (!isdigit(argv[3][i])) 
            return FAILURE;

    if (strlen(argv[2]) != 1)
        return FAILURE;

    if (strchr("+-*/", argv[2][0]) == NULL)
        return FAILURE;

    return SUCCESS;
}

/* ================= Doubly Linked List Helpers ================= */

/**
 * insert_last - Inserts a digit at the end of a doubly linked list
 * @head: Pointer to head of the list
 * @tail: Pointer to tail of the list
 * @digit: Digit to insert
 *
 * Allocates memory for a new node and appends it to the list.
 */
void insert_last(Dlist **head, Dlist **tail, int digit)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (!new)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
    
    new->digit = digit;
    new->next = NULL;
    new->prev = *tail;

    if (*tail)
        (*tail)->next = new;
    else
        *head = new;

    *tail = new;
}

/**
 * convert - Converts a string number to a doubly linked list
 * @str: Input string number
 * @head: Pointer to head of list
 * @tail: Pointer to tail of list
 */
void convert(char *str, Dlist **head, Dlist **tail)
{
    for (int i = 0; str[i]; i++)
        insert_last(head, tail, str[i] - '0');
}

/**
 * print_list - Prints the number stored in a linked list
 * @head: Head of the list
 */
void print_list(Dlist *head)
{
    if (!head)
    {
        printf("0");
        return;
    }

    while (head)
    {
        printf("%d", head->digit);
        head = head->next;
    }
}

/**
 * remove_leading_zeros - Removes unnecessary leading zeros from a number
 * @head: Pointer to head of the list
 */
void remove_leading_zeros(Dlist **head)
{
    while (*head && (*head)->digit == 0 && (*head)->next)
    {
        Dlist *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}

/**
 * reverse - Reverses a doubly linked list
 * @head: Pointer to head of the list
 */
void reverse(Dlist **head)
{
    Dlist *temp = NULL;
    Dlist *current = *head;
    
    while (current)
    {
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev;
    }
    
    if (temp)
        *head = temp->prev;
}

/**
 * compare - Compares two numbers represented as linked lists
 * @h1: Head of first number
 * @h2: Head of second number
 *
 * Return:
 *   >0 if h1 > h2
 *   0  if h1 == h2
 *   <0 if h1 < h2
 */
int compare(Dlist *h1, Dlist *h2)
{
    int l1 = 0, l2 = 0;
    for (Dlist *t = h1; t; t = t->next) l1++;
    for (Dlist *t = h2; t; t = t->next) l2++;

    if (l1 != l2)
        return l1 - l2;

    while (h1 && h2)
    {
        if (h1->digit != h2->digit)
            return h1->digit - h2->digit;
        h1 = h1->next;
        h2 = h2->next;
    }
    return 0;
}

/* ================= Arithmetic Operations ================= */

/**
 * add - Adds two numbers represented as linked lists
 * @h1: Head of first number
 * @h2: Head of second number
 * @rh: Pointer to head of result
 * @rt: Pointer to tail of result
 */
void add(Dlist *h1, Dlist *h2, Dlist **rh, Dlist **rt)
{
    int carry = 0;
    reverse(&h1);
    reverse(&h2);

    while (h1 || h2 || carry)
    {
        int sum = carry;
        if (h1) { sum += h1->digit; h1 = h1->next; }
        if (h2) { sum += h2->digit; h2 = h2->next; }

        insert_last(rh, rt, sum % 10);
        carry = sum / 10;
    }
    reverse(rh);
}

/**
 * subtract - Subtracts two numbers represented as linked lists
 * @t1: Tail of first number
 * @t2: Tail of second number
 * @rh: Pointer to head of result
 * @rt: Pointer to tail of result
 */
void subtract(Dlist *t1, Dlist *t2, Dlist **rh, Dlist **rt)
{
    int borrow = 0;
    while (t1)
    {
        int d1 = t1->digit - borrow;
        int d2 = t2 ? t2->digit : 0;

        if (d1 < d2) { d1 += 10; borrow = 1; }
        else borrow = 0;

        insert_last(rh, rt, d1 - d2);
        t1 = t1->prev;
        if (t2) t2 = t2->prev;
    }
    reverse(rh);
    remove_leading_zeros(rh);
}

/**
 * multiply - Multiplies two numbers represented as linked lists
 * @h1: Head of first number
 * @h2: Head of second number
 * @rh: Pointer to head of result
 * @rt: Pointer to tail of result
 */
void multiply(Dlist *h1, Dlist *h2, Dlist **rh, Dlist **rt)
{
    // Handle multiplication by zero
    if ((h1->digit == 0 && !h1->next) || (h2->digit == 0 && !h2->next))
    {
        insert_last(rh, rt, 0);
        return;
    }

    int len1 = 0, len2 = 0;
    Dlist *temp;

    for (temp = h1; temp; temp = temp->next) len1++;
    for (temp = h2; temp; temp = temp->next) len2++;

    int num1[len1], num2[len2];
    temp = h1;
    for (int i = 0; i < len1; i++, temp = temp->next) num1[i] = temp->digit;
    temp = h2;
    for (int i = 0; i < len2; i++, temp = temp->next) num2[i] = temp->digit;

    int result[len1 + len2];
    memset(result, 0, sizeof(result));

    for (int i = len1 - 1; i >= 0; i--)
        for (int j = len2 - 1; j >= 0; j--)
        {
            int mul = num1[i] * num2[j];
            int pos = i + j + 1;
            int sum = mul + result[pos];
            result[pos] = sum % 10;
            result[pos - 1] += sum / 10;
        }

    int start = 0;
    while (start < len1 + len2 - 1 && result[start] == 0) start++;

    for (int i = start; i < len1 + len2; i++) insert_last(rh, rt, result[i]);
}

/**
 * division_with_decimal - Divides two numbers with 1 decimal precision
 * @h1: Head of dividend
 * @h2: Head of divisor
 *
 * Prints the result directly. Handles division by zero.
 */
void division_with_decimal(Dlist *h1, Dlist *h2)
{
    if (!h2 || (h2->digit == 0 && !h2->next))
    {
        printf("Error: Division by zero\n");
        exit(FAILURE);  // Stop program
    }


    Dlist *rem_h = NULL, *rem_t = NULL;
    Dlist *quo_h = NULL, *quo_t = NULL;
    Dlist *curr = h1;

    // Integer part
    while (curr)
    {
        insert_last(&rem_h, &rem_t, curr->digit);
        remove_leading_zeros(&rem_h);

        int q = 0;
        while (compare(rem_h, h2) >= 0)
        {
            Dlist *rh = NULL, *rt = NULL;
            Dlist *rem_tail = rem_h; while (rem_tail->next) rem_tail = rem_tail->next;
            Dlist *h2_tail = h2; while (h2_tail->next) h2_tail = h2_tail->next;
            subtract(rem_tail, h2_tail, &rh, &rt);
            rem_h = rh; rem_t = rt;
            q++;
        }
        insert_last(&quo_h, &quo_t, q);
        curr = curr->next;
    }

    remove_leading_zeros(&quo_h);
    print_list(quo_h);

    // Decimal part (1 digit)
    if (rem_h && !(rem_h->digit == 0 && !rem_h->next))
    {
        printf(".");
        insert_last(&rem_h, &rem_t, 0);
        remove_leading_zeros(&rem_h);

        int q = 0;
        while (compare(rem_h, h2) >= 0)
        {
            Dlist *rh = NULL, *rt = NULL;
            Dlist *rem_tail = rem_h; while (rem_tail->next) rem_tail = rem_tail->next;
            Dlist *h2_tail = h2; while (h2_tail->next) h2_tail = h2_tail->next;
            subtract(rem_tail, h2_tail, &rh, &rt);
            rem_h = rh; rem_t = rt;
            q++;
        }
        printf("%d", q);
    }
}
