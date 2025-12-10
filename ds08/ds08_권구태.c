#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef enum { lparen, rparen, plus, minus, divide, times, mod, eos, operand } precedence;

char expr[MAX];
precedence stack[MAX];
static int isp[] = { 0, 19, 12, 12, 13, 13, 13, 0 };
static int icp[] = { 20, 19, 12, 12, 13, 13, 13, 0 };
int top = -1;


precedence get_token(char* symbol, int* n) {
	*symbol = expr[(*n)++];
	switch (*symbol) {
		case '(': return lparen;
		case ')': return rparen;
		case '+': return plus;
		case '-': return minus;
		case '/': return divide;
		case '*': return times;
		case '%': return mod;
		case '\n': return eos;
		case '\0': return eos;
		default: return operand;
	}
}

void push(precedence token_num) {
	top++;
	stack[top] = token_num;
}

precedence pop() {
	precedence return_val = stack[top];
	top--;
	return return_val;
}

void print_token(precedence token_num) {
	switch (token_num) {
		case plus:   printf("+"); break;
		case minus:  printf("-"); break;
		case times:  printf("*"); break;
		case divide: printf("/"); break;
		case mod:    printf("%%"); break; 
	}
}

int main() {
	char symbol;
	precedence token;

	int n = 0;
	top++;
	stack[0] = eos;

	FILE* fp;
	fopen_s(&fp, "in.txt", "r");
	fgets(expr, MAX, fp);

	for (token = get_token(&symbol, &n); token != eos; token = get_token(&symbol, &n)) {
		if (token == operand) {
			printf("%c", symbol);
		}
		else if (token == rparen) {
			while (stack[top] != lparen) {
				print_token(pop());
			}
			pop(); 
		}
		else {
			while (isp[stack[top]] >= icp[token]) {
				print_token(pop());
			}
			push(token);
		}
	}

	while ((token = pop()) != eos) {
		print_token(token);
	}
	printf("\n");

	
	return 0;
}