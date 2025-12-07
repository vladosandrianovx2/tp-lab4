/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_PARSER_TAB_H_INCLUDED
# define YY_YY_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    INT_LIT = 258,                 /* INT_LIT  */
    ID = 259,                      /* ID  */
    STRING_LIT = 260,              /* STRING_LIT  */
    EOL = 261,                     /* EOL  */
    UNKNOWN = 262,                 /* UNKNOWN  */
    QUOTE = 263,                   /* QUOTE  */
    CAR = 264,                     /* CAR  */
    CDR = 265,                     /* CDR  */
    CONS = 266,                    /* CONS  */
    ATOM = 267,                    /* ATOM  */
    EQUAL = 268,                   /* EQUAL  */
    ADD = 269,                     /* ADD  */
    SUB = 270,                     /* SUB  */
    MUL = 271,                     /* MUL  */
    DIVE = 272,                    /* DIVE  */
    REM = 273,                     /* REM  */
    LEQ = 274,                     /* LEQ  */
    COND = 275,                    /* COND  */
    LAMBDA = 276,                  /* LAMBDA  */
    LET = 277,                     /* LET  */
    LETREC = 278,                  /* LETREC  */
    DEFINE = 279,                  /* DEFINE  */
    IF = 280,                      /* IF  */
    NULL_TOKEN = 281,              /* NULL_TOKEN  */
    TRUE_TOKEN = 282,              /* TRUE_TOKEN  */
    FALSE_TOKEN = 283,             /* FALSE_TOKEN  */
    GEQ = 284,                     /* GEQ  */
    EQUAL_OP = 285,                /* EQUAL_OP  */
    NOT_EQUAL = 286,               /* NOT_EQUAL  */
    AND = 287,                     /* AND  */
    OR = 288,                      /* OR  */
    NOT = 289,                     /* NOT  */
    QUOTE_CHAR = 290,              /* QUOTE_CHAR  */
    HASH = 291                     /* HASH  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 22 "Parser.y"

    int int_val;
    char* str_val;
    Reg reg;

#line 106 "Parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_PARSER_TAB_H_INCLUDED  */
