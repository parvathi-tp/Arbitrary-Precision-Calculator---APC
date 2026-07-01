#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include <unistd.h>
#include "main.h"
//#include<std>
// Head and tail for first number
	int delay = 50000; // Delay in microseconds (100ms)


Dlist * h1 = NULL;
Dlist * t1 = NULL;

// Head and tail for second number
Dlist * h2 = NULL;
Dlist * t2 = NULL;

// Head and tail for result
Dlist * h3 = NULL;
Dlist * t3 = NULL;

int main(int argc , char * argv[])
{
	system("clear");
	if(argc != 4 )
	{
		printf(RED"ERROR : Provide input as <operand1> <operator> <operand2> \n\n\n\n"RESET);
		printf(YELLOW"INFO :  Eg -> %s 5 + 3\n"RESET,argv[0]);
		return 0;
	}
	if(strlen(argv[2]) != 1)
	{
		printf(RED"ERROR : INVALID OPERATOR USED!!!\n"RESET);
		printf(YELLOW"INFO : OPERATORS ARE : + , - , X , / \n\n\n\n"RESET);
		return 0;
	}
	
	int operand_1sign = 1;
	int operand_2sign = 1;

	if(argv[1][0] == '-') //if 1st operand is negative
	{
		operand_1sign = -1; //if the sign is -1
		argv[1]++; //skip the sign
	}

	if(argv[3][0] == '-') //if the second operand is negative
	{
		operand_2sign = -1; //if the sign is -1
		argv[3]++; //skip the sign
	}

	

	
	//Operand 1 (First Number):
	char * operand_1 = argv[1];
	if(store_operand(operand_1,&h1,&t1)== FAILURE)
	{
		return 0;
	}

	//Operator:
	char operator = argv[2][0];

	//Operand 2 (Second Number): 
	char * operand_2 = argv[3];
	//printf("oper1 1 : %s\n",operand_1);
    //printf("oper 2 : %s\n",operand_2);
	if(store_operand(operand_2,&h2,&t2)==FAILURE)
	{
		return 0;
	}

	char * neg_num = (operand_1sign == -1) ? (operand_1) : (operand_2);
	char * pos_num = (operand_1sign == -1) ? (operand_2) : (operand_1);

	//printf("%s\n",neg_num);
    //printf("%s\n",pos_num);

	
	printf(RED"\n\n\n\n\t\t\t\t\t    _____________________________________\n");
	printf("\t\t\t\t\t   |                                    |\n");
	printf("\t\t\t\t\t   |                                    |\n");
	printf("\t\t\t\t\t   |                                    |\n"RESET);
	//Operand 1 (First Number):
    printf(RED"\t\t\t\t\t   |\t\t"RESET);
	if(operand_1sign == -1)
	{
		printf("-");
	}
	printf(BOLD" ");
    print_list(h1);

	printf(" %c ", operator);

	//Operand 2 (Second Number): 
	if(operand_2sign == -1)
	{
		printf("-");
	}
    print_list(h2);
	printf(" = ");

		switch(operator)
		{
			case '+' : 
				   //printf("\nINFO: Performing addition of the two operands.\n");
				    if(operand_1sign == operand_2sign)
					{
						addition(&h1,&t1,&h2,&t2,&h3,&t3);
						if(operand_1sign == -1)
						{
							printf("-");
						}
					}
					else
					{
						subtraction(&h1,&t1,&h2,&t2,&h3,&t3,argv);
						if(is_operand_larger(neg_num,pos_num) == SUCCESS)
						{
							printf("-");
						}
					}
				    break;
			case '-' :
				   if(operand_1sign ==  1 && operand_2sign == 1)
					{
						subtraction(&h1,&t1,&h2,&t2,&h3,&t3,argv);
						if((is_operand_larger(operand_1,operand_2))==FAILURE)
						{
							printf("-");
						}
						/*if(operand_1sign == -1)
						{
							if((is_operand_larger(neg_num,pos_num) == SUCCESS))
							{
								printf("-");
							}
						}*/
					}
					else if(operand_1sign == -1 && operand_2sign == -1)
					{
						subtraction(&h1,&t1,&h2,&t2,&h3,&t3,argv);
						/*if((is_operand_larger(operand_1,operand_2))==FAILURE)
						{
							printf("-");
						}*/
						if(operand_1sign == -1)
						{
							if((is_operand_larger(neg_num,pos_num) == SUCCESS))
							{
								printf("-");
							}
						}
					}
					else 
					{
						addition(&h1,&t1,&h2,&t2,&h3,&t3);
						if(operand_1sign == -1 && is_operand_larger(neg_num,pos_num) == SUCCESS)
						{
							printf("-");
						}
					}
				   
				   break;	
			case 'x' : 
					multiplication(&h1,&t1,&h2,&t2,&h3,&t3);
					if(operand_1sign != operand_2sign)
					{
						printf("-");
					}
					break;
			
			case '/' :
					division(&h1,&t1,&h2,&t2,&h3,&t3,argv,operator);
					if(operand_1sign != operand_2sign)
					{
						printf("-");
					}
					break;
			case '%' :
					division(&h1,&t1,&h2,&t2,&h3,&t3,argv,operator);
					break;
			default:
        			printf("ERROR: Unsupported operator '%c'.\n", operator);
        			return FAILURE;
		}
	print_list(h3);
	printf(" "RESET);
	//printf("       |");

	printf(RED"\n\t\t\t\t\t   --------------------------------------\n"RESET);
	printf(RED"\t\t\t\t\t   |                                    |\n"RESET);

	
	draw_boxed_calculator();
}

	
