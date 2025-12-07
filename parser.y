%{
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

void yyerror(char const *s) {
    fprintf(stderr, "Error at line %d: %s\n", yylineno, s);
}

int yylex(void);
int yyparse(void);
FILE* yyin;

Reg ast_root;

// Прототипы функций
void init_parser(void);
void cleanup_parser(void);

%}

%union {
    int int_val;
    char* str_val;
    Reg reg;
}

%token <str_val> INT_LIT ID STRING_LIT
%token EOL UNKNOWN

// Ключевые слова
%token QUOTE CAR CDR CONS ATOM EQUAL
%token ADD SUB MUL DIVE REM LEQ
%token COND LAMBDA LET LETREC DEFINE
%token IF NULL_TOKEN TRUE_TOKEN FALSE_TOKEN

// Операторы
%token GEQ EQUAL_OP NOT_EQUAL AND OR NOT
%token QUOTE_CHAR HASH

%type <reg> start program expr_list expr atom 
%type <reg> unary_op binary_op ternary_op application
%type <reg> params bindings binding pair_list pair

%%

start: program { 
    ast_root = $1; 
    printf("Parse successful!\n");
}

program: expr { $$ = $1; }
    | '(' expr_list ')' { $$ = $2; }

expr_list: expr { $$ = create_cons_reg($1, create_nil()); }
    | expr expr_list { $$ = create_cons_reg($1, $2); }

expr: atom { $$ = $1; }
    | unary_op { $$ = $1; }
    | binary_op { $$ = $1; }
    | ternary_op { $$ = $1; }
    | application { $$ = $1; }
    | '(' expr ')' { $$ = $2; }

atom: INT_LIT { 
    $$ = build_int_node($1); 
    free($1);
}
    | ID { 
    $$ = build_id_node($1); 
    free($1);
}
    | STRING_LIT {
    $$ = build_string_node($1);
    free($1);
}

unary_op: QUOTE expr { $$ = build_quote_node($2); }
    | CAR expr { $$ = build_car_node($2); }
    | CDR expr { $$ = build_cdr_node($2); }
    | ATOM expr { $$ = build_atom_node($2); }

binary_op: CONS expr expr { $$ = build_cons_node($2, $3); }
    | EQUAL expr expr { $$ = build_equal_node($2, $3); }
    | ADD expr expr { $$ = build_math_node("ADD", $2, $3); }
    | SUB expr expr { $$ = build_math_node("SUB", $2, $3); }
    | MUL expr expr { $$ = build_math_node("MUL", $2, $3); }
    | DIVE expr expr { $$ = build_math_node("DIVE", $2, $3); }
    | REM expr expr { $$ = build_math_node("REM", $2, $3); }
    | LEQ expr expr { $$ = build_math_node("LEQ", $2, $3); }

ternary_op: COND expr expr expr { $$ = build_cond_node($2, $3, $4); }

application: expr expr_list { 
    $$ = build_application_node($1, $2); 
}

// Пустые правила для расширения
params: /* empty */ { $$ = create_nil(); }
    | ID params { 
    Reg id_reg = build_id_node($1);
    $$ = create_cons_reg(id_reg, $2);
    free($1);
}

%%

void init_parser(void) {
    printf("Parser initialized\n");
}

void cleanup_parser(void) {
    printf("Parser cleanup\n");
    free_ast(ast_root);
}

int parser_main() {
    int res = 0;
    FILE* f;

    f = fopen("test.txt", "r");
    if (f == NULL) {
        fprintf(stderr, "Error: Cannot open file test.txt\n");
        return 2;
    }

    yyin = f;
    init_parser();
    
    res = yyparse();
    
    if (res == 0) {
        printf("\n=== Abstract Syntax Tree ===\n");
        print_ast(ast_root, 0);
    } else {
        fprintf(stderr, "Parse failed with code: %d\n", res);
    }
    
    cleanup_parser();
    fclose(f);
    return res;
}