#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>

typedef enum {
	VARIABLE_TYPE = 0,
	NUMBER_TYPE = 1,
	PLUS_TYPE = 2,
	MINUS_TYPE = 3,
	MULTIPLY_TYPE = 4,
	DIVIDE_TYPE = 5,
	EXPONENTIAL_TYPE = 6,
	LEFT_PARENTHESIS_TYPE = 7,
	RIGHT_PARENTHESIS_TYPE = 8,
	SINE_TYPE = 9,
	NULL_TYPE = 10,
	EOF_TYPE = 11,
} TokenType;

typedef struct {
	TokenType type;
	char value;
	int operator;
	double num_value;
} Token;

double function(double x) {
	double y = 32 * pow(x, 6) - 48 * pow(x, 4) + 18 * pow(x, 2) - 1;
	return y;
}

int get_input(char* input) {
	printf("Digite a função: ");
	char c;
	int cont = 0;
	while ((c = getchar()) != '\n') {
		if (c != 32) { // IGNORANDO ESPAÇOS (c == 32 -> c == SPACE)
			input[cont] = c;
			cont++;
		}
	}
	
	/*
	for (int i = 0; i < cont; i++) {
		printf("%d: %c\n", i + 1, input[i]);
	}
	*/
	
	return cont;
}

Token tokenizer(char* input, int* token_quantity, int* i) {
	if (isdigit(input[*i])) {
		int num_value = 0;
		while (isdigit(input[*i])) {
			*i += 1;
		}
		int aux = *i - 1;
		int num_zeros = 0;
		while (isdigit(input[aux])) {
			num_value += (input[aux] - '0') * pow(10, num_zeros);
			num_zeros += 1;
			aux -= 1;
		}

		printf("\n%d\n", num_value);
		
		*token_quantity += 1;
		return (Token) {NUMBER_TYPE, 'N', 0, num_value};
	}	

	if (isalpha(input[*i])) {
		if (input[*i] == 's') {
			if ((input[*i + 1] == 'i' || input[*i + 1] == 'e') && input[*i + 2] == 'n') {
				*token_quantity += 1;
				*i += 3;
				return (Token) {SINE_TYPE, 'S', 0, 0};
			}
		}

		*token_quantity += 1;
		*i += 1;
		return (Token) {VARIABLE_TYPE, input[*i - 1], 0, 0};
	}

	if (isascii(input[*i])) {
		if (input[*i] == '+') {
			*token_quantity += 1;
			*i += 1;
			return (Token) {PLUS_TYPE, input[*i - 1], 1, 0};
		}

		if (input[*i] == '-') {
			*token_quantity += 1;
			*i += 1;
			return (Token) {MINUS_TYPE, input[*i - 1], 1, 0};
		}

		if (input[*i] == '*') {
			*token_quantity += 1;
			*i += 1;
			return (Token) {MULTIPLY_TYPE, input[*i - 1], 1, 0};
		}

		if (input[*i] == '/') {
			*token_quantity += 1;
			*i += 1;
			return (Token) {DIVIDE_TYPE, input[*i - 1], 1, 0};
		}

		if (input[*i] == '^') {
			*token_quantity += 1;
			*i += 1;
			return (Token) {EXPONENTIAL_TYPE, input[*i - 1], 1, 0};
		}

		if (input[*i] == '(') {
			*token_quantity += 1;
			*i += 1;
			return (Token) {LEFT_PARENTHESIS_TYPE, input[*i - 1], 0, 0};
		}

		if (input[*i] == ')') {
			*token_quantity += 1;
			*i += 1;
			return (Token) {RIGHT_PARENTHESIS_TYPE, input[*i - 1], 0, 0};
		}
	}

	*i += 1;

	return (Token) {NULL_TYPE, 0, 0, 0};
}

