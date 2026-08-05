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

void rearrange_array(Token* tokens, int token_quantity, int pos, int times) {
	for (int j = 0; j < times; j++) {
		for (int i = pos; i < token_quantity; i++) {
			tokens[i] = tokens[i + 1];
		}
	}
}

double interpretator(Token* tokens_og, int* token_quantity, double xr) {
	int quantity = *token_quantity;

	double result = 0;

	Token tokens[*token_quantity];

	for (int i = 0; i < *token_quantity; i++) {
		tokens[i] = tokens_og[i];
	}

	while (quantity > 0) {
		for (int i = 0; i < *token_quantity; i++) {
			if (tokens[i].value == '^') {
				if (tokens[i - 1].type == NUMBER_TYPE) {
					if (tokens[i + 1].type == NUMBER_TYPE) result = pow(tokens[i - 1].num_value, tokens[i + 1].num_value);
					if (tokens[i + 1].type == VARIABLE_TYPE) result = pow(tokens[i - 1].num_value, xr);
				}

				if (tokens[i - 1].type == VARIABLE_TYPE) {
					if (tokens[i + 1].type == NUMBER_TYPE) result = pow(xr, tokens[i + 1].num_value);
					if (tokens[i + 1].type == VARIABLE_TYPE) result = pow(xr, xr);
				}

				tokens[i - 1] = (Token) {NUMBER_TYPE, 'N', 0, result};
				rearrange_array(tokens, quantity, i, 2);
				quantity -= 2;
			}
		}
	
		for (int i = 0; i < *token_quantity; i++) {
			if (tokens[i].value == '*') {
				if (tokens[i - 1].type == NUMBER_TYPE) {
					if (tokens[i + 1].type == NUMBER_TYPE) result = tokens[i - 1].num_value * tokens[i + 1].num_value;
					if (tokens[i + 1].type == VARIABLE_TYPE) result = tokens[i - 1].num_value * xr;
				}

				if (tokens[i - 1].type == VARIABLE_TYPE) {
					if (tokens[i + 1].type == NUMBER_TYPE) result = xr * tokens[i + 1].num_value;
					if (tokens[i + 1].type == VARIABLE_TYPE) result = xr * xr;
				}

				tokens[i - 1] = (Token) {NUMBER_TYPE, 'N', 0, result};
				rearrange_array(tokens, quantity, i, 2);
				quantity -= 2;
			}
		}

		for (int i = 0; i < *token_quantity; i++) {
			if (tokens[i].value == '/') {
				if (tokens[i - 1].type == NUMBER_TYPE) {
					if (tokens[i + 1].type == NUMBER_TYPE) result = tokens[i - 1].num_value / tokens[i + 1].num_value;
					if (tokens[i + 1].type == VARIABLE_TYPE) result = tokens[i - 1].num_value / xr;
				}

				if (tokens[i - 1].type == VARIABLE_TYPE) {
					if (tokens[i + 1].type == NUMBER_TYPE) result = xr / tokens[i + 1].num_value;
					if (tokens[i + 1].type == VARIABLE_TYPE) result = xr / xr;
				}

				tokens[i - 1] = (Token) {NUMBER_TYPE, 'N', 0, result};
				rearrange_array(tokens, quantity, i, 2);
				quantity -= 2;
			}
		}

		for (int i = 0; i < *token_quantity; i++) {
			if (tokens[i].value == '-') {
				if (tokens[i - 1].type == NUMBER_TYPE) {
					if (tokens[i + 1].type == NUMBER_TYPE) result = tokens[i - 1].num_value - tokens[i + 1].num_value;
					if (tokens[i + 1].type == VARIABLE_TYPE) result = tokens[i - 1].num_value - xr;
				}

				if (tokens[i - 1].type == VARIABLE_TYPE) {
					if (tokens[i + 1].type == NUMBER_TYPE) result = xr - tokens[i + 1].num_value;
					if (tokens[i + 1].type == VARIABLE_TYPE) result = xr - xr;
				}

				tokens[i - 1] = (Token) {NUMBER_TYPE, 'N', 0, result};
				rearrange_array(tokens, quantity, i, 2);
				quantity -= 2;
			}
		}

		for (int i = 0; i < *token_quantity; i++) {
			if (tokens[i].value == '+') {
				if (tokens[i - 1].type == NUMBER_TYPE) {
					if (tokens[i + 1].type == NUMBER_TYPE) result = tokens[i - 1].num_value + tokens[i + 1].num_value;
					if (tokens[i + 1].type == VARIABLE_TYPE) result = tokens[i - 1].num_value + xr;
				}

				if (tokens[i - 1].type == VARIABLE_TYPE) {
					if (tokens[i + 1].type == NUMBER_TYPE) result = xr + tokens[i + 1].num_value;
					if (tokens[i + 1].type == VARIABLE_TYPE) result = xr + xr;
				}

				tokens[i - 1] = (Token) {NUMBER_TYPE, 'N', 0, result};
				rearrange_array(tokens, quantity, i, 2);
				quantity -= 2;
			}
		}
	
		quantity -= 1;
	}
	
	return tokens[0].num_value;
}

void bisection(double xl, double xu, double tol, Token* tokens, int* token_quantity) {
	
	double xr = (xl + xu) / 2;
	if (interpretator(tokens, token_quantity, xl) * interpretator(tokens, token_quantity, xu) > 0) {
		printf("[ERRO] Erro ao encontrar raíz. Não foi possível garantir que há raízes no intervalo dado.\n");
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

	get_info(&xl, &xu, &tol);
	bisection(xl, xu, tol, tokens, &token_quantity);
	
	return 0;
}
