#include "apc.h"

static int count_decimal_places(const char *str)
{
	const char *dot = strchr(str, '.');

	if (dot == NULL)
		return 0;

	return (int)strlen(dot + 1);
}
int main(int argc, char *argv[])
{

	//Declare all the pointers to NULL, to indicate its empty
	node *head1 = NULL, *tail1 = NULL;
	node *head2 = NULL, *tail2 = NULL;
	node *headR = NULL, *tailR = NULL;

	//Check if the operand and operator order is correct
	if (cla_validation(argc, argv) == FAILURE)
		return FAILURE;

	//operator
	char oper = argv[2][0];
	int base_is_negative = (argv[1][0] == '-');

	int scale1 = count_decimal_places(argv[1]);
	int scale2 = count_decimal_places(argv[3]);
	int result_scale = (scale1 > scale2) ? scale1 : scale2;

	// Create the list of operands
	create_list(argv[1], &head1, &tail1);
	create_list(argv[3], &head2, &tail2);

	// remove leading zeros
	remove_pre_zeros(&head1);
	remove_pre_zeros(&head2);

	//User operation menu
	switch (oper)
	{

		case '+':
			multiply_by_power10(&head1, &tail1, result_scale - scale1);
			multiply_by_power10(&head2, &tail2, result_scale - scale2);

			if (base_is_negative == (argv[3][0] == '-'))
			{
				addition(tail1, tail2, &headR, &tailR);

				if (base_is_negative &&
						headR != NULL &&
						!(headR->data == 0 && headR->next == NULL))
				{
					insert_first(&headR, &tailR, -1);
				}
			}
			else if (base_is_negative)
			{
				subtraction(tail2, tail1, &headR, &tailR);
			}
			else
			{
				subtraction(tail1, tail2, &headR, &tailR);
			}
			break;

		case '-':
			multiply_by_power10(&head1, &tail1, result_scale - scale1);
			multiply_by_power10(&head2, &tail2, result_scale - scale2);

			if (base_is_negative != (argv[3][0] == '-'))
			{
				addition(tail1, tail2, &headR, &tailR);

				if (base_is_negative &&
						headR != NULL &&
						!(headR->data == 0 && headR->next == NULL))
				{
					insert_first(&headR, &tailR, -1);
				}
			}
			else if (base_is_negative)
			{
				subtraction(tail2, tail1, &headR, &tailR);
			}
			else
			{
				subtraction(tail1, tail2, &headR, &tailR);
			}
			break;

		case 'x':
		case 'X':
		case '*':
			    multiply_by_power10(&head1, &tail1, result_scale - scale1);
                    multiply_by_power10(&head2, &tail2, result_scale - scale2);

                    multiplication(tail1, tail2, &headR, &tailR);
                    result_scale = scale1 + scale2;

                    /* Apply the sign when exactly one operand is negative */
                    if (headR != NULL &&
                        (base_is_negative != (argv[3][0] == '-')) &&
                        !(headR->data == 0 && headR->next == NULL))
                    {
                            insert_first(&headR, &tailR, -1);
                    }
			break;

		case '/':
			  /* Scale division to calculate 6 decimal places */
                        multiply_by_power10(&head1, &tail1, 6 + scale2);
                        multiply_by_power10(&head2, &tail2, scale1);

                        division(head1, head2, &headR, &tailR);
                        result_scale = 6;

                        /* Apply the sign to the quotient */
                        if (headR != NULL &&
                            (base_is_negative != (argv[3][0] == '-')) &&
                            !(headR->data == 0 && headR->next == NULL))
                        {
                                insert_first(&headR, &tailR, -1);
                        }

			break;


		case '%':
			   multiply_by_power10(&head1, &tail1, result_scale - scale1);
                        multiply_by_power10(&head2, &tail2, result_scale - scale2);
                        modulus(head1, head2, &headR, &tailR);

                        /* Apply the sign of the first operand */
                        if (base_is_negative &&
                            headR != NULL &&
                            !(headR->data == 0 && headR->next == NULL))
                        {
                                insert_first(&headR, &tailR, -1);
                        }
			break;
		case '^':
			if (argv[3][0] == '-')
			{
				int exponent = 0;
				node *temp = head2;

				while (temp != NULL)
				{
					if (exponent > (1000000 - temp->data) / CHUNK_BASE)
					{
						printf("Exponent is too large\n");
						break;
					}

					exponent = exponent * CHUNK_BASE + temp->data;
					temp = temp->next;
				}

				if (temp != NULL)
					break;	

				if (exponent == 0)
					{
						power(head1, head2, &headR, &tailR);
						result_scale = 0;
						break;
					}

				if (head1 == NULL ||
						(head1->data == 0 && head1->next == NULL))
				{
					printf("Error: zero cannot have a negative exponent\n");
					break;
				}

				node *poweredHead = NULL;
				node *poweredTail = NULL;
				node *oneHead = NULL;
				node *oneTail = NULL;

				power(head1, head2, &poweredHead, &poweredTail);

				if (poweredHead == NULL)
					break;

				if (insert_first(&oneHead, &oneTail, 1) == FAILURE)
				{
					delete_list(&poweredHead, &poweredTail);
					printf("Memory allocation failed\n");
					break;
				}

				int decimal_places = 6 + scale1 * exponent;

				multiply_by_power10(&oneHead, &oneTail, decimal_places);

				division(oneHead, poweredHead, &headR, &tailR);

				delete_list(&oneHead, &oneTail);
				delete_list(&poweredHead, &poweredTail);

				result_scale = 6;

				if (base_is_negative && exponent % 2 != 0)
					insert_first(&headR, &tailR, -1);
				break;
			}		
			power(head1, head2, &headR, &tailR);

			if (scale1 > 0)
			{
				int exponent = 0;
				node *temp = head2;

				while (temp != NULL)
				{
					exponent = exponent * CHUNK_BASE + temp->data;
					temp = temp->next;
				}

				result_scale = scale1 * exponent;
			}
			else
			{
				result_scale = 0;
			}

			if (base_is_negative && tail2 != NULL &&
					tail2->data % 2 != 0)
			{
				insert_first(&headR, &tailR, -1);
			}

			break;
		default:
			printf("Unsupported operator\n");
			delete_list(&head1, &tail1);
			delete_list(&head2, &tail2);
			return FAILURE;
	}

	if (headR != NULL)
	{
		if (headR->data == -1)
		{
			printf("-");
			print_decimal_list(headR->next, result_scale);
		}
		else
		{
			print_decimal_list(headR, result_scale);
		}
	}
	// delete all the list

	delete_list(&head1, &tail1);
	delete_list(&head2, &tail2);
	delete_list(&headR, &tailR);

	return SUCCESS;
}

