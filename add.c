#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
	//Declare a carry variable

	int carry = 0;

	//Declare the head and tail pointers of the result list to NULL,to indicate the resultant list is empty;

	*headR = NULL;
	*tailR = NULL;

	//Create two temproary pointers to preserve the tail as we add right to left 

	node *temp1 = tail1;
	node *temp2 = tail2;

	// Traverse each node upto NULL, when carry is not zero i.e when we dont have carry-over

	while(temp1 != NULL || temp2 != NULL || carry != 0)
	{
		long long sum = carry;

		// Add the data all together, and move backwards
		if(temp1 != NULL)
		{
			sum += temp1 -> data;
			temp1 = temp1 -> prev;
		}

		// do the same for the second list too

		if(temp2 != NULL)
		{
			sum += temp2 -> data;
			temp2 = temp2 -> prev;
		}

		int chunk  = (int) (sum % CHUNK_BASE);

		carry = (int) ( sum / CHUNK_BASE);

		if(insert_first(headR, tailR, chunk) == FAILURE)
		{
			delete_list(headR, tailR);
			printf("Memory allocation failed during addition\n");
			return;
		}
	}
}
