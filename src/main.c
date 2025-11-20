#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void conversie(char *linie_sursa, int *talent_if, int *talent_while, int *talent_for, char *for_var, int *for_increment)
{
	int val, nr, n;
	char c1, c2, c3;
	char op[4];

	if (sscanf(linie_sursa, "%c = %d;", &c1, &val) == 2)
		printf("MOV e%cx, %d\n", c1, val);
	else if (sscanf(linie_sursa, "%c = %c & %d;", &c1, &c2, &val) == 3)
		printf("AND e%cx, %d\n", c1, val);
	else if (sscanf(linie_sursa, "%c = %c ^ %d;", &c1, &c2, &val) == 3)
		printf("XOR e%cx, %d\n", c1, val);
	else if (sscanf(linie_sursa, "%c = %c | %d;", &c1, &c2, &val) == 3)
		printf("OR e%cx, %d\n", c1, val);
	else if (sscanf(linie_sursa, "%c = %c + %d;", &c1, &c2, &val) == 3)
		printf("ADD e%cx, %d\n", c1, val);
	else if (sscanf(linie_sursa, "%c = %c - %d;", &c1, &c2, &val) == 3)
		printf("SUB e%cx, %d\n", c1, val);
	else if (sscanf(linie_sursa, "%c = %c * %d;", &c1, &c2, &val) == 3) {
		if (c1 == 'a')
			printf("MUL %d\n", val);
		else {
			printf("MOV eax, e%cx\n", c2);
			printf("MUL %d\n", val);
			printf("MOV e%cx, eax\n", c2);
		}
	} else if (sscanf(linie_sursa, "%c = %c / %d;", &c1, &c2, &val) == 3) {
		if (val == 0)
			printf("Error\n");
		else {
			printf("MOV eax, e%cx\n", c2);
			printf("DIV %d\n", val);
			printf("MOV e%cx, eax\n", c2);
		}
	} else if (sscanf(linie_sursa, "%c = %c >> %d;", &c1, &c2, &val) == 3)
		printf("SHR e%cx, %d\n", c1, val);
	else if (sscanf(linie_sursa, "%c = %c << %d;", &c1, &c2, &val) == 3)
		printf("SHL e%cx, %d\n", c1, val);
	else if (sscanf(linie_sursa, "%c = %c & %c;", &c1, &c2, &c3) == 3)
		printf("AND e%cx, e%cx\n", c1, c3);
	else if (sscanf(linie_sursa, "%c = %c ^ %c;", &c1, &c2, &c3) == 3)
		printf("XOR e%cx, e%cx\n", c1, c3);
	else if (sscanf(linie_sursa, "%c = %c | %c;", &c1, &c2, &c3) == 3)
		printf("OR e%cx, e%cx\n", c1, c3);
	else if (sscanf(linie_sursa, "%c = %c + %c;", &c1, &c2, &c3) == 3)
		printf("ADD e%cx, e%cx\n", c1, c3);
	else if (sscanf(linie_sursa, "%c = %c - %c;", &c1, &c2, &c3) == 3)
		printf("SUB e%cx, e%cx\n", c1, c3);
	else if (sscanf(linie_sursa, "%c = %c * %c;", &c1, &c2, &c3) == 3) {
		printf("MOV eax, e%cx\n", c2);
		printf("MUL e%cx\n", c3);
		printf("MOV e%cx, eax\n", c2);
	} else if (sscanf(linie_sursa, "%c = %c / %c;", &c1, &c2, &c3) == 3) {
		printf("MOV eax, e%cx\n", c2);
		printf("DIV e%cx\n", c3);
		printf("MOV e%cx, eax\n", c2);
	} else if (sscanf(linie_sursa, "%c = %c;", &c1, &c2) == 2)
		printf("MOV e%cx, e%cx\n", c1, c2);
	else if (sscanf(linie_sursa, "if (%c %2s %d) {", &c1, op, &val) == 3) {
		printf("CMP e%cx, %d\n", c1, val);
		if (strcmp(op, "==") == 0)
			printf("JNE end_label\n");
		else if (strcmp(op, "<=") == 0)
			printf("JG end_label\n");
		else if (strcmp(op, ">=") == 0)
			printf("JL end_label\n");
		else if (strcmp(op, "<") == 0)
			printf("JGE end_label\n");
		else if (strcmp(op, ">") == 0)
			printf("JLE end_label\n");
		*talent_if = 1;
	} else if (sscanf(linie_sursa, "while (%c %2s %d) {", &c1, op, &val) == 3) {
		printf("start_loop:\n");
		printf("CMP e%cx, %d\n", c1, val);
		if (strcmp(op, "==") == 0)
			printf("JNE end_label\n");
		else if (strcmp(op, "<=") == 0)
			printf("JG end_label\n");
		else if (strcmp(op, ">=") == 0)
			printf("JL end_label\n");
		else if (strcmp(op, "<") == 0)
			printf("JGE end_label\n");
		else if (strcmp(op, ">") == 0)
			printf("JLE end_label\n");
		*talent_while = 1;
	} else if (sscanf(linie_sursa, "for (%c = %d; %c %2s %d; %c = %c + %d) {", &c1, &n, &c2, op, &val, &c3, &c3, &nr) == 8) {
		printf("MOV e%cx, %d\n", c1, n);
		printf("start_loop:\n");
		printf("CMP e%cx, %d\n", c2, val);
		if (strcmp(op, "==") == 0)
			printf("JNE end_label\n");
		else if (strcmp(op, "<=") == 0)
			printf("JG end_label\n");
		else if (strcmp(op, ">=") == 0)
			printf("JL end_label\n");
		else if (strcmp(op, "<") == 0)
			printf("JGE end_label\n");
		else if (strcmp(op, ">") == 0)
			printf("JLE end_label\n");
		*talent_for = 1;
		*for_var = c3;
		*for_increment = nr;
	} else if (strcmp(linie_sursa, "}") == 0) {
		if (*talent_if == 1) {
			printf("end_label:\n");
			*talent_if = 0;
		} else if (*talent_while == 1) {
			printf("JMP start_loop\n");
			printf("end_label:\n");
			*talent_while = 0;
		} else if (*talent_for == 1) {
			printf("ADD e%cx, %d\n", *for_var, *for_increment);
			printf("JMP start_loop\n");
			printf("end_loop:\n");
			*talent_for = 0;
		}
	}
}

int main(void)
{
	char linie[256];
	int t_if = 0, t_while = 0, t_for = 0, inc = 0;
	char var = 0;

	while (fgets(linie, sizeof(linie), stdin)) {
		int i = 0;
		while (linie[i] == ' ' || linie[i] == '\t')
			i++;

		int len = strlen(linie);
		while (len > i && (linie[len - 1] == ' ' || linie[len - 1] == '\t' || linie[len - 1] == '\n'))
												
		linie[--len] = '\0';

		if (linie[i])
			conversie(linie + i, &t_if, &t_while, &t_for, &var, &inc);
	}
	return 0;
}