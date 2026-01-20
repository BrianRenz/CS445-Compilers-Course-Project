/* A Bison parser, made by GNU Bison 3.0.4.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015 Free Software Foundation, Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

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

#ifndef YY_YY_PARSER_TAB_H_INCLUDED
# define YY_YY_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 1
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token type.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    EQ = 258,
    NEQ = 259,
    GEQ = 260,
    LEQ = 261,
    MIN = 262,
    MAX = 263,
    INT = 264,
    BOOL = 265,
    CHAR = 266,
    STATIC = 267,
    ID = 268,
    RETURN = 269,
    BREAK = 270,
    ADDASS = 271,
    SUBASS = 272,
    MULASS = 273,
    DIVASS = 274,
    INC = 275,
    DEC = 276,
    AND = 277,
    OR = 278,
    NOT = 279,
    PRECOMPILER = 280,
    NUMCONST = 281,
    BOOLCONST = 282,
    CHARCONST = 283,
    STRINGCONST = 284,
    BY = 285,
    TO = 286,
    IF = 287,
    THEN = 288,
    ELSE = 289,
    WHILE = 290,
    FOR = 291,
    DO = 292,
    ERROR = 293,
    QUOTE = 294,
    UNDERBAR = 295,
    LETDIG = 296,
    CHSIGN = 297,
    SIZEOF = 298,
    LASTTERM = 299
  };
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED

union YYSTYPE
{
#line 59 "parser.y" /* yacc.c:1909  */

   TokenData *tokenData;
   TreeNode *tree;
   ExpType type; //for passing type spec up the tree

#line 105 "parser.tab.h" /* yacc.c:1909  */
};

typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;

int yyparse (void);

#endif /* !YY_YY_PARSER_TAB_H_INCLUDED  */