void do_operation(Token* tokens, double* accumul, double num, int i) {
	double accumulator = *accumul;
	double xr = num;
	switch(tokens[i + 1].type) {
		case PLUS_TYPE:
			if (tokens[i].type == VARIABLE_TYPE) {
				accumulator += tokens[i + 2].type == NUMBER_TYPE ? xr + tokens[i + 2].num_value : xr + xr;
			}
			break;

		case MINUS_TYPE:
			if (tokens[i].type == VARIABLE_TYPE) {
				accumulator += tokens[i + 2].type == NUMBER_TYPE ? xr - tokens[i + 2].num_value: xr - xr;
			}
			break;

		case MULTIPLY_TYPE:
			if (tokens[i].type == VARIABLE_TYPE) {
				accumulator += tokens[i + 2].type == NUMBER_TYPE ? xr * tokens[i + 2].num_value : xr * xr;
			}		
			break;

		case DIVIDE_TYPE:
			if (tokens[i].type == VARIABLE_TYPE) {
				accumulator += tokens[i + 2].type == NUMBER_TYPE ? xr / tokens[i + 2].num_value : xr / xr;
			}
			break;

		case EXPONENTIAL_TYPE:
			if (tokens[i].type == VARIABLE_TYPE) {
				accumulator += tokens[i + 2].type == NUMBER_TYPE ? pow(xr, tokens[i + 2].num_value) : pow(xr, xr);
			}
			break;

		default:
			printf("[ERRO] Erro ao encontrar o operador.\n");
			exit(1);
			break;
	}

	*accumul = accumulator;
}

