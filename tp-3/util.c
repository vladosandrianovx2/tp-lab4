#include "util.h"
#include "yacc.tab.h"
#include "lex.h"
#include <stdio.h>
#include <malloc.h>
#include <stdarg.h>
#include <string.h>
#pragma warning(disable:4996)

typedef struct TableInfo {
	char name[100];
	int columnCount;
	char** columns;
} TableInfo;

void addChild(void* p, char* typeName, int typeCode, int count, void* c, ...)
{
    YYSTYPE* parent = (YYSTYPE*)p;

    // Инициализируем родительский узел
    strcpy(parent->node.type, typeName);
    parent->node.typeCode = typeCode;
    parent->node.value[0] = '\0';
    parent->node.childrenCount = count;

    // Если нет детей, устанавливаем children в NULL и выходим
    if (count == 0) {
        parent->node.children = NULL;
        printf("Parent: (%s, %s, %d) - no children\n",
            parent->node.type, parent->node.value, parent->node.typeCode);
        return;
    }

    // Выделяем память для детей
    YYSTYPE* childrenPointer = malloc(sizeof(YYSTYPE) * count);
    if (childrenPointer == NULL) {
        printf("ERROR: Memory allocation failed for %d children!\n", count);
        parent->node.children = NULL;
        parent->node.childrenCount = 0;
        return;
    }

    parent->node.children = childrenPointer;

    printf("Parent: (%s, %s, %d) with %d children\n",
        parent->node.type, parent->node.value, parent->node.typeCode, count);

    // Обрабатываем аргументы
    va_list args;
    va_start(args, c);

    // Первый ребенок передан как отдельный аргумент (c)
    if (count >= 1) {
        YYSTYPE* child = (YYSTYPE*)c;
        if (child != NULL) {
            printf("  Child[0]: (%s, %s, %d)\n",
                child->node.type, child->node.value, child->node.typeCode);
            childrenPointer[0] = *child;
        }
        else {
            printf("  Child[0]: (NULL)\n");
            memset(&childrenPointer[0], 0, sizeof(YYSTYPE));
        }
    }

    // Остальные дети (если есть) из varargs
    for (int i = 1; i < count; i++) {
        YYSTYPE* child = (YYSTYPE*)va_arg(args, void*);
        if (child != NULL) {
            printf("  Child[%d]: (%s, %s, %d)\n", i,
                child->node.type, child->node.value, child->node.typeCode);
            childrenPointer[i] = *child;
        }
        else {
            printf("  Child[%d]: (NULL)\n", i);
            memset(&childrenPointer[i], 0, sizeof(YYSTYPE));
        }
    }

    va_end(args);
}

void printTree(int depth, void* r)
{
	YYSTYPE* root = (YYSTYPE*)r;
	for (int i = 0; i < depth; i++) {
		printf("\t");
	}
	printf("%s -> %s\n", root->node.type, root->node.value != NULL ? root->node.value : "");
	for (int i = 0; i < root->node.childrenCount; i++) {
		YYSTYPE* children = root->node.children;
		printTree(depth + 1, &children[i]);
	}
}