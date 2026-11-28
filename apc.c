#include "apc.h"
// Function definitions


int cla_validation(int argc, char *argv[])
{
	if (argc != 4)
	{
		printf("Usage: ./apc operand1 operator operand2\n");
		return FAILURE;
	}

	if (strlen(argv[2]) != 1)
	{
		printf("Invalid operator\n");
		return FAILURE;
	}

	char oper = argv[2][0];

	if (oper != '+' && oper != '-' &&
			oper != 'x' && oper != 'X' &&
			oper != '*' && oper != '/' &&
			oper != '%' && oper != '^')
	{
		printf("Invalid operator\n");
		return FAILURE;
	}

	for (int i = 1; i <= 3; i += 2)
	{
		char *str = argv[i];
		int j = 0;
		int digit_count = 0;
		int dot_count = 0;

		if (str[j] == '+' || str[j] == '-')
			j++;

		for (; str[j] != '\0'; j++)
		{
			if (str[j] >= '0' && str[j] <= '9')
			{
				digit_count++;
			}
			else if (str[j] == '.')
			{
				dot_count++;

				if (dot_count > 1)
				{
					printf("Invalid operand\n");
					return FAILURE;
				}
			}
			else
			{
				printf("Invalid operand\n");
				return FAILURE;
			}
		}

		if (digit_count == 0)
		{
			printf("Invalid operand\n");
			return FAILURE;
		}
	}

	return SUCCESS;
}


int insert_first(node **head, node **tail, int data)
{
	// Create a pointer pointing to new node

	node *new = malloc(sizeof(node));

	// Check if the memory is allocated if not return failure
	if (new == NULL)
		return FAILURE;

	//Update the links 
	new->data = data;
	new->prev = NULL;
	new->next = *head;

	//Check if the node is the first node if its then update the head 
	if (*head == NULL)
	{
		*head = new;
		*tail = new;
	}
	else // else insert at head
	{
		(*head)->prev = new;
		*head = new;
	}

	return SUCCESS;
}

int insert_last(node **head, node **tail, int data)
{
	// Create a new pointer pointing to the new node, and check if the memory allocated
	node *new = malloc(sizeof(node));

	if (new == NULL)
		return FAILURE; //if not allocated return failure

	// Update the links
	new->data = data;
	new->next = NULL;
	new->prev = *tail;

	// Check if the node is single node
	if (*tail == NULL)
	{
		*head = new;
		*tail = new;
	}
	else // update the tail with new 
	{
		(*tail)->next = new;
		*tail = new;
	}

	return SUCCESS;
}
int delete_list( node **head, node **tail)
{
	//Take a temporary pointer to preserve the actual head 
	node *temp = *head;

	//Traverse upto null, go to each node and free the node one by one upto null
	while( temp != NULL)
	{
		node *next = temp -> next;
		free(temp);
		temp = next;
	}

	// Update the head and tail pointer to NULL to indicate the list is empty
	*head = NULL;
	*tail = NULL;

	return SUCCESS;
}

void print_list( node *head)
{
	// Take a temporary pointer to preserve the head pointer
	node *temp = head;

	//Traverse the list one by one , print its data and move to next node, Untill it reaches NULL 

	if (temp == NULL)
	{
		printf("0\n");
		return;
	}

	/* Print the first chunk without leading zeros */
	printf("%d", temp->data);
	temp = temp->next;

	/* Print every remaining chunk with four digits */
	while (temp != NULL)
	{
		printf("%0*d", (int)CHUNK_DIGITS, temp->data);
		temp = temp->next;
	}
	// print a newline 

	printf("\n");

}


void create_list(char *opr, node **head, node **tail)
{
	*head = NULL;
	*tail = NULL;

	int start = 0;
	int end;
	int chunk;

	/* Skip an optional sign */
	if (opr[0] == '+' || opr[0] == '-')
		start = 1;

	int len = strlen(opr);

	/* Process digits from right to left, ignoring the decimal point */
	end = len;

	while (end > start)
	{
		chunk = 0;
		int place = 1;
		int digits_in_chunk = 0;

		while (end > start && (size_t)digits_in_chunk < CHUNK_DIGITS)
		{
			end--;

			if (opr[end] == '.')
				continue;

			chunk += (opr[end] - '0') * place;
			place *= 10;
			digits_in_chunk++;
		}

		if (insert_first(head, tail, chunk) == FAILURE)
		{
			delete_list(head, tail);
			printf("Memory allocation failed\n");
			return;
		}
	}

	if (*head == NULL)
		insert_last(head, tail, 0);

	remove_pre_zeros(head);
}

