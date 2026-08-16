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
	COS_TYPE = 10,
	TAN_TYPE = 11,
	LN_TYPE = 12,
	SQRT_TYPE = 13,
	ABS_TYPE = 14,
	NULL_TYPE = 15,
	EOF_TYPE = 16,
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

		if (input[*i] == 'c') {
			if (input[*i + 1] == 'o' && input[*i + 2] == 's') {
				*token_quantity += 1;
				*i += 3;
				return (Token) {COS_TYPE, 'C', 0, 0};
			}
		}

		if (input[*i] == 't') {
			if (input[*i + 1] == 'g' || (input[*i + 1] == 'a' && input[*i + 2] == 'n')) {
				*token_quantity += 1;
				*i += input[*i + 1] == 'a' ? 3 : 2;
				return (Token) {TAN_TYPE, 'T', 0, 0};
			}
		}

		if (input[*i] == 'l') {
			if (input[*i + 1] == 'n') {
				*token_quantity += 1;
				*i += 2;
				return (Token) {LN_TYPE, 'L', 0, 0};
			}
		}

		if (input[*i] == 's') {
			if (input[*i + 1] == 'q' && input[*i + 2] == 'r' && input[*i + 3] == 't') {
				*token_quantity += 1;
				*i += 4;
				return (Token) {SQRT_TYPE, 'V', 0, 0};
			}
		}

		if (input[*i] == 'e') {
			*token_quantity += 1;
			*i += 1;
			return (Token) {NUMBER_TYPE, 'e', 0, M_E};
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

		if (input[*i] == '|') {
			*token_quantity += 1;
			*i += 1;
			return (Token) {ABS_TYPE, input[*i - 1], 0, 0};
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

void calculate(Token* tokens, int* qty, double xr) {
	double result = 0;
	int quantity = *qty;

	while (quantity > 0) {

		for (int i = 0; i < *qty; i++) {
			if (tokens[i].value == '^') {
				if (tokens[i + 1].type == LEFT_PARENTHESIS_TYPE) {
					int cont = 0;
					int j = i + 2;
					while (tokens[j].type != RIGHT_PARENTHESIS_TYPE) {
						j += 1;
						cont += 1;
					}
					
					Token temp_tokens[cont];
					
					j = i + 2;
					for (int k = 0; k < cont; k++) {
						temp_tokens[k] = tokens[j];
						j += 1;
					}

					for (int i = 0; i < cont; i++) {
						printf("Token[%d].type == %d || Token[%d].value == %c || Token[%d].operator == %d || Token[%d].num_value == %.6lf\n", i, temp_tokens[i].type, i, temp_tokens[i].value, i, temp_tokens[i].operator, i, temp_tokens[i].num_value);
					}
					
					calculate(temp_tokens, &cont, xr);
					double res = 0;				
					if (tokens[i - 1].type == NUMBER_TYPE) {
						res = pow(tokens[i - 1].num_value, temp_tokens[0].num_value);
					}
					
					if (tokens[i - 1].type == VARIABLE_TYPE) {
						res = pow(xr, temp_tokens[0].num_value);
					}

					printf("res: %.6lf\n", res);

					tokens[i - 1] = (Token) {NUMBER_TYPE, 'N', 0, res};
					rearrange_array(tokens, *qty, i, cont + 3);

					quantity = quantity - (cont + 3);
					*qty = *qty - (cont + 3);
				} else {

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
		}

		for (int i = 0; i < *qty; i++) {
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

		for (int i = 0; i < *qty; i++) {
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

		for (int i = 0; i < *qty; i++) {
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

		for (int i = 0; i < *qty; i++) {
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
}

void calc_sine(Token* tokens, int* token_quantity, double xr, int i) {
	int cont = 0;
	int j = i + 2;
	while (tokens[j].type != RIGHT_PARENTHESIS_TYPE) {
		j += 1;
		cont += 1;
	}
	
	Token temp_tokens[cont];
	
	j = i + 2;
	for (int k = 0; k < cont; k++) {
		temp_tokens[k] = tokens[j];
		j += 1;
	}

	//for (int u = 0; u < cont; u++) {
	//	printf("AAAToken[%d].type == %d || Token[%d].value == %c || Token[%d].operator == %d || Token[%d].num_value == %.6lf\n", u, temp_tokens[u].type, u, temp_tokens[u].value, u, temp_tokens[u].operator, u, temp_tokens[u].num_value);
	//}
	
	calculate(temp_tokens, &cont, xr);
	//printf("temp_tokens[0] = %.6lf\n", temp_tokens[0].num_value);

	double res = sin(temp_tokens[0].num_value);
	//printf("sin(argumento): %.6lf\n", res);
	tokens[i] = (Token) {NUMBER_TYPE, 'N', 0, res};
	rearrange_array(tokens, *token_quantity, i + 1, cont + 2);

	*token_quantity = *token_quantity - (cont + 2);
}

void calc_cos(Token* tokens, int* token_quantity, double xr, int i) {
	int cont = 0;
	int j = i + 2;
	while (tokens[j].type != RIGHT_PARENTHESIS_TYPE) {
		j += 1;
		cont += 1;
	}
	
	Token temp_tokens[cont];
	
	j = i + 2;
	for (int k = 0; k < cont; k++) {
		temp_tokens[k] = tokens[j];
		j += 1;
	}

	//for (int u = 0; u < cont; u++) {
	//	printf("AAAToken[%d].type == %d || Token[%d].value == %c || Token[%d].operator == %d || Token[%d].num_value == %.6lf\n", u, temp_tokens[u].type, u, temp_tokens[u].value, u, temp_tokens[u].operator, u, temp_tokens[u].num_value);
	//}
	
	calculate(temp_tokens, &cont, xr);
	//printf("temp_tokens[0] = %.6lf\n", temp_tokens[0].num_value);

	double res = cos(temp_tokens[0].num_value);
	//printf("cos(argumento): %.6lf\n", res);
	tokens[i] = (Token) {NUMBER_TYPE, 'N', 0, res};
	rearrange_array(tokens, *token_quantity, i + 1, cont + 2);

	*token_quantity = *token_quantity - (cont + 2);
}

void calc_tan(Token* tokens, int* token_quantity, double xr, int i) {
	int cont = 0;
	int j = i + 2;
	while (tokens[j].type != RIGHT_PARENTHESIS_TYPE) {
		j += 1;
		cont += 1;
	}
	
	Token temp_tokens[cont];
	
	j = i + 2;
	for (int k = 0; k < cont; k++) {
		temp_tokens[k] = tokens[j];
		j += 1;
	}

	//for (int u = 0; u < cont; u++) {
	//	printf("AAAToken[%d].type == %d || Token[%d].value == %c || Token[%d].operator == %d || Token[%d].num_value == %.6lf\n", u, temp_tokens[u].type, u, temp_tokens[u].value, u, temp_tokens[u].operator, u, temp_tokens[u].num_value);
	//}
	
	calculate(temp_tokens, &cont, xr);
	//printf("temp_tokens[0] = %.6lf\n", temp_tokens[0].num_value);

	double res = tan(temp_tokens[0].num_value);
	//printf("tan(argumento): %.6lf\n", res);
	tokens[i] = (Token) {NUMBER_TYPE, 'N', 0, res};
	rearrange_array(tokens, *token_quantity, i + 1, cont + 2);

	*token_quantity = *token_quantity - (cont + 2);
}

void calc_ln(Token* tokens, int* token_quantity, double xr, int i) {
	int cont = 0;
	int j = i + 2;
	while (tokens[j].type != RIGHT_PARENTHESIS_TYPE) {
		j += 1;
		cont += 1;
	}
	
	Token temp_tokens[cont];
	
	j = i + 2;
	for (int k = 0; k < cont; k++) {
		temp_tokens[k] = tokens[j];
		j += 1;
	}

	//for (int u = 0; u < cont; u++) {
	//	printf("AAAToken[%d].type == %d || Token[%d].value == %c || Token[%d].operator == %d || Token[%d].num_value == %.6lf\n", u, temp_tokens[u].type, u, temp_tokens[u].value, u, temp_tokens[u].operator, u, temp_tokens[u].num_value);
	//}
	
	calculate(temp_tokens, &cont, xr);
	//printf("temp_tokens[0] = %.6lf\n", temp_tokens[0].num_value);

	double res = log(temp_tokens[0].num_value);
	//printf("ln(argumento): %.6lf\n", res);
	tokens[i] = (Token) {NUMBER_TYPE, 'N', 0, res};
	rearrange_array(tokens, *token_quantity, i + 1, cont + 2);

	*token_quantity = *token_quantity - (cont + 2);
}

void calc_sqrt(Token* tokens, int* token_quantity, double xr, int i) {
	int cont = 0;
	int j = i + 2;
	while (tokens[j].type != RIGHT_PARENTHESIS_TYPE) {
		j += 1;
		cont += 1;
	}
	
	Token temp_tokens[cont];
	
	j = i + 2;
	for (int k = 0; k < cont; k++) {
		temp_tokens[k] = tokens[j];
		j += 1;
	}

	//for (int u = 0; u < cont; u++) {
	//	printf("AAAToken[%d].type == %d || Token[%d].value == %c || Token[%d].operator == %d || Token[%d].num_value == %.6lf\n", u, temp_tokens[u].type, u, temp_tokens[u].value, u, temp_tokens[u].operator, u, temp_tokens[u].num_value);
	//}
	
	calculate(temp_tokens, &cont, xr);
	//printf("temp_tokens[0] = %.6lf\n", temp_tokens[0].num_value);

	double res = sqrt(temp_tokens[0].num_value);
	//printf("sqrt(argumento): %.6lf\n", res);
	tokens[i] = (Token) {NUMBER_TYPE, 'N', 0, res};

	rearrange_array(tokens, *token_quantity, i + 1, cont + 2);

	*token_quantity = *token_quantity - (cont + 2);
}

double interpretator(Token* tokens_og, int* qty, double xr) {
	Token tokens[*qty];
	int token_quantity = *qty;
	for (int i = 0; i < token_quantity; i++) {
		tokens[i] = tokens_og[i];
	}

	for (int i = token_quantity - 1; i >= 0; i--) {
		if (tokens[i + 1].type == LEFT_PARENTHESIS_TYPE) {
			switch(tokens[i].type) {
				case SINE_TYPE:
					calc_sine(tokens, &token_quantity, xr, i);
					break;
				case COS_TYPE:
					calc_cos(tokens, &token_quantity, xr, i);
					break;
				case TAN_TYPE:
					calc_tan(tokens, &token_quantity, xr, i);
					break;
				case LN_TYPE:
					calc_ln(tokens, &token_quantity, xr, i);
					break;
				case SQRT_TYPE:
					calc_sqrt(tokens, &token_quantity, xr, i);
					break;
				default:
					break;
			}
		}
	}
	
	/*
	for (int i = 0; i < token_quantity; i++) {
		printf("Token[%d].type == %d || Token[%d].value == %c || Token[%d].operator == %d || Token[%d].num_value == %.6lf\n", i, tokens[i].type, i, tokens[i].value, i, tokens[i].operator, i, tokens[i].num_value);
	}
	*/
	calculate(tokens, &token_quantity, xr);

	printf("RESULTADO: %.6lf\n", tokens[0].num_value);
	for (int i = 0; i < token_quantity; i++) {
		printf("Token[%d].type == %d || Token[%d].value == %c || Token[%d].operator == %d || Token[%d].num_value == %.6lf\n", i, tokens[i].type, i, tokens[i].value, i, tokens[i].operator, i, tokens[i].num_value);
	}
	return tokens[0].num_value;
}

void bisection(double xl, double xu, double tol, Token* tokens, int* token_quantity) {
	
	double xr = (xl + xu) / 2;
	if (interpretator(tokens, token_quantity, xl) * interpretator(tokens, token_quantity, xu) > 0) {
		printf("[AVISO] Erro ao verificar existencia de raiz. Não foi possível garantir que há raízes no intervalo dado.\n");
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
	//interpretator(tokens, &token_quantity, 2);
	bisection(xl, xu, tol, tokens, &token_quantity);
	
	return 0;
}
