#ifndef HEADER_H
#define HEADER_H

// ===== Standard Libraries =====
#include <stdio.h>   // printf, etc.
#include <stdlib.h>  // malloc, free, exit
#include <ctype.h>   // isdigit
#include <string.h>  // strlen, strchr, memset

// ===== Return Status Codes =====
#define SUCCESS 0   // Operation succeeded
#define FAILURE -1  // Operation failed

// ===== Doubly Linked List Node =====
typedef struct node
{
    int digit;          // Single digit of the number
    struct node *prev;  // Pointer to previous node
    struct node *next;  // Pointer to next node
} Dlist;

/* ================= Validation ================= */

/**
 * validate - Validates command line arguments
 * @argc: Argument count
 * @argv: Argument vector
 *
 * Checks if the number of arguments is correct,
 * if the numbers contain only digits, and if the operator
 * is one of '+', '-', '*', or '/'.
 *
 * Return: SUCCESS if valid, FAILURE otherwise
 */
int validate(int argc, char *argv[]);

/* ================= Conversion ================= */

/**
 * convert - Converts a string of digits to a doubly linked list
 * @str: Input number as string
 * @head: Pointer to head of the list
 * @tail: Pointer to tail of the list
 */
void convert(char *str, Dlist **head, Dlist **tail);

/* ================= DLL Utilities ================= */

/**
 * insert_last - Inserts a digit at the end of a doubly linked list
 * @head: Pointer to head of the list
 * @tail: Pointer to tail of the list
 * @digit: Digit to insert
 */
void insert_last(Dlist **head, Dlist **tail, int digit);

/**
 * print_list - Prints the number stored in a doubly linked list
 * @head: Pointer to the head of the list
 */
void print_list(Dlist *head);

/**
 * remove_leading_zeros - Removes leading zeros from a list
 * @head: Pointer to the head of the list
 */
void remove_leading_zeros(Dlist **head);

/**
 * compare - Compares two numbers stored as linked lists
 * @h1: Head of first number
 * @h2: Head of second number
 *
 * Return:
 *   >0 if h1 > h2
 *   0  if h1 == h2
 *   <0 if h1 < h2
 */
int compare(Dlist *h1, Dlist *h2);

/**
 * reverse - Reverses a doubly linked list
 * @head: Pointer to the head of the list
 */
void reverse(Dlist **head);

/* ================= Arithmetic Operations ================= */

/**
 * add - Adds two numbers represented as linked lists
 * @h1: Head of first number
 * @h2: Head of second number
 * @rh: Pointer to head of result
 * @rt: Pointer to tail of result
 */
void add(Dlist *h1, Dlist *h2, Dlist **rh, Dlist **rt);

/**
 * subtract - Subtracts two numbers represented as linked lists
 * @t1: Tail of first number
 * @t2: Tail of second number
 * @rh: Pointer to head of result
 * @rt: Pointer to tail of result
 */
void subtract(Dlist *t1, Dlist *t2, Dlist **rh, Dlist **rt);

/**
 * multiply - Multiplies two numbers represented as linked lists
 * @h1: Head of first number
 * @h2: Head of second number
 * @rh: Pointer to head of result
 * @rt: Pointer to tail of result
 */
void multiply(Dlist *h1, Dlist *h2, Dlist **rh, Dlist **rt);

/**
 * division_with_decimal - Divides two numbers with 1 decimal precision
 * @h1: Head of dividend
 * @h2: Head of divisor
 *
 * Prints the result directly.
 * Handles division by zero.
 */
void division_with_decimal(Dlist *h1, Dlist *h2);

#endif // HEADER_H