int list_len( node *head)
{
	int count = 0;

	node *temp = head;

	/* Count each node */

	while( temp != NULL)
	{
		count++;
		temp = temp -> next;
	}
	return count;
}

int compare_list(node *head1, node *head2)
{
	//Declare two variables to store length of operands

	int len1 = list_len(head1);
	int len2 = list_len(head2);

	//Compare each of the lens and assign its operand priority
	if( len1 > len2)
	{
		return OPERAND1;
	}
	else if( len2 > len1)
	{
		return OPERAND2;
	}

	node *temp1 = head1;
	node *temp2 = head2;

	// Traverse both the lists upto NULL to find the lengths of the each list to determine which should be the first operand

	while( temp1 != NULL && temp2 != NULL)
	{
		//if the data of the first list is greater make it the first operand

		if(temp1 -> data  > temp2 -> data )
		{
			return OPERAND1;
		}
		//If the data of the second length is greater , make it the first operand
		else if (temp2 -> data  > temp1 -> data)
		{
			return OPERAND2;
		}

		temp1 = temp1 -> next;
		temp2 = temp2 -> next;
	}


	return SAME;
}

void remove_pre_zeros( node **head)
{
	// Check if its not the first node and the data of the node is zero

	while( *head != NULL && (*head)-> data == 0 && (*head) -> next != NULL)
	{
		node *temp = *head;

		*head = (*head) -> next;
		(*head) -> prev = NULL;
		free(temp);
	}
}


void multiply_by_power10(node **head, node **tail, int digits)
{
	if (*head == NULL || digits <= 0)
		return;

	int groups = digits / CHUNK_DIGITS;
	int remainder = digits % CHUNK_DIGITS;

	/* Multiplying by CHUNK_BASE appends a zero chunk */
	for (int i = 0; i < groups; i++)
		insert_last(head, tail, 0);

	/* Multiply remaining chunks by 10^remainder */
	int multiplier = 1;
	for (int i = 0; i < remainder; i++)
		multiplier *= 10;

	int carry = 0;
	node *temp = *tail;

	while (temp != NULL)
	{
		long long value = (long long)temp->data * multiplier + carry;
		temp->data = (int)(value % CHUNK_BASE);
		carry = (int)(value / CHUNK_BASE);
		temp = temp->prev;
	}

	if (carry > 0)
		insert_first(head, tail, carry);
}


void print_decimal_list(node *head, int scale)
{
	if (head == NULL)
	{
		printf("0\n");
		return;
	}

	char digits[10000];
	int length = 0;
	node *temp = head;

	/* Convert the linked-list chunks into a digit string */
	while (temp != NULL)
	{
		int value = temp->data;
		char chunk[CHUNK_DIGITS + 1];
		int count = 0;

		do
		{
			chunk[count++] = (char)('0' + value % 10);
			value /= 10;
		} while (value > 0);

		/* Pad every chunk except the first to CHUNK_DIGITS */
		if (temp != head)
		{
			while ((size_t)count < CHUNK_DIGITS)
				chunk[count++] = '0';
		}

		while (count > 0 && length < (int)sizeof(digits) - 1)
			digits[length++] = chunk[--count];

		temp = temp->next;
	}

	digits[length] = '\0';

	if (scale <= 0)
	{
		printf("%s\n", digits);
		return;
	}

	/* Ensure there is at least one digit before the decimal point */
	while (length <= scale)
	{
		if (length >= (int)sizeof(digits) - 2)
			return;

		memmove(digits + 1, digits, (size_t)length + 1);
		digits[0] = '0';
		length++;
	}

	/* Insert the decimal point */
	int decimal_pos = length - scale;

	memmove(digits + decimal_pos + 1,
			digits + decimal_pos,
			(size_t)scale + 1);
	digits[decimal_pos] = '.';
	length++;

	/* Remove unnecessary trailing zeros after the decimal point */
	while (length > decimal_pos + 1 && digits[length - 1] == '0')
	{
		digits[length - 1] = '\0';
		length--;
	}

	if (length > 0 && digits[length - 1] == '.')
		digits[length - 1] = '\0';

	printf("%s\n", digits);
}

