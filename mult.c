#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
	*headR = NULL;
	*tailR = NULL;

	if (tail1 == NULL || tail2 == NULL)
	{
		insert_first(headR, tailR, 0);
		return;
	}

	/* Count the digits in both operands */
	int len1 = 0, len2 = 0;
	node *temp = tail1;

	while (temp != NULL)
	{
		len1++;
		temp = temp->prev;
	}

	temp = tail2;

	while (temp != NULL)
	{
		len2++;
		temp = temp->prev;
	}

	/* Allocate space for the multiplication result */
	int *result = calloc(len1 + len2, sizeof(int));

	if (result == NULL)
	{
		printf("Memory allocation failed during multiplication\n");
		return;
	}

	/* Multiply digit by digit, starting from the right */
	int i = 0;
	node *num1 = tail1;

	while (num1 != NULL)
	{
		int carry = 0;
		int j = 0;
		node *num2 = tail2;

		while (num2 != NULL)
		{
			long long product = ( long long)num1->data * num2->data
				+ result[i + j] + carry;

			result[i + j] = (int) (product % CHUNK_BASE);
			carry = product / CHUNK_BASE;

			num2 = num2->prev;
			j++;
		}

		result[i + j] += carry;

		num1 = num1->prev;
		i++;
	}

	/* Remove leading zeros */
	int k = len1 + len2 - 1;

	while (k > 0 && result[k] == 0)
		k--;

	while (k >= 0)
	{
		if (insert_last(headR, tailR, result[k]) == FAILURE)
		{
			delete_list(headR, tailR);
			printf("Memory allocation failed during multiplication\n");
			free(result);
			return;
		}

		k--;
	}

	free(result);
}


/* Calculate base raised to a non-negative integer exponent */
void power(node *head1, node *head2,
		node **headR, node **tailR)
{
	*headR = NULL;
	*tailR = NULL;

	if (head1 == NULL || head2 == NULL)
		return;

	/* Convert the exponent from chunks to an integer. */
	long long exponent = 0;
	node *temp = head2;

	while (temp != NULL)
	{
		if (exponent > (100000000LL - temp->data) / CHUNK_BASE)
		{
			printf("Exponent is too large\n");
			return;
		}

		exponent = exponent * CHUNK_BASE + temp->data;
		temp = temp->next;
	}

	/* Start with result = 1. */
	if (insert_first(headR, tailR, 1) == FAILURE)
	{
		printf("Memory allocation failed during power\n");
		return;
	}

	for (long long i = 0; i < exponent; i++)
	{
		node *newHead = NULL;
		node *newTail = NULL;
		node *baseTail = head1;
		while (baseTail->next != NULL)
			baseTail = baseTail->next;

		/* Multiply the current result by the base. */
		multiplication(baseTail, *tailR,
				&newHead, &newTail);

		if (newHead == NULL)
		{
			delete_list(headR, tailR);
			return;
		}

		delete_list(headR, tailR);
		*headR = newHead;
		*tailR = newTail;
	}
}

