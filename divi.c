#include "apc.h"

/* Compare two positive numbers represented as chunks. */
static int compare_numbers(node *a, node *b)
{
    int len_a = list_len(a);
    int len_b = list_len(b);

    if (len_a > len_b)
        return 1;
    if (len_a < len_b)
        return -1;

    while (a != NULL && b != NULL)
    {
        if (a->data > b->data)
            return 1;
        if (a->data < b->data)
            return -1;

        a = a->next;
        b = b->next;
    }

    return 0;
}

/* Check whether a number is zero. */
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

/* Subtract b from a, assuming a >= b. */
static void subtract_numbers(node *a, node *b,
                             node **headR, node **tailR)
{
    int borrow = 0;

    *headR = NULL;
    *tailR = NULL;

    while (a != NULL && a->next != NULL)
        a = a->next;

    while (b != NULL && b->next != NULL)
        b = b->next;

    while (a != NULL)
    {
        int chunk = a->data - borrow;

        if (b != NULL)
            chunk -= b->data;

        if (chunk < 0)
        {
            chunk += CHUNK_BASE;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        if (insert_first(headR, tailR, chunk) == FAILURE)
        {
            delete_list(headR, tailR);
            printf("Memory allocation failed during subtraction\n");
            return;
        }

        a = a->prev;

        if (b != NULL)
            b = b->prev;
    }

    remove_pre_zeros(headR);

    if (*headR == NULL)
        insert_first(headR, tailR, 0);
}

/* Integer division: result is the quotient. */
void division(node *head1, node *head2,
              node **headR, node **tailR)
{
    *headR = NULL;
    *tailR = NULL;

    if (head1 == NULL || head2 == NULL)
        return;

    if (is_zero(head2))
    {
        printf("Error: division by zero\n");
        return;
    }

    node *remainder = NULL;
    node *remainder_tail = NULL;
    node *current = head1;

    while (current != NULL)
    {
        /* Bring down the next chunk. */
        if (remainder == NULL || is_zero(remainder))
        {
            delete_list(&remainder, &remainder_tail);
        }

        if (insert_last(&remainder, &remainder_tail,
                        current->data) == FAILURE)
        {
            delete_list(&remainder, &remainder_tail);
            delete_list(headR, tailR);
            printf("Memory allocation failed during division\n");
            return;
        }

        int quotient_chunk = 0;

        /* Find this quotient chunk by repeated subtraction. */
        while (compare_numbers(remainder, head2) >= 0)
        {
            node *new_head = NULL;
            node *new_tail = NULL;

            subtract_numbers(remainder, head2,
                             &new_head, &new_tail);

            if (new_head == NULL)
            {
                delete_list(&remainder, &remainder_tail);
                delete_list(headR, tailR);
                return;
            }

            delete_list(&remainder, &remainder_tail);
            remainder = new_head;
            remainder_tail = new_tail;

            quotient_chunk++;
        }

        if (insert_last(headR, tailR, quotient_chunk) == FAILURE)
        {
            delete_list(&remainder, &remainder_tail);
            delete_list(headR, tailR);
            printf("Memory allocation failed during division\n");
            return;
        }

        current = current->next;
    }

    remove_pre_zeros(headR);

    if (*headR == NULL)
        insert_first(headR, tailR, 0);

    /* Restore the result tail pointer. */
    *tailR = *headR;

    while (*tailR != NULL && (*tailR)->next != NULL)
        *tailR = (*tailR)->next;

    delete_list(&remainder, &remainder_tail);
}

/* Calculate remainder: head1 % head2. */
void modulus(node *head1, node *head2,
             node **headR, node **tailR)
{
    *headR = NULL;
    *tailR = NULL;

    if (head1 == NULL || head2 == NULL)
        return;

    if (is_zero(head2))
    {
        printf("Error: division by zero\n");
        return;
    }

    node *remainder = NULL;
    node *remainder_tail = NULL;
    node *current = head1;

    while (current != NULL)
    {
        if (remainder == NULL || is_zero(remainder))
            delete_list(&remainder, &remainder_tail);

        if (insert_last(&remainder, &remainder_tail,
                        current->data) == FAILURE)
        {
            delete_list(&remainder, &remainder_tail);
            printf("Memory allocation failed during modulus\n");
            return;
        }

        while (compare_numbers(remainder, head2) >= 0)
        {
            node *new_head = NULL;
            node *new_tail = NULL;

            subtract_numbers(remainder, head2,
                             &new_head, &new_tail);

            if (new_head == NULL)
            {
                delete_list(&remainder, &remainder_tail);
                return;
            }

            delete_list(&remainder, &remainder_tail);
            remainder = new_head;
            remainder_tail = new_tail;
        }

        current = current->next;
    }

    if (remainder == NULL)
        insert_first(&remainder, &remainder_tail, 0);

    remove_pre_zeros(&remainder);

    *headR = remainder;
    *tailR = remainder_tail;

    while (*tailR != NULL && (*tailR)->next != NULL)
        *tailR = (*tailR)->next;
}