double interpretator(Token* tokens, int* token_quantity, double xr) {
	double accumulator = 0;
	//printf("token quantity == %d\n", *token_quantity);
	
	/*
	int j = 0;
	double result = 0;
	while (tokens[j].type != EOF_TYPE) {
		if (tokens[j].type == EXPONENTIAL_TYPE) {
			if (tokens[j - 1].type == VARIABLE_TYPE) {
				if (tokens[j + 1].type == VARIABLE_TYPE) { // exemplo: x ^ x
					result = pow(xr, xr);
					accumulator += result;
					tokens[j - 1] = (Token) {NUMBER_TYPE, result, 0};
					j += 1;
					continue;
				}

				if (tokens[j + 1].type == NUMBER_TYPE) { // exemplo: x ^ 2
					result = pow(xr, (tokens[j + 1].value - '0'));
					accumulator += result;
					tokens[j - 1] = (Token) {NUMBER_TYPE, result, 0};
					j += 1;
					continue;
				}
			}

			if (tokens[j - 1].type == NUMBER_TYPE) {
				if (tokens[j + 1].type == VARIABLE_TYPE) { // exemplo: 2 ^ x
					result = pow((tokens[j + 1].value - '0'), xr);
					accumulator += result;
					tokens[j - 1] = (Token) {NUMBER_TYPE, result, 0};
					j += 1;
					continue;
				}

				if (tokens[j + 1].type == NUMBER_TYPE) { // exemplo: 2 ^ 2
					result = pow((tokens[j - 1].value - '0'), (tokens[j + 1].value - '0'));
					accumulator += result;
					tokens[j - 1] = (Token) {NUMBER_TYPE, result, 0};
					j += 1;
					continue;
				}
			}
		}

		j += 1;
	}

	j = 0;
	
	while (tokens[j].type != EOF_TYPE) {
		if (tokens[j].type == MULTIPLY_TYPE) {
			if (tokens[j - 1].type == VARIABLE_TYPE) {
				if (tokens[j + 1].type == VARIABLE_TYPE) { // exemplo: x * x
					result = xr * xr;
					accumulator += result;
					tokens[j - 1] = (Token) {NUMBER_TYPE, result, 0};
					j += 1;
					continue;
				}

				if (tokens[j + 1].type == NUMBER_TYPE) { // exemplo: x * 2
					result = xr * (tokens[j + 1].value - '0');
					accumulator += result;
					tokens[j - 1] = (Token) {NUMBER_TYPE, result, 0};
					j += 1;
					continue;
				}
			}

			if (tokens[j - 1].type == NUMBER_TYPE) {
				if (tokens[j + 1].type == VARIABLE_TYPE) { // exemplo: 2 * x
					result = (tokens[j + 1].value - '0') * xr;
					accumulator += result;
					tokens[j - 1] = (Token) {NUMBER_TYPE, result, 0};
					j += 1;
					continue;
				}

				if (tokens[j + 1].type == NUMBER_TYPE) { // exemplo: 2 * 2
					result = (tokens[j - 1].value - '0') * (tokens[j + 1].value - '0');
					accumulator += result;
					tokens[j - 1] = (Token) {NUMBER_TYPE, result, 0};
					j += 1;
					continue;
				}
			}	
		}

		j += 1;
	}
	
	j = 0;
	
	while (tokens[j].type != EOF_TYPE) {
		if (tokens[j].type == DIVIDE_TYPE) {
			if (tokens[j - 1].type == VARIABLE_TYPE) {
				if (tokens[j + 1].type == VARIABLE_TYPE) { // exemplo: x / x
					result = xr / xr;
					accumulator += result;
					tokens[j - 1] = (Token) {NUMBER_TYPE, result, 0};
					j += 1;
					continue;
				}

				if (tokens[j + 1].type == NUMBER_TYPE) { // exemplo: x / 2
					result = xr / (tokens[j + 1].value - '0');
					accumulator += result;
					tokens[j - 1] = (Token) {NUMBER_TYPE, result, 0};
					j += 1;
					continue;
				}
			}

			if (tokens[j - 1].type == NUMBER_TYPE) {
				if (tokens[j + 1].type == VARIABLE_TYPE) { // exemplo: 2 / x
					result = (tokens[j + 1].value - '0') / xr;
					accumulator += result;
					tokens[j - 1] = (Token) {NUMBER_TYPE, result, 0};
					j += 1;
					continue;
				}

				if (tokens[j + 1].type == NUMBER_TYPE) { // exemplo: 2 / 2
					result = (tokens[j - 1].value - '0') / (tokens[j + 1].value - '0');
					accumulator += result;
					tokens[j - 1] = (Token) {NUMBER_TYPE, result, 0};
					j += 1;
					continue;
				}
			}		
	}

		j += 1;
	}

	*/

	for (int i = 0; i < *token_quantity; i++) {
		if (tokens[i].type == VARIABLE_TYPE && tokens[i + 1].operator == 1 && (tokens[i + 2].type == NUMBER_TYPE || tokens[i + 2].type == VARIABLE_TYPE)) {
			do_operation(tokens, &accumulator, xr, i);
			i += 2;
			continue;
		}

		if (tokens[i].type == NUMBER_TYPE && tokens[i + 1].operator == 1) {
			switch(tokens[i + 1].type) {
				case PLUS_TYPE:
					accumulator += tokens[i + 2].type == NUMBER_TYPE ? tokens[i].num_value + tokens[i + 2].num_value : tokens[i].num_value + xr;
					break;

				case MINUS_TYPE:
					accumulator += tokens[i + 2].type == NUMBER_TYPE ? tokens[i].num_value - tokens[i + 2].num_value : tokens[i].num_value - xr;
					break;

				case MULTIPLY_TYPE:
					accumulator += tokens[i + 2].type == NUMBER_TYPE ? tokens[i].num_value * tokens[i + 2].num_value : tokens[i].num_value * xr;
					break;

				case DIVIDE_TYPE:
					accumulator += tokens[i + 2].type == NUMBER_TYPE ? tokens[i].num_value / tokens[i + 2].num_value : tokens[i].num_value / xr;
					break;

				case EXPONENTIAL_TYPE:
					accumulator += tokens[i + 2].type == NUMBER_TYPE ? pow(tokens[i].num_value, tokens[i + 2].num_value) : pow(tokens[i].num_value, xr);
					break;

				default:
					printf("[ERROR1]");
					break;
			}

			i += 2;
			continue;
		}
		
		if (tokens[i].operator == 1 && (tokens[i + 1].type == NUMBER_TYPE || tokens[i + 1].type == VARIABLE_TYPE)) {
			switch(tokens[i].type) {
				case PLUS_TYPE:
					accumulator += tokens[i + 1].type == NUMBER_TYPE ? tokens[i + 1].num_value : xr;
					break;

				case MINUS_TYPE:
					accumulator -= tokens[i + 1].type == NUMBER_TYPE ? tokens[i + 1].num_value: xr;
					break;

				case MULTIPLY_TYPE:
					accumulator *= tokens[i + 1].type == NUMBER_TYPE ? tokens[i + 1].num_value : xr;
					break;

				case DIVIDE_TYPE:
					accumulator /= tokens[i + 1].type == NUMBER_TYPE ? tokens[i + 1].num_value : xr;
					break;

				case EXPONENTIAL_TYPE:
					if (tokens[i + 1].type == NUMBER_TYPE) 
						accumulator = pow(accumulator, tokens[i + 1].num_value);
					else
						accumulator = pow(accumulator, xr);
					break;
				default:
					printf("[ERROR2]");
					exit(1);
					break;
			}
			i += 1;
			continue;
		}
	}

	//printf("acumulador == %.6lf, quando x == %.6lf\n", accumulator, xr);
	return accumulator;
}

