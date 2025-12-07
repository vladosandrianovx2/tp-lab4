%{
#include <stdio.h>
#include <string.h>
#include "lex.h"
#include "util.h"
#include "compiler.h"
#pragma warning(disable:4996)

void yyerror(const char *str)
{
    fprintf(stderr, "Error: %s\n", str);
}
 
int yywrap()
{
    return 1;
}

int main()
{
    init("example.lisp");
    if (doLexScan()) return 1;
    if (yyparse()) return 1;
    return 0;
}

%}
%union {
    struct Node {
        char type[20];
        char value[100];
        int typeCode;
        void* children;
        int childrenCount;
    } node;
}
%type<node> start s s_sq const const_list params pair_sq pair call_args
%token<node> NUMBER ID OPEN_BRACKET CLOSED_BRACKET CAR CDR QUOTE ATOM ADD MUL SUB DIVE REM LEQ CONS EQUAL LAMBDA COND LET LETREC STRING
%start start
%%

start: s                                            { addChild(&$$, "START", NT_START, 1, &$1); printTree(0, &$$); compileAndWriteResult(&$$, "example.secd"); }
s: OPEN_BRACKET s_sq CLOSED_BRACKET                 { addChild(&$$, "S_SQ", NT_S_SQ, 1, &$2); }
    | ID                                            { addChild(&$$, "S_ID", NT_S_ID, 1, &$1); }
s_sq: QUOTE const                                   { addChild(&$$, "QUOTE", NT_QUOTE, 1, &$2); }
    | CAR s                                         { addChild(&$$, "CAR", NT_CAR, 1, &$2); } 
    | CDR s                                         { addChild(&$$, "CDR", NT_CDR, 1, &$2); }
    | CONS s s                                      { addChild(&$$, "CONS", NT_CONS, 2, &$2, &$3); }
    | ATOM s                                        { addChild(&$$, "ATOM", NT_ATOM, 1, &$2); }
    | EQUAL s s                                     { addChild(&$$, "EQUAL", NT_EQUAL, 2, &$2, &$3); }
    | ADD s s                                       { addChild(&$$, "ADD", NT_ADD, 2, &$2, &$3); }
    | SUB s s                                       { addChild(&$$, "SUB", NT_SUB, 2, &$2, &$3); }
    | MUL s s                                       { addChild(&$$, "MUL", NT_MUL, 2, &$2, &$3); }
    | DIVE s s                                      { addChild(&$$, "DIVE", NT_DIVE, 2, &$2, &$3); }
    | REM s s                                       { addChild(&$$, "REM", NT_REM, 2, &$2, &$3); }
    | LEQ s s                                       { addChild(&$$, "LEQ", NT_LEQ, 2, &$2, &$3); }
    | COND s s s                                    { addChild(&$$, "COND", NT_COND, 3, &$2, &$3, &$4); }
    | LAMBDA OPEN_BRACKET params CLOSED_BRACKET s   { addChild(&$$, "LAMBDA", NT_LAMBDA, 2, &$3, &$5); }
    | LET s pair_sq                                 { addChild(&$$, "LET", NT_LET, 2, &$2, &$3); }
    | LETREC s pair_sq                              { addChild(&$$, "LETREC", NT_LETREC, 2, &$2, &$3); }
    | s call_args                                   { addChild(&$$, "CALL", NT_CALL, 2, &$1, &$2); }
call_args: call_args s                              { addChild(&$$, "CALL_ARGS_NODE", NT_CALL_ARGS_NODE, 2, &$1, &$2); }
    |                                               { addChild(&$$, "CALL_ARGS_END", NT_CALL_ARGS_END, 0, 0); }
const: STRING                                       { addChild(&$$, "CONST_STRING", NT_CONST_STRING, 1, &$1); }
    | ID                                            { addChild(&$$, "CONST_STRING", NT_CONST_STRING, 1, &$1); }
    | NUMBER                                        { addChild(&$$, "CONST_NUMBER", NT_CONST_NUMBER, 1, &$1); }
    | OPEN_BRACKET const_list CLOSED_BRACKET        { addChild(&$$, "CONST_LIST", NT_CONST_LIST, 1, &$2); }
const_list: const_list const                        { addChild(&$$, "CONST_LIST_NODE", NT_CONST_LIST_NODE, 2, &$1, &$2); }
    |                                               { addChild(&$$, "CONST_LIST_END", NT_CONST_LIST_END, 0, 0); }
params: ID params                                   { addChild(&$$, "PARAMS_NODE", NT_PARAMS_NODE, 2, &$1, &$2); }
    |                                               { addChild(&$$, "PARAMS_END", NT_PARAMS_END, 0, 0); }
pair_sq: pair_sq OPEN_BRACKET pair CLOSED_BRACKET   { addChild(&$$, "PAIRS_NODE", NT_PAIRS_NODE, 2, &$1, &$3); }
    |                                               { addChild(&$$, "PAIRS_END", NT_PAIRS_END, 0, 0); }
pair: ID s                                          { addChild(&$$, "PAIR", NT_PAIR, 2, &$1, &$2); }