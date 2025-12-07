%option noyywrap 
%option yylineno
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Parser.tab.h"

void print_token(const char* token_name);

%}

DIGIT    [0-9]
INTEGER  "-"?{DIGIT}+
ALPHA    [_a-zA-Z]
ALPHA_DIGIT {ALPHA}|{DIGIT}
IDENTIFIER {ALPHA}{ALPHA_DIGIT}*

WHITESPACE [ \t\r\n]
COMMENT    ;[^\n]*

%%

"QUOTE" {
    print_token("QUOTE");
    return QUOTE;
}

"CAR" {
    print_token("CAR");
    return CAR;
}

"CDR" {
    print_token("CDR");
    return CDR;
}

"CONS" {
    print_token("CONS");
    return CONS;
}

"ATOM" {
    print_token("ATOM");
    return ATOM;
}

"EQUAL" {
    print_token("EQUAL");
    return EQUAL;
}

"ADD" {
    print_token("ADD");
    return ADD;
}

"SUB" {
    print_token("SUB");
    return SUB;
}

"MUL" {
    print_token("MUL");
    return MUL;
}

"DIVE" {
    print_token("DIVE");
    return DIVE;
}

"REM" {
    print_token("REM");
    return REM;
}

"LEQ" {
    print_token("LEQ");
    return LEQ;
}

"COND" {
    print_token("COND");
    return COND;
}

"LAMBDA" {
    print_token("LAMBDA");
    return LAMBDA;
}

"LET" {
    print_token("LET");
    return LET;
}

"LETREC" {
    print_token("LETREC");
    return LETREC;
}

"DEFINE" {
    print_token("DEFINE");
    return DEFINE;
}

"IF" {
    print_token("IF");
    return IF;
}

"NULL" {
    print_token("NULL");
    return NULL_TOKEN;
}

"TRUE" {
    print_token("TRUE");
    return TRUE_TOKEN;
}

"FALSE" {
    print_token("FALSE");
    return FALSE_TOKEN;
}

"#" {
    print_token("HASH");
    return HASH;
}

"'" {
    print_token("QUOTE_CHAR");
    return QUOTE_CHAR;
}

{INTEGER} {
    printf("INTEGER: %s\n", yytext);
    yylval.str_val = strdup(yytext);
    return INT_LIT;
}

{IDENTIFIER} {
    printf("IDENTIFIER: %s\n", yytext);
    yylval.str_val = strdup(yytext);
    return ID;
}

"(" {
    print_token("LEFT_PAREN");
    return '(';
}

")" {
    print_token("RIGHT_PAREN");
    return ')';
}

"[" {
    print_token("LEFT_BRACKET");
    return '[';
}

"]" {
    print_token("RIGHT_BRACKET");
    return ']';
}

"." {
    print_token("DOT");
    return '.';
}

"," {
    print_token("COMMA");
    return ',';
}

";" {
    print_token("SEMICOLON");
    return ';';
}

"=" {
    print_token("ASSIGN");
    return '=';
}

"+" {
    print_token("PLUS");
    return '+';
}

"-" {
    print_token("MINUS");
    return '-';
}

"*" {
    print_token("MULTIPLY");
    return '*';
}

"/" {
    print_token("DIVIDE");
    return '/';
}

"%" {
    print_token("MODULO");
    return '%';
}

"<" {
    print_token("LESS");
    return '<';
}

">" {
    print_token("GREATER");
    return '>';
}

"<=" {
    print_token("LESS_EQUAL");
    return LEQ;
}

">=" {
    print_token("GREATER_EQUAL");
    return GEQ;
}

"==" {
    print_token("EQUAL_OP");
    return EQUAL_OP;
}

"!=" {
    print_token("NOT_EQUAL");
    return NOT_EQUAL;
}

"&&" {
    print_token("AND");
    return AND;
}

"||" {
    print_token("OR");
    return OR;
}

"!" {
    print_token("NOT");
    return NOT;
}

"\""[^"\""]*"\"" {
    printf("STRING: %s\n", yytext);
    yylval.str_val = strdup(yytext);
    return STRING_LIT;
}

{WHITESPACE} {
    // Игнорируем пробельные символы
}

{COMMENT} {
    printf("COMMENT: %s\n", yytext);
    // Игнорируем комментарии
}

. {
    printf("UNKNOWN CHARACTER: '%s' at line %d\n", yytext, yylineno);
    return UNKNOWN;
}

%%

void print_token(const char* token_name) {
    printf("TOKEN: %s\n", token_name);
}

int yywrap(void) {
    return 1;
}

// Дополнительные функции для работы с лексером
void init_lexer(void) {
    printf("Lexer initialized\n");
}

void cleanup_lexer(void) {
    printf("Lexer cleanup\n");
}

// Функция для получения текущей позиции в файле
int get_lexer_line(void) {
    return yylineno;
}

// Функция для сброса лексера
void reset_lexer(void) {
    yyrestart(yyin);
}