void bisection(double xl, double xu, double tol, Token* tokens, int* token_quantity) {
	
	double xr = (xl + xu) / 2;
	if (interpretator(tokens, token_quantity, xl) * interpretator(tokens, token_quantity, xu) > 0) {
		printf("[ERRO] Erro ao encontrar raíz. O intervalo fornecido não possui raízes.\n");
		exit(1);
	}

	int max = ((log(xu - xl) - log(tol)) / log(2)) + 1;

	int iterations = 0;
	printf("\ni |    xl     |     xr    |    xu     |   f(xl)   |   f(xr)    |   f(xu)  | |xu - xl|\n");
	printf("%d | %.6lf | %.6lf | %.6lf | %.6lf | %.6lf | %.6lf | %.6lf\n", iterations + 1, xl, xr, xu, interpretator(tokens, token_quantity, xl), interpretator(tokens, token_quantity, xr), interpretator(tokens, token_quantity, xu), sqrt(pow(xu - xl, 2)));
	while (sqrtf(pow(interpretator(tokens, token_quantity, xr), 2)) > tol && iterations < max) {

		if (interpretator(tokens, token_quantity, xr) * interpretator(tokens, token_quantity, xl) < 0) {
			xu = xr;
		} else {
			xl = xr;
		}
		
		xr = (xl + xu) / 2;
		
		iterations = iterations + 1;
		printf("%d | %.6lf | %.6lf | %.6lf | %.6lf | %.6lf | %.6lf | %.6lf\n", iterations + 1, xl, xr, xu, interpretator(tokens, token_quantity, xl), interpretator(tokens, token_quantity, xr), interpretator(tokens, token_quantity, xu), sqrt(pow(xu - xl, 2)));
	}

	printf("\nA aproximação para a raíz é (xr == %.8lf), com valor da função (f(xr) == %.8lf)\n", xr, interpretator(tokens, token_quantity, xr));
}

void get_info(double* xl, double* xu, double* tol) {
	printf("\n----------< Método da bisseção >----------\n\n");
	
	printf("Você precisará fornecer um intervalo fechado [xl,xu] para buscar uma raíz.\nDigite o limite inferior do intervalo: ");
	scanf("%lf", xl);
	
	printf("Agora digite o limite superior do intervalo: ");
	scanf("%lf", xu);

	if (*xl > *xu) {
		printf("[ERRO] Erro ao configurar os limites do intervalo. Forneça o maior valor após o menor.\n");
		exit(1);
	}
	
	printf("Por fim, digite a tolerância (Exemplo: 0.01): ");
	scanf("%lf", tol);
}

int main(void) {
	double xl = 0;
	double xu = 0;
	double tol = 0;
	
	int size = 100;
	char input[size];
	Token tokens[size];
	int token_quantity = 0;
	
	int new_size = get_input(input); // numero de caracteres digitados pelo usuario
	
	int cont = 0;
	for (int i = 0; i < new_size; i++) {
		tokens[i] = tokenizer(input, &token_quantity, &cont);
	}

	tokens[new_size] = (Token) {EOF_TYPE, 0, 0, 0};

	for (int i = 0; i < token_quantity; i++) {
		printf("Token[%d].type == %d || Token[%d].value == %c || Token[%d].operator == %d || Token[%d].num_value == %.6lf\n", i, tokens[i].type, i, tokens[i].value, i, tokens[i].operator, i, tokens[i].num_value);
	}

	//interpretator(tokens, &token_quantity, 6);

	get_info(&xl, &xu, &tol);
	bisection(xl, xu, tol, tokens, &token_quantity);

	return 0;
}
