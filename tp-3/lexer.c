#include "lex.h"
#include "yacc.tab.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

struct TokenData* arr;
int tokenNumber = 0;

int doLexScan()
{
	arr = malloc(sizeof(struct TokenData));
	do {
		struct TokenData data = getNextToken();
		if (!data.tokenType) {
			break;
		}
		if (data.tokenType == ERROR_TOKEN_TYPE) {
			printf("Lexical analyze error\n");
			return 1;
		}
		arr[tokenNumber] = data;
		tokenNumber++;
		arr = realloc(arr, (tokenNumber + 1) * sizeof(struct TokenData));
	} while (1);

	printf("Tokens: [");
	for (int i = 0; i < tokenNumber; i++) 
	{
		struct TokenData data = arr[i];
		printf("{%s", data.typeName);
		if (!strcmp(data.typeName, "NUMBER")) {
			printf(": %s", data.value);
		}
		printf("}");
		if (i != tokenNumber - 1) {
			printf(", ");
		}
	}
	printf("]\n");
	return 0;
}

int offset = 0;

int yylex()
{
	struct TokenData data = arr[offset++];
	strcpy(yylval.node.value, data.value);
	strcpy(yylval.node.type, data.typeName);
	yylval.node.childrenCount = 0;
	yylval.node.children = 0;
	return data.tokenType;
}