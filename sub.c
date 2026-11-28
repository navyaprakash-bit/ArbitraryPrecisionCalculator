#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
	// Borrow variable

	int borrow = 0;
	//make the resultant list NULL/ EMPTY

	*headR = NULL;
	*tailR = NULL;

	// find the heads of both input lists

	node *head1 = tail1;
	node *head2 = tail2;

	while( head1 != NULL && head1 -> prev != NULL)
	{
		head1 = head1 -> prev;
	}

	while(head2 != NULL && head2-> prev != NULL)
	{
		head2 = head2 -> prev;
	}

	// compare the numbers before subtracting


	int cmp = compare_list(head1, head2);

	if(cmp == SAME)
	{
		insert_first(headR, tailR, 0);
		return;
	}

	// if operand 1 is smaller , swp the tails

	int negative = 0;

	if( cmp == OPERAND2)
	{
		node *temp = tail1;
		tail1 = tail2;
		tail2 = temp;
		negative = 1;
	}



	//Declare a temp variable to preserve the tail, to avoid losing the previous links

	node *temp1 = tail1;
	node *temp2 = tail2;

	//Traverse upto each node and subtract the elements

	while( temp1 != NULL)
	{
		int chunk1 = temp1 -> data;
		int chunk2 = 0;


		if(temp2 != NULL)
		{
			chunk2 = temp2 -> data;
			temp2 = temp2 -> prev;
		}

		// calculate the differnce
		int diff = chunk1 - borrow - chunk2;

		//compare the diff value 
		if(diff < 0)
		{
			diff += CHUNK_BASE;
			borrow = 1;
		}
		else
		{
			borrow = 0;
		}

		if( insert_first(headR, tailR, diff) == FAILURE)
		{
			delete_list(headR, tailR);

			printf("Memory allocated has failed during subtraction\n");
			return;
		}

		temp1 = temp1 -> prev;
	}

	//remove the zeros
	remove_pre_zeros(headR);

	if(*headR == NULL)
		insert_first(headR, tailR, 0);

	// Mark the negative results using a seperate sign node

	if(negative)
		insert_first(headR, tailR, -1);
	
	// Restore the result tail pointer
	*tailR = *headR;

	while(*tailR != NULL && (*tailR) -> next != NULL)
		*tailR = ( *tailR) -> next;
}


