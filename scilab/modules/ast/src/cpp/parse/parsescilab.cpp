/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
 // -*- C++ -*-
/*
 *  Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 *  Copyright (C) 2008-2010 - DIGITEO - Bruno JOFRET
 *  Copyright (C) 2012 - 2016 - Scilab Enterprises
 *  Copyright (C) 2023 - Dassault Systemes - Bruno JOFRET
 *
 * This file is hereby licensed under the terms of the GNU GPL v2.0,
 * pursuant to article 5.3.4 of the CeCILL v.2.1.
 * This file was originally licensed under the terms of the CeCILL v2.1,
 * and continues to be available under such terms.
 * For more information, see the COPYING file which you should have received
 * along with this program.
 *
 */
#define YYERROR_VERBOSE 1

#define YYDEBUG 1

#define YYLTYPE Location

/*
** This build the tree in verbose mode
** for instance adding CommentExp
** where nothing is needed.
*/
//#define BUILD_DEBUG_AST

#include <string>
#include <sstream>
#include <list>
#include "all.hxx"
#include "parse.hxx"
#include "parser_private.hxx"
#include "location.hxx"
#include "symbol.hxx"
#include "charEncoding.h"
#include "sci_malloc.h"

// #define DEBUG_RULES
#ifdef DEBUG_RULES
    #include <iomanip>
#endif

static void print_rules(const std::string& _parent, const std::string& _rules)
{
#ifdef DEBUG_RULES
    static std::list<std::pair<std::string, std::string> > rules;
    // add a space to perform a find as whole word of _parent in _rules
    rules.emplace_front(_parent+" ", _rules+" ");

    if(_parent == "program")
    {
        std::list<std::pair<std::string, std::string> > last;
        int spaces = 5; // 5 is the size of "|_./ "

        std::cout <<  "--- RULES ---" << std::endl;
        std::cout <<  "|_./ " << _parent << " : " << _rules << std::endl;

        last.emplace_back(rules.front());
        rules.pop_front();
        for(auto r : rules)
        {
            size_t pos = last.back().second.find(r.first);
            while(pos == std::string::npos)
            {
                spaces -= 2;
                last.pop_back();
                if(last.empty())
                {
                    break;
                }
                pos = last.back().second.find(r.first);
            }

            if(last.empty() == false)
            {
                last.back().second.erase(pos, r.first.length());
            }

            spaces += 2;
            last.emplace_back(r);

            std::setfill(" ");
            std::cout << std::setw(spaces) << "|_./ " << r.first << ": " << r.second << std::endl;
        }

        rules.clear();
    }
#endif
}

static void print_rules(const std::string& _parent, const double _value)
{
#ifdef DEBUG_RULES
    std::stringstream ostr;
    ostr << _value;
    print_rules(_parent, ostr.str());
#endif
}

#define StopOnError()                                           \
    {                                                           \
        if(ParserSingleInstance::stopOnFirstError())            \
        {                                                       \
            ParserSingleInstance::setExitStatus(Parser::ParserStatus::Failed);       \
        }                                                       \
    }

#define SetTree(PTR)                                                \
    {                                                               \
        if(ParserSingleInstance::getExitStatus() == Parser::Failed) \
        {                                                           \
            delete PTR;                                             \
            ParserSingleInstance::setTree(nullptr);                 \
        }                                                           \
        else                                                        \
        {                                                           \
            ParserSingleInstance::setTree(PTR);                     \
        }                                                           \
    }




# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

/* Use api.header.include to #include this header
   instead of duplicating it here.  */
#ifndef YY_YY_Y_TAB_H_INCLUDED
# define YY_YY_Y_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 1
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
    DOTS = 258,                    /* "line break"  */
    EOL = 259,                     /* "end of line"  */
    SPACES = 260,                  /* "spaces"  */
    BOOLTRUE = 261,                /* "%t or %T"  */
    BOOLFALSE = 262,               /* "%f or %F"  */
    QUOTE = 263,                   /* "'"  */
    NOT = 264,                     /* "~ or @"  */
    DOLLAR = 265,                  /* "$"  */
    COMMA = 266,                   /* ","  */
    COLON = 267,                   /* ":"  */
    SEMI = 268,                    /* ";"  */
    LPAREN = 269,                  /* "("  */
    RPAREN = 270,                  /* ")"  */
    LBRACK = 271,                  /* "["  */
    RBRACK = 272,                  /* "]"  */
    LBRACE = 273,                  /* "{"  */
    RBRACE = 274,                  /* "}"  */
    DOT = 275,                     /* "."  */
    DOTQUOTE = 276,                /* ".'"  */
    PLUS = 277,                    /* "+"  */
    MINUS = 278,                   /* "-"  */
    TIMES = 279,                   /* "*"  */
    DOTTIMES = 280,                /* ".*"  */
    KRONTIMES = 281,               /* ".*."  */
    CONTROLTIMES = 282,            /* "*."  */
    RDIVIDE = 283,                 /* "/"  */
    DOTRDIVIDE = 284,              /* "./"  */
    CONTROLRDIVIDE = 285,          /* "/."  */
    KRONRDIVIDE = 286,             /* "./."  */
    LDIVIDE = 287,                 /* "\\"  */
    DOTLDIVIDE = 288,              /* ".\\"  */
    CONTROLLDIVIDE = 289,          /* "\\."  */
    KRONLDIVIDE = 290,             /* ".\\."  */
    POWER = 291,                   /* "** or ^"  */
    DOTPOWER = 292,                /* ".^"  */
    EQ = 293,                      /* "=="  */
    NE = 294,                      /* "<> or ~="  */
    LT = 295,                      /* "<"  */
    LE = 296,                      /* "<="  */
    GT = 297,                      /* ">"  */
    GE = 298,                      /* ">="  */
    AND = 299,                     /* "&"  */
    ANDAND = 300,                  /* "&&"  */
    OR = 301,                      /* "|"  */
    OROR = 302,                    /* "||"  */
    ASSIGN = 303,                  /* "="  */
    ARGUMENTS = 304,               /* "arguments"  */
    CLASSDEF = 305,                /* "classdef"  */
    ENUMERATION = 306,             /* "enumeration"  */
    METHODS = 307,                 /* "methods"  */
    PROPERTIES = 308,              /* "properties"  */
    IF = 309,                      /* "if"  */
    THEN = 310,                    /* "then"  */
    ELSE = 311,                    /* "else"  */
    ELSEIF = 312,                  /* "elseif"  */
    END = 313,                     /* "end"  */
    SELECT = 314,                  /* "select"  */
    SWITCH = 315,                  /* "switch"  */
    CASE = 316,                    /* "case"  */
    OTHERWISE = 317,               /* "otherwise"  */
    FUNCTION = 318,                /* "function"  */
    ENDFUNCTION = 319,             /* "endfunction"  */
    FOR = 320,                     /* "for"  */
    WHILE = 321,                   /* "while"  */
    DO = 322,                      /* "do"  */
    BREAK = 323,                   /* "break"  */
    CONTINUE = 324,                /* "continue"  */
    TRY = 325,                     /* "try"  */
    CATCH = 326,                   /* "catch"  */
    RETURN = 327,                  /* "return"  */
    FLEX_ERROR = 328,              /* FLEX_ERROR  */
    STR = 329,                     /* "string"  */
    ID = 330,                      /* "identifier"  */
    VARINT = 331,                  /* "integer"  */
    VARFLOAT = 332,                /* "float"  */
    NUM = 333,                     /* "number"  */
    PATH = 334,                    /* "path"  */
    COMMENT = 335,                 /* "line comment"  */
    BLOCKCOMMENT = 336,            /* "block comment"  */
    TOPLEVEL = 337,                /* TOPLEVEL  */
    HIGHLEVEL = 338,               /* HIGHLEVEL  */
    UPLEVEL = 339,                 /* UPLEVEL  */
    LISTABLE = 340,                /* LISTABLE  */
    CONTROLBREAK = 341,            /* CONTROLBREAK  */
    UMINUS = 342,                  /* UMINUS  */
    UPLUS = 343,                   /* UPLUS  */
    FUNCTIONCALL = 344             /* FUNCTIONCALL  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define DOTS 258
#define EOL 259
#define SPACES 260
#define BOOLTRUE 261
#define BOOLFALSE 262
#define QUOTE 263
#define NOT 264
#define DOLLAR 265
#define COMMA 266
#define COLON 267
#define SEMI 268
#define LPAREN 269
#define RPAREN 270
#define LBRACK 271
#define RBRACK 272
#define LBRACE 273
#define RBRACE 274
#define DOT 275
#define DOTQUOTE 276
#define PLUS 277
#define MINUS 278
#define TIMES 279
#define DOTTIMES 280
#define KRONTIMES 281
#define CONTROLTIMES 282
#define RDIVIDE 283
#define DOTRDIVIDE 284
#define CONTROLRDIVIDE 285
#define KRONRDIVIDE 286
#define LDIVIDE 287
#define DOTLDIVIDE 288
#define CONTROLLDIVIDE 289
#define KRONLDIVIDE 290
#define POWER 291
#define DOTPOWER 292
#define EQ 293
#define NE 294
#define LT 295
#define LE 296
#define GT 297
#define GE 298
#define AND 299
#define ANDAND 300
#define OR 301
#define OROR 302
#define ASSIGN 303
#define ARGUMENTS 304
#define CLASSDEF 305
#define ENUMERATION 306
#define METHODS 307
#define PROPERTIES 308
#define IF 309
#define THEN 310
#define ELSE 311
#define ELSEIF 312
#define END 313
#define SELECT 314
#define SWITCH 315
#define CASE 316
#define OTHERWISE 317
#define FUNCTION 318
#define ENDFUNCTION 319
#define FOR 320
#define WHILE 321
#define DO 322
#define BREAK 323
#define CONTINUE 324
#define TRY 325
#define CATCH 326
#define RETURN 327
#define FLEX_ERROR 328
#define STR 329
#define ID 330
#define VARINT 331
#define VARFLOAT 332
#define NUM 333
#define PATH 334
#define COMMENT 335
#define BLOCKCOMMENT 336
#define TOPLEVEL 337
#define HIGHLEVEL 338
#define UPLEVEL 339
#define LISTABLE 340
#define CONTROLBREAK 341
#define UMINUS 342
#define UPLUS 343
#define FUNCTIONCALL 344

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{

  /* Tokens. */
    double                      number;
    std::wstring*               str;
    std::wstring*               path;
    std::wstring*               comment;

    LineBreakStr*               mute;

    ast::exps_t*                t_list_var;
    ast::exps_t*                t_list_exp;
    ast::Exp*                   t_exp;

    ast::SeqExp*                t_seq_exp;
    ast::ReturnExp*             t_return_exp;

    ast::ArgumentsExp*          t_arguments_exp;
    ast::IfExp*                 t_if_exp;
    ast::WhileExp*              t_while_exp;
    ast::ForExp*                t_for_exp;
    ast::TryCatchExp*           t_try_exp;
    ast::SelectExp*             t_select_exp;
    ast::CaseExp*               t_case_exp;
    ast::exps_t*                t_list_case;

    ast::CallExp*               t_call_exp;

    ast::MathExp*               t_math_exp;

    ast::OpExp*                 t_op_exp;
    ast::OpExp::Oper            t_op_exp_oper;
    ast::LogicalOpExp::Oper     t_lop_exp_oper;

    ast::AssignExp*             t_assign_exp;

    ast::StringExp*             t_string_exp;

    ast::ListExp*               t_implicit_list;

    ast::MatrixExp*             t_matrix_exp;
    ast::MatrixLineExp*         t_matrixline_exp;
    ast::exps_t*                t_list_mline;

    ast::CellExp*               t_cell_exp;

    ast::CellCallExp*           t_cell_call_exp;

    ast::FunctionDec*           t_function_dec;
    ast::ArgumentDec*           t_argument_dec;

    ast::ArrayListExp*          t_arraylist_exp;
    ast::AssignListExp*         t_assignlist_exp;
    ast::ArrayListVar*          t_arraylist_var;

    ast::SimpleVar*             t_simple_var;


};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif

/* Location type.  */
#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE YYLTYPE;
struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
};
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif


extern YYSTYPE yylval;
extern YYLTYPE yylloc;

int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_DOTS = 3,                       /* "line break"  */
  YYSYMBOL_EOL = 4,                        /* "end of line"  */
  YYSYMBOL_SPACES = 5,                     /* "spaces"  */
  YYSYMBOL_BOOLTRUE = 6,                   /* "%t or %T"  */
  YYSYMBOL_BOOLFALSE = 7,                  /* "%f or %F"  */
  YYSYMBOL_QUOTE = 8,                      /* "'"  */
  YYSYMBOL_NOT = 9,                        /* "~ or @"  */
  YYSYMBOL_DOLLAR = 10,                    /* "$"  */
  YYSYMBOL_COMMA = 11,                     /* ","  */
  YYSYMBOL_COLON = 12,                     /* ":"  */
  YYSYMBOL_SEMI = 13,                      /* ";"  */
  YYSYMBOL_LPAREN = 14,                    /* "("  */
  YYSYMBOL_RPAREN = 15,                    /* ")"  */
  YYSYMBOL_LBRACK = 16,                    /* "["  */
  YYSYMBOL_RBRACK = 17,                    /* "]"  */
  YYSYMBOL_LBRACE = 18,                    /* "{"  */
  YYSYMBOL_RBRACE = 19,                    /* "}"  */
  YYSYMBOL_DOT = 20,                       /* "."  */
  YYSYMBOL_DOTQUOTE = 21,                  /* ".'"  */
  YYSYMBOL_PLUS = 22,                      /* "+"  */
  YYSYMBOL_MINUS = 23,                     /* "-"  */
  YYSYMBOL_TIMES = 24,                     /* "*"  */
  YYSYMBOL_DOTTIMES = 25,                  /* ".*"  */
  YYSYMBOL_KRONTIMES = 26,                 /* ".*."  */
  YYSYMBOL_CONTROLTIMES = 27,              /* "*."  */
  YYSYMBOL_RDIVIDE = 28,                   /* "/"  */
  YYSYMBOL_DOTRDIVIDE = 29,                /* "./"  */
  YYSYMBOL_CONTROLRDIVIDE = 30,            /* "/."  */
  YYSYMBOL_KRONRDIVIDE = 31,               /* "./."  */
  YYSYMBOL_LDIVIDE = 32,                   /* "\\"  */
  YYSYMBOL_DOTLDIVIDE = 33,                /* ".\\"  */
  YYSYMBOL_CONTROLLDIVIDE = 34,            /* "\\."  */
  YYSYMBOL_KRONLDIVIDE = 35,               /* ".\\."  */
  YYSYMBOL_POWER = 36,                     /* "** or ^"  */
  YYSYMBOL_DOTPOWER = 37,                  /* ".^"  */
  YYSYMBOL_EQ = 38,                        /* "=="  */
  YYSYMBOL_NE = 39,                        /* "<> or ~="  */
  YYSYMBOL_LT = 40,                        /* "<"  */
  YYSYMBOL_LE = 41,                        /* "<="  */
  YYSYMBOL_GT = 42,                        /* ">"  */
  YYSYMBOL_GE = 43,                        /* ">="  */
  YYSYMBOL_AND = 44,                       /* "&"  */
  YYSYMBOL_ANDAND = 45,                    /* "&&"  */
  YYSYMBOL_OR = 46,                        /* "|"  */
  YYSYMBOL_OROR = 47,                      /* "||"  */
  YYSYMBOL_ASSIGN = 48,                    /* "="  */
  YYSYMBOL_ARGUMENTS = 49,                 /* "arguments"  */
  YYSYMBOL_CLASSDEF = 50,                  /* "classdef"  */
  YYSYMBOL_ENUMERATION = 51,               /* "enumeration"  */
  YYSYMBOL_METHODS = 52,                   /* "methods"  */
  YYSYMBOL_PROPERTIES = 53,                /* "properties"  */
  YYSYMBOL_IF = 54,                        /* "if"  */
  YYSYMBOL_THEN = 55,                      /* "then"  */
  YYSYMBOL_ELSE = 56,                      /* "else"  */
  YYSYMBOL_ELSEIF = 57,                    /* "elseif"  */
  YYSYMBOL_END = 58,                       /* "end"  */
  YYSYMBOL_SELECT = 59,                    /* "select"  */
  YYSYMBOL_SWITCH = 60,                    /* "switch"  */
  YYSYMBOL_CASE = 61,                      /* "case"  */
  YYSYMBOL_OTHERWISE = 62,                 /* "otherwise"  */
  YYSYMBOL_FUNCTION = 63,                  /* "function"  */
  YYSYMBOL_ENDFUNCTION = 64,               /* "endfunction"  */
  YYSYMBOL_FOR = 65,                       /* "for"  */
  YYSYMBOL_WHILE = 66,                     /* "while"  */
  YYSYMBOL_DO = 67,                        /* "do"  */
  YYSYMBOL_BREAK = 68,                     /* "break"  */
  YYSYMBOL_CONTINUE = 69,                  /* "continue"  */
  YYSYMBOL_TRY = 70,                       /* "try"  */
  YYSYMBOL_CATCH = 71,                     /* "catch"  */
  YYSYMBOL_RETURN = 72,                    /* "return"  */
  YYSYMBOL_FLEX_ERROR = 73,                /* FLEX_ERROR  */
  YYSYMBOL_STR = 74,                       /* "string"  */
  YYSYMBOL_ID = 75,                        /* "identifier"  */
  YYSYMBOL_VARINT = 76,                    /* "integer"  */
  YYSYMBOL_VARFLOAT = 77,                  /* "float"  */
  YYSYMBOL_NUM = 78,                       /* "number"  */
  YYSYMBOL_PATH = 79,                      /* "path"  */
  YYSYMBOL_COMMENT = 80,                   /* "line comment"  */
  YYSYMBOL_BLOCKCOMMENT = 81,              /* "block comment"  */
  YYSYMBOL_TOPLEVEL = 82,                  /* TOPLEVEL  */
  YYSYMBOL_HIGHLEVEL = 83,                 /* HIGHLEVEL  */
  YYSYMBOL_UPLEVEL = 84,                   /* UPLEVEL  */
  YYSYMBOL_LISTABLE = 85,                  /* LISTABLE  */
  YYSYMBOL_CONTROLBREAK = 86,              /* CONTROLBREAK  */
  YYSYMBOL_UMINUS = 87,                    /* UMINUS  */
  YYSYMBOL_UPLUS = 88,                     /* UPLUS  */
  YYSYMBOL_FUNCTIONCALL = 89,              /* FUNCTIONCALL  */
  YYSYMBOL_YYACCEPT = 90,                  /* $accept  */
  YYSYMBOL_program = 91,                   /* program  */
  YYSYMBOL_expressions = 92,               /* expressions  */
  YYSYMBOL_recursiveExpression = 93,       /* recursiveExpression  */
  YYSYMBOL_expressionLineBreak = 94,       /* expressionLineBreak  */
  YYSYMBOL_expression = 95,                /* expression  */
  YYSYMBOL_implicitFunctionCall = 96,      /* implicitFunctionCall  */
  YYSYMBOL_implicitCallable = 97,          /* implicitCallable  */
  YYSYMBOL_functionCall = 98,              /* functionCall  */
  YYSYMBOL_simpleFunctionCall = 99,        /* simpleFunctionCall  */
  YYSYMBOL_functionArgs = 100,             /* functionArgs  */
  YYSYMBOL_classDeclaration = 101,         /* classDeclaration  */
  YYSYMBOL_superClassList = 102,           /* superClassList  */
  YYSYMBOL_enumerationDeclaration = 103,   /* enumerationDeclaration  */
  YYSYMBOL_enumerationBody = 104,          /* enumerationBody  */
  YYSYMBOL_propertiesDeclaration = 105,    /* propertiesDeclaration  */
  YYSYMBOL_propertiesBody = 106,           /* propertiesBody  */
  YYSYMBOL_methodsDeclaration = 107,       /* methodsDeclaration  */
  YYSYMBOL_methodsBody = 108,              /* methodsBody  */
  YYSYMBOL_functionDeclaration = 109,      /* functionDeclaration  */
  YYSYMBOL_endfunction = 110,              /* endfunction  */
  YYSYMBOL_functionDeclarationReturns = 111, /* functionDeclarationReturns  */
  YYSYMBOL_functionDeclarationArguments = 112, /* functionDeclarationArguments  */
  YYSYMBOL_idList = 113,                   /* idList  */
  YYSYMBOL_declarationBreak = 114,         /* declarationBreak  */
  YYSYMBOL_functionBody = 115,             /* functionBody  */
  YYSYMBOL_condition = 116,                /* condition  */
  YYSYMBOL_comparison = 117,               /* comparison  */
  YYSYMBOL_rightComparable = 118,          /* rightComparable  */
  YYSYMBOL_operation = 119,                /* operation  */
  YYSYMBOL_rightOperand = 120,             /* rightOperand  */
  YYSYMBOL_listableBegin = 121,            /* listableBegin  */
  YYSYMBOL_listableEnd = 122,              /* listableEnd  */
  YYSYMBOL_variable = 123,                 /* variable  */
  YYSYMBOL_variableFields = 124,           /* variableFields  */
  YYSYMBOL_cell = 125,                     /* cell  */
  YYSYMBOL_matrix = 126,                   /* matrix  */
  YYSYMBOL_matrixOrCellLines = 127,        /* matrixOrCellLines  */
  YYSYMBOL_matrixOrCellLineBreak = 128,    /* matrixOrCellLineBreak  */
  YYSYMBOL_matrixOrCellLine = 129,         /* matrixOrCellLine  */
  YYSYMBOL_matrixOrCellColumns = 130,      /* matrixOrCellColumns  */
  YYSYMBOL_matrixOrCellColumnsBreak = 131, /* matrixOrCellColumnsBreak  */
  YYSYMBOL_variableDeclaration = 132,      /* variableDeclaration  */
  YYSYMBOL_assignable = 133,               /* assignable  */
  YYSYMBOL_multipleResults = 134,          /* multipleResults  */
  YYSYMBOL_argumentsControl = 135,         /* argumentsControl  */
  YYSYMBOL_argumentsDeclarations = 136,    /* argumentsDeclarations  */
  YYSYMBOL_argumentDeclaration = 137,      /* argumentDeclaration  */
  YYSYMBOL_argumentName = 138,             /* argumentName  */
  YYSYMBOL_argumentDimension = 139,        /* argumentDimension  */
  YYSYMBOL_argumentValidators = 140,       /* argumentValidators  */
  YYSYMBOL_argumentDefaultValue = 141,     /* argumentDefaultValue  */
  YYSYMBOL_ifControl = 142,                /* ifControl  */
  YYSYMBOL_thenBody = 143,                 /* thenBody  */
  YYSYMBOL_elseBody = 144,                 /* elseBody  */
  YYSYMBOL_ifConditionBreak = 145,         /* ifConditionBreak  */
  YYSYMBOL_then = 146,                     /* then  */
  YYSYMBOL_else = 147,                     /* else  */
  YYSYMBOL_elseIfControl = 148,            /* elseIfControl  */
  YYSYMBOL_selectControl = 149,            /* selectControl  */
  YYSYMBOL_select = 150,                   /* select  */
  YYSYMBOL_defaultCase = 151,              /* defaultCase  */
  YYSYMBOL_selectable = 152,               /* selectable  */
  YYSYMBOL_selectConditionBreak = 153,     /* selectConditionBreak  */
  YYSYMBOL_casesControl = 154,             /* casesControl  */
  YYSYMBOL_caseBody = 155,                 /* caseBody  */
  YYSYMBOL_caseControlBreak = 156,         /* caseControlBreak  */
  YYSYMBOL_forControl = 157,               /* forControl  */
  YYSYMBOL_forIterator = 158,              /* forIterator  */
  YYSYMBOL_forConditionBreak = 159,        /* forConditionBreak  */
  YYSYMBOL_forBody = 160,                  /* forBody  */
  YYSYMBOL_whileControl = 161,             /* whileControl  */
  YYSYMBOL_whileBody = 162,                /* whileBody  */
  YYSYMBOL_whileConditionBreak = 163,      /* whileConditionBreak  */
  YYSYMBOL_tryControl = 164,               /* tryControl  */
  YYSYMBOL_catchBody = 165,                /* catchBody  */
  YYSYMBOL_returnControl = 166,            /* returnControl  */
  YYSYMBOL_comments = 167,                 /* comments  */
  YYSYMBOL_lineEnd = 168,                  /* lineEnd  */
  YYSYMBOL_keywords = 169                  /* keywords  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int16 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  112
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   3829

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  90
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  80
/* YYNRULES -- Number of rules.  */
#define YYNRULES  448
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  699

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   344


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    87,    88,    89
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   434,   434,   435,   436,   445,   460,   464,   470,   477,
     484,   499,   511,   519,   528,   549,   550,   551,   552,   553,
     554,   562,   563,   564,   565,   566,   567,   568,   569,   570,
     571,   572,   573,   574,   575,   576,   577,   578,   592,   598,
     614,   615,   621,   627,   633,   634,   635,   636,   637,   644,
     652,   654,   664,   665,   666,   667,   668,   691,   692,   693,
     694,   695,   696,   697,   698,   699,   700,   701,   702,   703,
     704,   720,   721,   722,   723,   724,   725,   726,   727,   728,
     729,   730,   731,   732,   733,   734,   735,   736,   737,   738,
     739,   740,   741,   742,   743,   751,   752,   760,   768,   769,
     770,   771,   779,   788,   789,   797,   805,   806,   814,   826,
     835,   845,   873,   874,   882,   890,   891,   892,   900,   906,
     919,   920,   921,   922,   923,   931,   937,   952,   953,   961,
     968,   983,   984,   985,   987,   988,   989,   991,   992,   993,
     995,   996,   997,   999,  1000,  1001,  1003,  1004,  1005,  1007,
    1008,  1009,  1011,  1012,  1013,  1015,  1016,  1017,  1019,  1020,
    1021,  1029,  1036,  1043,  1044,  1045,  1046,  1047,  1048,  1049,
    1050,  1051,  1052,  1053,  1054,  1055,  1056,  1057,  1058,  1067,
    1068,  1070,  1071,  1073,  1074,  1075,  1076,  1077,  1078,  1079,
    1080,  1082,  1083,  1084,  1085,  1086,  1087,  1088,  1089,  1091,
    1092,  1093,  1094,  1095,  1096,  1097,  1098,  1106,  1107,  1115,
    1116,  1117,  1125,  1126,  1127,  1128,  1129,  1135,  1136,  1137,
    1142,  1147,  1148,  1149,  1150,  1151,  1152,  1153,  1154,  1155,
    1156,  1157,  1158,  1159,  1160,  1161,  1162,  1163,  1171,  1176,
    1181,  1187,  1193,  1199,  1211,  1212,  1213,  1218,  1223,  1229,
    1235,  1236,  1245,  1246,  1247,  1248,  1249,  1250,  1251,  1252,
    1260,  1261,  1271,  1272,  1273,  1274,  1282,  1283,  1291,  1292,
    1293,  1294,  1295,  1296,  1297,  1298,  1299,  1307,  1308,  1316,
    1317,  1318,  1319,  1321,  1322,  1324,  1325,  1334,  1335,  1336,
    1337,  1338,  1339,  1340,  1341,  1342,  1349,  1357,  1358,  1371,
    1376,  1381,  1387,  1398,  1407,  1422,  1423,  1430,  1431,  1438,
    1439,  1446,  1447,  1448,  1456,  1457,  1468,  1476,  1482,  1497,
    1503,  1520,  1521,  1522,  1523,  1524,  1532,  1533,  1534,  1535,
    1536,  1537,  1545,  1546,  1547,  1548,  1549,  1550,  1558,  1564,
    1578,  1594,  1595,  1606,  1607,  1626,  1627,  1635,  1636,  1637,
    1638,  1639,  1640,  1641,  1649,  1650,  1658,  1659,  1660,  1661,
    1662,  1670,  1671,  1672,  1673,  1674,  1675,  1679,  1685,  1700,
    1701,  1702,  1703,  1704,  1705,  1706,  1707,  1708,  1709,  1710,
    1711,  1719,  1720,  1728,  1729,  1738,  1739,  1740,  1741,  1742,
    1743,  1744,  1745,  1749,  1755,  1770,  1778,  1784,  1799,  1800,
    1801,  1802,  1803,  1804,  1805,  1806,  1807,  1808,  1809,  1810,
    1811,  1812,  1813,  1814,  1815,  1816,  1824,  1825,  1840,  1846,
    1852,  1858,  1864,  1872,  1887,  1888,  1889,  1896,  1897,  1905,
    1906,  1914,  1915,  1916,  1917,  1918,  1919,  1920,  1921,  1922,
    1923,  1924,  1925,  1926,  1927,  1928,  1929,  1930,  1931
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  static const char *const yy_sname[] =
  {
  "end of file", "error", "invalid token", "line break", "end of line",
  "spaces", "%t or %T", "%f or %F", "'", "~ or @", "$", ",", ":", ";", "(",
  ")", "[", "]", "{", "}", ".", ".'", "+", "-", "*", ".*", ".*.", "*.",
  "/", "./", "/.", "./.", "\\", ".\\", "\\.", ".\\.", "** or ^", ".^",
  "==", "<> or ~=", "<", "<=", ">", ">=", "&", "&&", "|", "||", "=",
  "arguments", "classdef", "enumeration", "methods", "properties", "if",
  "then", "else", "elseif", "end", "select", "switch", "case", "otherwise",
  "function", "endfunction", "for", "while", "do", "break", "continue",
  "try", "catch", "return", "FLEX_ERROR", "string", "identifier",
  "integer", "float", "number", "path", "line comment", "block comment",
  "TOPLEVEL", "HIGHLEVEL", "UPLEVEL", "LISTABLE", "CONTROLBREAK", "UMINUS",
  "UPLUS", "FUNCTIONCALL", "$accept", "program", "expressions",
  "recursiveExpression", "expressionLineBreak", "expression",
  "implicitFunctionCall", "implicitCallable", "functionCall",
  "simpleFunctionCall", "functionArgs", "classDeclaration",
  "superClassList", "enumerationDeclaration", "enumerationBody",
  "propertiesDeclaration", "propertiesBody", "methodsDeclaration",
  "methodsBody", "functionDeclaration", "endfunction",
  "functionDeclarationReturns", "functionDeclarationArguments", "idList",
  "declarationBreak", "functionBody", "condition", "comparison",
  "rightComparable", "operation", "rightOperand", "listableBegin",
  "listableEnd", "variable", "variableFields", "cell", "matrix",
  "matrixOrCellLines", "matrixOrCellLineBreak", "matrixOrCellLine",
  "matrixOrCellColumns", "matrixOrCellColumnsBreak", "variableDeclaration",
  "assignable", "multipleResults", "argumentsControl",
  "argumentsDeclarations", "argumentDeclaration", "argumentName",
  "argumentDimension", "argumentValidators", "argumentDefaultValue",
  "ifControl", "thenBody", "elseBody", "ifConditionBreak", "then", "else",
  "elseIfControl", "selectControl", "select", "defaultCase", "selectable",
  "selectConditionBreak", "casesControl", "caseBody", "caseControlBreak",
  "forControl", "forIterator", "forConditionBreak", "forBody",
  "whileControl", "whileBody", "whileConditionBreak", "tryControl",
  "catchBody", "returnControl", "comments", "lineEnd", "keywords", YY_NULLPTR
  };
  return yy_sname[yysymbol];
}
#endif

#define YYPACT_NINF (-548)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-424)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    1362,  -548,  -548,  -548,  -548,  3150,  -548,  -548,  -548,  3150,
    1888,  2383,  3150,  3150,    49,    52,   160,  3150,  -548,  -548,
      44,    41,  3150,  -548,  -548,  1546,  3150,  -548,   143,  -548,
    -548,  -548,  -548,   175,  -548,  1281,  1452,    76,   161,  3329,
    -548,  -548,  -548,  -548,  -548,  3450,  -548,  -548,  -548,   138,
    -548,  -548,  -548,  -548,  3150,  -548,  -548,  -548,  -548,  1888,
     318,   109,   193,  3370,  3410,   355,   470,  -548,  -548,  3490,
    3530,  1966,  -548,   709,  2458,  -548,  2476,   907,   276,   297,
     276,   297,   118,    28,  2605,  3490,   195,  3530,    11,   103,
     120,   240,    29,  1858,  2248,  2248,  -548,   174,  3490,  3530,
    -548,  -548,  -548,  2122,  2569,  -548,  -548,  -548,  -548,  -548,
    -548,   234,  -548,    86,  -548,  -548,  -548,  -548,   268,   274,
     234,  -548,  3150,  2587,  3732,  -548,  3150,  3150,  3150,  3150,
    3150,  3150,  3150,  3150,  3150,  3150,  3150,  3150,  3150,  3150,
    3150,  3150,  2714,  2787,  2805,  2823,  2896,  2914,  2932,  3005,
    3023,  3041,  2678,  -548,  -548,   279,  -548,  -548,  2605,  1519,
    -548,  3150,  3150,  -548,  -548,  -548,  2696,  3490,  3530,    99,
    1047,  2587,  3754,  2605,  3179,  3150,  -548,  3150,  -548,  3150,
    -548,  -548,  2044,  1093,  -548,  -548,  1654,  -548,  -548,  -548,
     246,  -548,  3490,  3530,   177,  1810,  -548,  2494,  2268,  -548,
    2343,  -548,  -548,   294,   331,   153,    12,   324,  -548,   344,
     346,   278,   360,   372,  -548,  3114,  -548,   155,  3329,   361,
    3450,  -548,  -548,   374,   380,   295,   332,  1780,   342,  -548,
     390,   417,    66,   391,   100,   399,  3150,  -548,   434,   461,
     312,   316,   465,  2014,  -548,  -548,  -548,  -548,  1624,  -548,
     429,  -548,   215,   395,   268,   274,   274,   914,  2181,  -548,
     443,  -548,  -548,  -548,  -548,  -548,  -548,  -548,  -548,  -548,
    -548,  -548,  -548,  -548,  -548,  -548,  -548,  -548,  -548,   424,
     425,  1292,  3748,  1292,  3748,   276,   297,   276,   297,   276,
     297,   276,   297,   276,   297,   276,   297,   276,   297,   276,
     297,   276,   297,   276,   297,   276,   297,   276,   297,   276,
     297,   276,   297,  -548,  1369,  3718,  -548,  1369,  3718,  -548,
    1369,  3718,  -548,  1369,  3718,  -548,  1369,  3718,  -548,  1369,
    3718,  -548,  3646,  3682,  -548,  3646,  3682,  -548,  3570,  3608,
    -548,  3570,  3608,  -548,  3490,  3530,  -548,  3150,   444,    51,
     198,   427,   430,   276,   297,   276,   297,  -548,  3490,  3530,
    -548,  -548,   477,   479,   326,   104,  -548,   445,  -548,  -548,
     446,   318,  -548,  -548,  3490,  3530,  3490,  3530,  3490,  3530,
    -548,  1732,  -548,  -548,  -548,  -548,  -548,  -548,  3490,  3530,
     177,  -548,  2363,  -548,  -548,   410,  -548,  -548,   485,    12,
    -548,  2605,    16,  -548,  -548,  -548,    34,  -548,   100,   100,
     100,  -548,   100,   100,   100,  -548,  3329,  3450,  -548,  3132,
    -548,  -548,  -548,  -548,   487,  -548,    19,   420,   448,   422,
    -548,   452,   484,  1936,  3150,  3490,  3530,   135,  -548,  -548,
    -548,   495,   496,  -548,   498,   499,  -548,  -548,   447,   449,
    -548,  -548,  -548,   274,   456,   914,  2181,   458,   318,   497,
    -548,  -548,   104,  3150,   506,   352,   117,  -548,  -548,  -548,
    -548,  -548,  -548,  -548,   453,  2605,   493,   466,   438,   383,
     -27,   454,   440,   364,   251,   460,  -548,  3329,  3450,  -548,
    -548,   345,  3150,  -548,  2092,   462,   484,   441,  -548,  -548,
     100,  -548,   167,   504,  -548,   518,   520,   521,  2170,  -548,
    -548,  -548,  -548,  -548,  -548,   381,  3244,  3289,  -548,  -548,
    3150,   382,  -548,  2092,  3150,   522,  -548,   241,   466,  3150,
    -548,  -548,  -548,   100,   100,   100,    45,   100,    80,   289,
     100,   129,   100,  -548,   100,   100,  -548,   100,   100,  -548,
    -548,   523,   524,   195,  -548,   472,  -548,   100,   484,  1936,
    -548,  -548,  -548,   135,  -548,  -548,  -548,  -548,   473,  -548,
    2092,  -548,   528,   529,   385,  1702,  1702,  3244,  3289,  -548,
     530,   531,   478,  3244,  3289,  -548,  -548,  -548,  3490,  3530,
     393,   353,   480,  -548,  -548,  -548,    45,   100,  -548,   100,
    -548,  -548,   100,  -548,   204,    21,   206,   264,  -548,  -548,
    1780,  -548,  1936,   100,   167,  2170,  -548,   482,  -548,  -548,
    -548,   533,   537,  -548,  -548,  -548,  1702,  1702,  -548,  -548,
    -548,  1702,  1702,  -548,   100,   100,  -548,   100,   100,  -548,
    -548,  -548,  -548,  -548,  -548,   100,  -548,   100,  -548,   100,
    -548,   100,   363,   167,  1936,  -548,   494,  -548,  -548,  -548,
    -548,  -548,  -548,  -548,   216,   373,   218,   341,   500,   502,
     508,   510,  2092,  -548,  -548,   167,  -548,  -548,   100,  -548,
     100,  -548,   100,  -548,   100,  -548,  -548,  -548,  -548,  -548,
    -548,   514,   516,   526,   536,  -548,  -548,  -548,  -548
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       0,    37,    17,   230,   231,     0,   229,    16,    15,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   345,   346,
       0,     0,     0,    33,    34,     0,   424,   228,   224,   225,
     227,   226,    36,     0,     2,     0,     0,     9,    32,    23,
      50,    22,    21,   234,   223,    31,   222,   221,    24,     0,
     293,    25,    26,    27,     0,    28,    29,    30,    35,     0,
     224,   213,   212,     0,     0,     0,     0,   259,   276,   275,
     274,     0,   261,     0,     0,   251,     0,     0,   166,   165,
     164,   163,     0,     0,     0,   127,   331,   128,     0,   117,
       0,     0,     0,     0,     0,     0,   418,     0,   426,   425,
      46,    47,    45,     0,     0,    44,    40,    41,    43,    42,
      49,    39,     1,     7,    20,    19,    18,     3,    10,    14,
      38,   177,     0,     0,     0,   178,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   130,   162,   211,   220,   175,     0,     0,
     176,     0,     0,   129,   161,   219,     0,   355,   354,     0,
       0,     0,     0,     0,     0,     0,    51,     0,   232,     0,
     233,   258,     0,     0,   252,   260,     0,   263,   278,   262,
     256,   272,   271,   270,   266,     0,   250,     0,     0,   244,
       0,   248,   298,   305,     0,     0,     0,   308,   429,   123,
     121,     0,     0,     0,   120,    61,    59,   224,    58,     0,
      57,    60,   325,   323,   321,   326,   330,     0,     0,   119,
       0,   114,     0,     0,     0,     0,     0,   407,   398,   399,
     403,   400,     0,     0,   419,   421,   420,   417,     0,    54,
       0,    55,     0,     0,     8,    11,    13,   208,   207,   237,
       0,   431,   432,   433,   434,   435,   436,   437,   439,   438,
     440,   441,   442,   443,   444,   445,   446,   447,   448,   217,
     218,   180,   179,   182,   181,   184,   183,   186,   185,   188,
     187,   190,   189,   192,   191,   194,   193,   198,   197,   196,
     195,   200,   199,   202,   201,   206,   205,   204,   203,   170,
     169,   174,   173,   145,   144,   143,   148,   147,   146,   154,
     153,   152,   160,   159,   158,   151,   150,   149,   157,   156,
     155,   133,   132,   131,   136,   135,   134,   139,   138,   137,
     142,   141,   140,   284,   282,   281,   286,     0,     0,     0,
     214,   216,   215,   168,   167,   172,   171,   283,   280,   279,
     285,   356,   359,   360,     0,     0,   256,     0,   217,   218,
       0,   214,   216,   215,   241,   242,   243,   240,   239,   238,
     253,     0,   257,   254,   264,   265,   277,   273,   269,   268,
     267,   245,     0,   249,   246,     0,   302,   297,     0,     0,
     301,     0,   310,   124,   122,    95,     0,   430,     0,     0,
       0,    93,     0,     0,     0,    64,    63,    62,    65,    66,
      56,   324,   322,   329,   327,   317,     0,     0,     0,     0,
     116,     0,   117,     0,     0,   383,   384,   392,   408,   409,
     413,   404,   405,   410,   401,   402,   406,   396,     0,     0,
      52,    53,    48,    12,   236,   210,   209,   235,     0,     0,
     357,   358,     0,     0,     0,     0,     0,   236,   235,   255,
     247,   306,   300,   299,     0,     0,   310,   313,     0,     0,
       0,     0,     0,     0,     0,     0,    69,    68,    67,    70,
     328,   332,     0,   314,     0,     0,   117,     0,   118,   115,
       0,   125,     0,     0,   385,   388,   386,   390,     0,   414,
     415,   411,   412,   395,   416,     0,   380,   380,   427,   341,
       0,   348,   347,     0,     0,     0,   307,     0,   313,     0,
     303,    96,    94,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    71,     0,     0,    81,     0,     0,    91,
     335,   333,   334,   331,   319,     0,   316,     0,   117,     0,
     113,   112,   111,   392,   389,   387,   391,   393,     0,   343,
       0,   372,   370,   371,   369,     0,     0,   380,   380,   351,
     349,   350,     0,   380,   380,   428,   309,   304,   312,   311,
       0,     0,     0,   100,   101,    97,     0,     0,   105,     0,
     107,   102,     0,   104,     0,     0,     0,     0,   336,   337,
       0,   315,     0,     0,     0,     0,   381,     0,   374,   375,
     373,   376,   378,   367,   362,   361,     0,     0,   352,   353,
     342,     0,     0,    72,     0,     0,    82,     0,     0,    92,
      98,    99,   106,   103,    73,     0,    75,     0,    83,     0,
      85,     0,   338,     0,     0,   108,     0,   344,   377,   379,
     366,   365,   364,   363,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   340,   110,     0,   382,    74,     0,    76,
       0,    84,     0,    86,     0,    77,    79,    87,    89,   339,
     109,     0,     0,     0,     0,    78,    80,    88,    90
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -548,  -548,     0,  -548,   -30,   507,  -548,   513,   674,  -437,
    -101,  -548,  -548,  -467,  -548,  -460,  -548,  -470,  -548,  -376,
    -547,  -548,  -414,   321,   358,  -539,   -21,  -548,   -35,  -548,
      73,  -548,   281,  1079,  -548,  -548,  -548,    96,   362,   -50,
      -5,  -548,   -73,  -548,  -548,  -548,  -548,  -200,  -548,  -548,
      79,    36,  -548,   -54,  -508,   337,    23,  -422,   -74,  -548,
    -548,    65,  -548,   222,   126,  -417,  -395,  -548,   148,    32,
     -18,  -548,  -548,  -548,  -548,   350,  -115,  -548,  -198,    70
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,    33,   623,    35,    36,    37,    38,   111,    39,    40,
     219,    41,   406,   412,   538,   413,   541,   414,   539,    42,
     562,   230,   234,   231,   213,   502,    86,    43,   153,    44,
     154,   155,   156,    45,    65,    46,    47,    71,   194,    72,
      73,   195,    48,    49,    50,    51,   205,   206,   207,   402,
     477,   530,    52,   426,   555,   226,   227,   522,   495,    53,
      54,   523,   169,   365,   465,   624,   575,    55,   437,   508,
     568,    56,   448,   243,    57,    97,    58,   466,   214,   280
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      34,    92,   250,   252,   494,   399,    77,   119,   400,   535,
     163,   221,   533,   545,   548,   582,   208,   547,   500,   534,
     614,   185,   260,   544,    16,    96,   185,   163,   228,   163,
     221,   221,   208,   237,   475,   163,   117,   346,   208,   209,
     238,   210,   239,   537,   163,   209,   163,   210,   536,   208,
     221,   360,   163,    82,   170,    90,   209,   348,   210,   103,
      88,   183,   617,   104,   163,   349,   186,   655,   211,   198,
     367,   200,   370,   653,   410,   491,   492,   493,   478,   646,
       2,   430,   557,   255,   240,   221,   229,     7,   256,     8,
       2,   476,   212,   244,   245,   246,   241,     7,   221,     8,
     221,   597,    16,   361,   208,   540,   674,    76,   212,   242,
     362,   209,   363,   210,   212,   675,    91,   232,   164,    89,
     635,   638,   576,   171,   637,   212,   458,    83,   690,   172,
     634,    16,   185,   163,   645,   164,   649,   164,   595,   504,
     651,   229,   418,   164,   613,   647,   505,   185,   506,   100,
     101,   233,   164,   102,   164,   596,   118,   103,   163,   625,
     164,   104,   182,   599,   689,   463,   254,   100,   101,   103,
     197,   102,   164,   104,    84,   112,   202,   381,   524,   364,
     212,   384,   626,   627,   464,   163,   166,   601,   631,   632,
     385,  -292,   392,   203,   678,   235,   682,   525,   204,   222,
     684,   473,   507,  -292,   203,   680,   223,   173,   224,   660,
     661,   397,   103,   174,   662,   663,   104,   105,   106,   107,
     108,   109,   110,   163,   453,   560,   419,   425,   203,   352,
     672,   561,   247,   398,   451,   105,   106,   107,   108,   109,
     110,   164,   369,   447,   373,   248,  -287,   163,    96,   163,
     225,   163,   419,   163,   253,   163,   409,   163,   409,   163,
     586,   163,   644,   163,   648,   163,   164,   163,   409,   163,
     409,   163,     2,   163,   677,   163,   681,   163,   114,     7,
     163,     8,   542,   163,   121,   115,   163,   116,   236,   163,
     171,   347,   163,   164,  -296,   163,   172,   125,   163,   222,
     474,   163,   408,   409,   163,   157,   223,   163,   224,   546,
     163,   173,   140,   141,   395,   408,   440,   174,   160,   163,
     443,   163,   650,   441,   163,   442,   165,   444,   221,   445,
     361,   164,   103,   161,   162,   396,   104,   362,   401,   363,
     163,   602,   163,   165,   163,   165,   489,   598,   403,   550,
     404,   165,    20,   405,   163,   164,   551,   164,   552,   164,
     165,   164,   165,   164,   407,   164,   179,   164,   165,   164,
     180,   164,   419,   164,   527,   164,   420,   164,   421,   164,
     165,   164,   163,   164,   422,   164,   579,   424,   164,   620,
     427,   164,   408,   580,   164,   581,   621,   164,   622,   683,
     164,   163,   221,   164,   408,   409,   164,   428,   491,   164,
     519,   636,   164,   520,   521,   164,   409,   410,   164,   491,
     492,   163,   543,   408,   409,   410,   410,   164,   429,   164,
     411,   679,   164,   501,   408,   409,   410,   491,   438,   569,
     419,   532,   520,   521,   450,   409,   410,   434,   164,   165,
     164,   633,   164,   163,   419,   419,   419,   419,   454,   457,
     467,   468,   164,   429,   419,   439,   432,   499,   526,   446,
     452,   553,  -290,  -291,   165,  -289,     3,     4,  -288,     5,
       6,   460,   163,   461,     9,   471,    59,   181,    11,   472,
     164,   490,    12,    13,   554,   496,   497,   498,   232,   509,
     510,   165,   511,   512,  -295,   513,  -294,   514,   567,   164,
     518,   475,   176,   531,   529,   203,   558,    20,   549,   563,
     556,    16,   564,   554,   565,   566,   585,   608,   609,   164,
     611,   616,   618,   619,   628,   629,   630,   658,   639,   165,
     657,   659,   113,   163,    27,    60,    29,    30,    31,   163,
      68,   120,   676,   431,   163,   528,   652,   390,   685,   501,
     686,   164,   423,   165,   587,   165,   687,   165,   688,   165,
     554,   165,   695,   165,   696,   165,   610,   165,   673,   165,
     570,   165,   503,   165,   697,   165,   462,   165,   515,   165,
     164,   165,   433,   165,   698,   615,   165,   656,   449,   165,
       0,     0,   165,     0,     0,   165,     0,     0,   165,     0,
     425,   165,   501,     0,   165,   567,     0,   165,     0,     0,
     165,     0,     0,   165,     0,     0,   165,     0,     0,     0,
       0,     0,     0,     0,     0,   165,     0,   165,     0,     0,
     165,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   164,     0,     0,   501,     0,   165,   164,   165,     0,
     165,     0,   164,     0,     0,     0,     0,     0,     0,     0,
     165,     0,   554,     0,     0,     0,     0,     0,     0,    61,
       0,     0,     0,    63,    69,    69,    78,    80,     0,     0,
       0,    85,     0,     0,     0,     0,    85,     0,   165,     0,
      98,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   187,     0,     3,     4,   165,     5,     6,
     188,     0,   189,     9,     0,    59,   190,    11,   167,     0,
       0,    12,    13,    69,     0,     0,     0,   165,     0,     0,
      69,     0,     0,     0,     0,    69,     0,   192,    69,     0,
      69,   192,     0,     0,     0,     0,     0,     0,   218,     0,
      16,     0,     0,     0,   479,     0,   480,   481,   482,   165,
     483,   484,   485,     0,     0,     0,     0,   218,   218,     0,
       0,     0,     0,    27,    60,    29,    30,    31,     0,   191,
       0,     0,     0,     0,     0,     0,   257,   218,   165,     0,
     281,   283,   285,   287,   289,   291,   293,   295,   297,   299,
     301,   303,   305,   307,   309,   311,   314,   317,   320,   323,
     326,   329,   332,   335,   338,   341,   344,     0,     0,     0,
       0,     0,   218,   351,     0,   353,   355,     0,     0,     0,
     358,     0,     0,     0,   192,   218,     0,   218,   372,   374,
       0,   376,     0,   378,     0,     0,    69,   192,   559,   165,
     192,     0,     0,     0,     0,   165,     0,     0,     0,   388,
     165,    69,   192,     0,   192,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   416,
       0,   590,   591,   592,   593,   594,     0,     0,   600,     0,
     603,     0,   604,   605,     0,   606,   607,     0,     0,     0,
     435,   187,     0,     3,     4,   612,     5,     6,   188,     0,
     189,     9,   121,    59,     0,    11,   201,     0,   171,    12,
      13,     0,     0,     0,   172,   125,   126,   127,   128,   129,
     130,   131,   132,   133,   134,   135,   136,   137,   138,   139,
     140,   141,     0,     0,   640,   641,     0,   642,    16,     0,
     643,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   654,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    27,    60,    29,    30,    31,     0,   191,     0,     0,
       0,     0,   664,   665,     0,   666,   667,     0,     0,     0,
       0,     0,     0,   668,     0,   669,     0,   670,     0,   671,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   455,     0,   459,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   691,     0,   692,     0,
     693,     0,   694,     0,     0,     0,     0,     0,     0,     0,
       0,   187,     0,     3,     4,   192,     5,     6,   188,     0,
     189,     9,     0,    59,   366,    11,   192,     0,     0,    12,
      13,     0,     0,     0,     0,   218,     0,     0,     0,     0,
       0,     0,     0,     0,    62,     0,     0,     0,    64,    70,
      70,    79,    81,   487,     0,     0,    87,   187,    16,     3,
       4,    87,     5,     6,   188,    99,   189,     9,   435,    59,
     382,    11,     0,     0,     0,    12,    13,     0,     0,     0,
       0,    27,    60,    29,    30,    31,     0,   191,     0,     0,
       0,     0,     0,   168,     0,     0,     0,   516,    70,     0,
       0,     0,     0,     0,    16,    70,     0,     0,     0,   218,
      70,     0,   193,    70,     0,    70,   193,     0,     0,     0,
       0,     0,     0,   220,     0,     0,    85,    27,    60,    29,
      30,    31,     0,   191,     0,     0,     0,     0,     0,     0,
       0,     0,   220,   220,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   577,     0,     0,     0,   583,     0,
       0,   258,   220,   588,     0,   282,   284,   286,   288,   290,
     292,   294,   296,   298,   300,   302,   304,   306,   308,   310,
     312,   315,   318,   321,   324,   327,   330,   333,   336,   339,
     342,   345,     0,     0,     0,     0,     0,   220,     0,     0,
     354,   356,     0,     0,     0,   359,     0,     0,     0,   193,
     220,     0,   220,     0,   375,     0,   377,     0,   379,     0,
       0,    70,   193,     0,     0,   193,     0,     0,     0,     0,
       0,     0,     0,     0,   389,     0,    70,   193,     0,   193,
       0,    -6,     1,     0,     0,     0,     0,     3,     4,     0,
       5,     6,     0,     0,   417,     9,     0,    10,     0,    11,
     121,     0,     0,    12,    13,     0,   171,     0,     0,     0,
       0,     0,   172,   125,     0,   436,   128,   129,   130,   131,
     132,   133,   134,   135,   136,   137,   138,   139,   140,   141,
      14,    15,    16,     0,     0,    17,     0,    -6,    -6,    -6,
      18,    19,    -6,    -6,    20,    -6,    21,    22,     0,    23,
      24,    25,    -6,    26,     0,    27,    28,    29,    30,    31,
       0,    32,    -5,     1,     0,     0,     2,     0,     3,     4,
       0,     5,     6,     7,     0,     8,     9,   121,    10,     0,
      11,   122,     0,   171,    12,    13,     0,     0,     0,   172,
     125,   126,   127,   128,   129,   130,   131,   132,   133,   134,
     135,   136,   137,   138,   139,   140,   141,     0,     0,     0,
       0,    14,    15,    16,     0,     0,    17,     0,     0,     0,
       0,    18,    19,     0,     0,    20,   456,    21,    22,     0,
      23,    24,    25,     0,    26,     0,    27,    28,    29,    30,
      31,     0,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    -4,     1,     0,     0,   114,     0,     3,     4,
     193,     5,     6,   115,     0,   116,     9,     0,    10,     0,
      11,   193,     0,     0,    12,    13,     0,     0,     0,     0,
     220,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   488,     0,
       0,    14,    15,    16,     0,     0,    17,     0,     0,     0,
       0,    18,    19,   436,     0,    20,     0,    21,    22,     0,
      23,    24,    25,     0,    26,     0,    27,    28,    29,    30,
      31,     0,    32,   349,     0,     0,     0,     0,     0,     0,
       0,     0,   517,     0,     0,     0,     0,     1,     0,     0,
      93,     0,     3,     4,   220,     5,     6,    94,     0,    95,
       9,     0,    10,     0,    11,     0,     0,     0,    12,    13,
      16,    87,     0,   261,   262,   263,   264,   265,   266,   267,
     268,   269,   270,   271,   272,   273,   274,   275,     0,   276,
     277,   278,     0,     0,   350,    14,    15,    16,     0,   578,
      17,     0,     0,   584,  -423,    18,    19,     0,   589,    20,
       0,    21,    22,     0,    23,    24,    25,  -423,    26,     0,
      27,    28,    29,    30,    31,     1,    32,     0,    93,     0,
       3,     4,     0,     5,     6,    94,     0,    95,     9,     0,
      10,     0,    11,     0,     0,     0,    12,    13,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   187,     0,
       3,     4,     0,     5,     6,   188,     0,   189,     9,     0,
      59,   383,    11,    14,    15,    16,    12,    13,    17,     0,
       0,     0,  -423,    18,    19,     0,     0,    20,     0,    21,
      22,     0,    23,    24,    25,     0,    26,     0,    27,    28,
      29,    30,    31,     1,    32,    16,     0,     0,     3,     4,
       0,     5,     6,     0,     0,     0,     9,     0,    10,     0,
      11,     0,     0,     0,    12,    13,     0,     0,    27,    60,
      29,    30,    31,     0,   191,     0,   187,     0,     3,     4,
       0,     5,     6,   188,     0,   189,     9,     0,    59,   469,
      11,    14,    15,    16,    12,    13,    17,     0,  -368,     0,
    -368,    18,    19,  -368,  -368,    20,     0,    21,    22,     0,
      23,    24,    25,     0,    26,     0,    27,    28,    29,    30,
      31,     1,    32,    16,     0,     0,     3,     4,     0,     5,
       6,     0,     0,     0,     9,     0,    10,     0,    11,     0,
       0,     0,    12,    13,     0,     0,    27,    60,    29,    30,
      31,     0,   191,     0,   187,     0,     3,     4,     0,     5,
       6,   386,     0,   189,     9,     0,    59,     0,    11,    14,
      15,    16,    12,    13,    17,     0,  -318,  -318,  -318,    18,
      19,     0,     0,    20,     0,    21,    22,     0,    23,    24,
      25,     0,    26,     0,    27,    28,    29,    30,    31,     1,
      32,    16,     0,     0,     3,     4,     0,     5,     6,     0,
       0,     0,     9,     0,    10,     0,    11,     0,     0,     0,
      12,    13,     0,     0,    27,    60,    29,    30,    31,     0,
     387,     0,    66,     0,     3,     4,     0,     5,     6,     0,
       0,     0,     9,     0,    59,    67,    11,    14,    15,    16,
      12,    13,    17,     0,     0,     0,  -422,    18,    19,     0,
       0,    20,     0,    21,    22,     0,    23,    24,    25,  -422,
      26,     0,    27,    28,    29,    30,    31,     1,    32,    16,
       0,     0,     3,     4,     0,     5,     6,     0,     0,     0,
       9,     0,    10,     0,    11,     0,     0,     0,    12,    13,
       0,     0,    27,    60,    29,    30,    31,     0,    68,     0,
       0,     0,     3,     4,     0,     5,     6,     0,     0,     0,
       9,     0,    59,   184,    11,    14,    15,    16,    12,    13,
      17,     0,     0,     0,  -126,    18,    19,     0,     0,    20,
    -126,    21,    22,     0,    23,    24,    25,     0,    26,     0,
      27,    28,    29,    30,    31,     1,    32,    16,     0,     0,
       3,     4,     0,     5,     6,     0,     0,     0,     9,     0,
      10,     0,    11,     0,     0,     0,    12,    13,     0,     0,
      27,    60,    29,    30,    31,     0,    68,     0,     0,     0,
       3,     4,     0,     5,     6,     0,     0,     0,     9,     0,
      59,   380,    11,    14,    15,    16,    12,    13,    17,     0,
       0,     0,  -397,    18,    19,     0,     0,    20,     0,    21,
      22,     0,    23,    24,    25,     0,    26,     0,    27,    28,
      29,    30,    31,     1,    32,    16,     0,     0,     3,     4,
       0,     5,     6,     0,     0,     0,     9,     0,    10,     0,
      11,     0,     0,     0,    12,    13,     0,     0,    27,    60,
      29,    30,    31,     0,    68,     0,     0,     0,     3,     4,
       0,     5,     6,   215,   216,     0,     9,   249,    10,     0,
      11,    14,    15,    16,    12,    13,    17,     0,     0,     0,
    -320,    18,    19,     0,     0,    20,     0,    21,    22,     0,
      23,    24,    25,     0,    26,     0,    27,    28,    29,    30,
      31,     1,    32,    16,     0,     0,     3,     4,     0,     5,
       6,     0,     0,     0,     9,     0,    10,     0,    11,   157,
       0,     0,    12,    13,     0,   173,    27,   217,    29,    30,
      31,   174,   160,   126,   127,   128,   129,   130,   131,   132,
     133,   134,   135,   136,   137,   138,   139,   161,   162,    14,
      15,    16,     0,     0,    17,     0,     0,     0,  -394,    18,
      19,     0,     0,    20,     0,    21,    22,     0,    23,    24,
      25,     0,    26,     0,    27,    28,    29,    30,    31,     1,
      32,     0,     0,     0,     3,     4,     0,     5,     6,     0,
       0,     0,     9,     0,    10,     0,    11,     0,     0,     0,
      12,    13,   187,     0,     3,     4,     0,     5,     6,   188,
       0,   189,     9,     0,    59,     0,    11,   393,     0,     0,
      12,    13,     0,     0,     0,     0,     0,    14,    15,    16,
       0,     0,    17,     0,     0,     0,     0,    18,    19,     0,
       0,    20,     0,    21,    22,     0,    23,    24,    25,    16,
      26,     0,    27,    28,    29,    30,    31,     0,    32,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    27,    60,    29,    30,    31,   187,   191,     3,
       4,     0,     5,     6,   188,     0,   189,     9,     0,    59,
       0,    11,   394,     0,     0,    12,    13,   187,     0,     3,
       4,     0,     5,     6,   188,     0,   189,     9,     0,    59,
       0,    11,   470,     0,     0,    12,    13,    74,     0,     3,
       4,     0,     5,     6,    16,     0,     0,     9,     0,    59,
       0,    11,    75,     0,     0,    12,    13,     0,     0,     0,
       0,     0,     0,     0,    16,     0,     0,    27,    60,    29,
      30,    31,     0,   191,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    16,     0,     0,    27,    60,    29,
      30,    31,     0,   191,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    27,    60,    29,
      30,    31,     0,    68,     3,     4,     0,     5,     6,     0,
       0,     0,     9,     0,    59,     0,    11,   196,     0,     0,
      12,    13,     3,     4,     0,     5,     6,     0,     0,     0,
       9,     0,    59,     0,    11,   199,     0,     0,    12,    13,
       3,     4,     0,     5,     6,     0,     0,     0,     9,    16,
      59,     0,    11,   391,     0,     0,    12,    13,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    16,     0,     0,
       0,     0,    27,    60,    29,    30,    31,     0,    68,     0,
       0,     0,     0,     0,     0,    16,     0,     0,     0,     0,
      27,    60,    29,    30,    31,     0,    68,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    27,    60,
      29,    30,    31,     0,    68,     3,     4,     0,     5,     6,
     215,   216,     0,     9,     0,    10,     0,    11,   251,     0,
       0,    12,    13,     3,     4,     0,     5,     6,   215,   216,
       0,     9,   259,    10,     0,    11,     0,     0,     0,    12,
      13,     3,     4,     0,     5,     6,   215,   216,     0,     9,
      16,    10,     0,    11,     0,     0,     0,    12,    13,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    16,     0,
       0,     0,     0,    27,   217,    29,    30,    31,     0,     0,
       0,     0,     0,     0,     0,     0,    16,     0,     0,     0,
       0,    27,   217,    29,    30,    31,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    27,
     217,    29,    30,    31,     3,     4,     0,     5,     6,     0,
     343,     0,     9,     0,    59,     0,    11,     0,     0,     0,
      12,    13,     3,     4,     0,     5,     6,     0,   357,     0,
       9,     0,    59,     0,    11,     0,     0,     0,    12,    13,
       3,     4,     0,     5,     6,     0,   313,     0,     9,    16,
      59,     0,    11,     0,     0,     0,    12,    13,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    16,     0,     0,
      26,     0,    27,    60,    29,    30,    31,     0,     0,     0,
       0,     0,     0,     0,     0,    16,     0,     0,    26,     0,
      27,    60,    29,    30,    31,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    27,    60,
      29,    30,    31,     3,     4,     0,     5,     6,     0,   316,
       0,     9,     0,    59,     0,    11,     0,     0,     0,    12,
      13,     3,     4,     0,     5,     6,     0,   319,     0,     9,
       0,    59,     0,    11,     0,     0,     0,    12,    13,     3,
       4,     0,     5,     6,     0,   322,     0,     9,    16,    59,
       0,    11,     0,     0,     0,    12,    13,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    16,     0,     0,     0,
       0,    27,    60,    29,    30,    31,     0,     0,     0,     0,
       0,     0,     0,     0,    16,     0,     0,     0,     0,    27,
      60,    29,    30,    31,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    27,    60,    29,
      30,    31,     3,     4,     0,     5,     6,     0,   325,     0,
       9,     0,    59,     0,    11,     0,     0,     0,    12,    13,
       3,     4,     0,     5,     6,     0,   328,     0,     9,     0,
      59,     0,    11,     0,     0,     0,    12,    13,     3,     4,
       0,     5,     6,     0,   331,     0,     9,    16,    59,     0,
      11,     0,     0,     0,    12,    13,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    16,     0,     0,     0,     0,
      27,    60,    29,    30,    31,     0,     0,     0,     0,     0,
       0,     0,     0,    16,     0,     0,     0,     0,    27,    60,
      29,    30,    31,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    27,    60,    29,    30,
      31,     3,     4,     0,     5,     6,     0,   334,     0,     9,
       0,    59,     0,    11,     0,     0,     0,    12,    13,     3,
       4,     0,     5,     6,     0,   337,     0,     9,     0,    59,
       0,    11,     0,     0,     0,    12,    13,     3,     4,     0,
       5,     6,     0,   340,     0,     9,    16,    59,     0,    11,
       0,     0,     0,    12,    13,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    16,     0,     0,     0,     0,    27,
      60,    29,    30,    31,     0,     0,     0,     0,     0,     0,
       0,     0,    16,     0,     0,     0,     0,    27,    60,    29,
      30,    31,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    27,    60,    29,    30,    31,
       3,     4,     0,     5,     6,     0,   415,     0,     9,     0,
      10,     0,    11,     0,     0,     0,    12,    13,     3,     4,
       0,     5,     6,     0,   486,     0,     9,     0,    10,     0,
      11,     0,     0,     0,    12,    13,     3,     4,     0,     5,
       6,     0,     0,     0,     9,    16,    59,     0,    11,     0,
       0,     0,    12,    13,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    16,     0,     0,     0,     0,    27,   217,
      29,    30,    31,   349,     0,     0,     0,     0,     0,     0,
       0,    16,     0,     0,     0,     0,    27,   217,    29,    30,
      31,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    27,    60,    29,    30,    31,     0,
      16,     0,     0,   261,   262,   263,   264,   265,   266,   267,
     268,   269,   270,   271,   272,   273,   274,   275,   571,   276,
     277,   278,   121,     0,   371,   572,   122,   573,   171,     0,
       0,     0,     0,     0,   172,   125,   126,   127,   128,   129,
     130,   131,   132,   133,   134,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
     150,   151,     0,   571,     0,     0,     0,   157,     0,   574,
     572,   122,   573,   173,     0,     0,     0,     0,     0,   174,
     160,   126,   127,   128,   129,   130,   131,   132,   133,   134,
     135,   136,   137,   138,   139,   161,   162,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   121,     0,     0,
       0,   122,     0,   123,   574,     0,     0,     0,     0,   124,
     125,   126,   127,   128,   129,   130,   131,   132,   133,   134,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   121,     0,
       0,   175,   122,     0,   171,   176,     0,     0,     0,     0,
     172,   125,   126,   127,   128,   129,   130,   131,   132,   133,
     134,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   157,     0,
       0,   177,   122,     0,   173,   178,     0,     0,     0,     0,
     174,   160,   126,   127,   128,   129,   130,   131,   132,   133,
     134,   135,   136,   137,   138,   139,   161,   162,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   157,     0,
       0,     0,   122,     0,   158,     0,     0,     0,     0,     0,
     159,   160,   126,   127,   128,   129,   130,   131,   132,   133,
     134,   135,   136,   137,   138,   139,   161,   162,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   121,     0,
       0,     0,   122,     0,   171,     0,     0,     0,     0,     0,
     172,   125,   126,   127,   128,   129,   130,   131,   132,   133,
     134,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   157,     0,
       0,     0,   122,     0,   173,     0,     0,     0,     0,     0,
     174,   160,   126,   127,   128,   129,   130,   131,   132,   133,
     134,   135,   136,   137,   138,   139,   161,   162,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   121,     0,
       0,     0,   122,     0,   171,     0,     0,     0,     0,     0,
     172,   125,   126,   127,   128,   129,   130,   131,   132,   133,
     134,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   157,     0,     0,     0,
     122,     0,   173,     0,     0,     0,     0,     0,   174,   160,
     126,   127,   128,   129,   130,   131,   132,   133,   134,   135,
     136,   137,   138,   139,   161,   162,   142,   143,   144,   145,
     146,   147,   148,   149,   121,     0,     0,     0,   122,     0,
     171,     0,     0,     0,     0,     0,   172,   125,   126,   127,
     128,   129,   130,   131,   132,   133,   134,   135,   136,   137,
     138,   139,   140,   141,   142,   143,   144,   145,   146,   147,
     157,     0,     0,     0,   122,     0,   173,     0,     0,     0,
       0,     0,   174,   160,   126,   127,   128,   129,   130,   131,
     132,   133,   134,   135,   136,   137,   138,   139,   161,   162,
     142,   143,   144,   145,   146,   147,   157,     0,     0,     0,
     122,     0,   173,     0,     0,     0,     0,     0,   174,   160,
     126,   127,   128,   129,   130,   131,   132,   133,   134,   135,
     136,   137,   138,   139,   161,   162,   157,     0,     0,     0,
       0,     0,   173,     0,     0,     0,     0,     0,   174,   160,
       0,     0,   128,   129,   130,   131,   132,   133,   134,   135,
     136,   137,   138,   139,   161,   162,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,     0,   276,   277,   278,     0,     0,   279,   261,   262,
     263,   264,   265,   266,   267,   268,   269,   270,   271,   272,
     273,   274,   275,     0,   276,   277,   278,     0,     0,   368
};

static const yytype_int16 yycheck[] =
{
       0,    22,   103,   104,   426,   205,    11,    37,   206,   479,
      45,    84,   479,   483,   484,   523,     4,   484,   432,   479,
     559,    71,   123,   483,    51,    25,    76,    62,    17,    64,
     103,   104,     4,     4,    18,    70,    36,   152,     4,    11,
      11,    13,    13,   480,    79,    11,    81,    13,    75,     4,
     123,   166,    87,     4,    59,    14,    11,   158,    13,    14,
      16,    66,   570,    18,    99,    14,    71,   614,    40,    74,
     171,    76,   173,   612,    53,    56,    57,    58,    44,    58,
       4,    15,   496,   113,    55,   158,    75,    11,   118,    13,
       4,    75,    80,    93,    94,    95,    67,    11,   171,    13,
     173,   538,    51,     4,     4,   481,   653,    11,    80,    80,
      11,    11,    13,    13,    80,   654,    75,    14,    45,    75,
     590,   591,   517,    14,   591,    80,    75,    75,   675,    20,
     590,    51,   182,   168,   604,    62,   606,    64,    58,     4,
     607,    75,   215,    70,   558,   605,    11,   197,    13,     6,
       7,    48,    79,    10,    81,    75,    80,    14,   193,   576,
      87,    18,    66,   539,   672,    61,    80,     6,     7,    14,
      74,    10,    99,    18,    14,     0,    58,   182,    61,    80,
      80,     4,   577,   578,    80,   220,    48,    58,   583,   584,
      13,    48,   197,    75,   664,    75,   666,    80,    80,     4,
     667,   399,    67,    48,    75,   665,    11,    14,    13,   626,
     627,    58,    14,    20,   631,   632,    18,    74,    75,    76,
      77,    78,    79,   258,   254,    58,    11,   227,    75,   159,
     652,    64,    58,    80,    19,    74,    75,    76,    77,    78,
      79,   168,   172,   243,   174,    71,    48,   282,   248,   284,
      55,   286,    11,   288,    20,   290,    52,   292,    52,   294,
      19,   296,    58,   298,    58,   300,   193,   302,    52,   304,
      52,   306,     4,   308,    58,   310,    58,   312,     4,    11,
     315,    13,   482,   318,     8,    11,   321,    13,    48,   324,
      14,    12,   327,   220,    48,   330,    20,    21,   333,     4,
     401,   336,    51,    52,   339,     8,    11,   342,    13,    58,
     345,    14,    36,    37,    20,    51,     4,    20,    21,   354,
       4,   356,    58,    11,   359,    13,    45,    11,   401,    13,
       4,   258,    14,    36,    37,     4,    18,    11,    14,    13,
     375,   541,   377,    62,   379,    64,   419,    58,     4,     4,
       4,    70,    63,    75,   389,   282,    11,   284,    13,   286,
      79,   288,    81,   290,     4,   292,    11,   294,    87,   296,
      15,   298,    11,   300,   475,   302,    15,   304,     4,   306,
      99,   308,   417,   310,     4,   312,     4,    55,   315,     4,
      48,   318,    51,    11,   321,    13,    11,   324,    13,    58,
     327,   436,   475,   330,    51,    52,   333,    17,    56,   336,
      58,    58,   339,    61,    62,   342,    52,    53,   345,    56,
      57,   456,    58,    51,    52,    53,    53,   354,    11,   356,
      58,    58,   359,   433,    51,    52,    53,    56,     4,    58,
      11,    58,    61,    62,    15,    52,    53,    48,   375,   168,
     377,    58,   379,   488,    11,    11,    11,    11,    15,    15,
      15,    15,   389,    11,    11,     4,    75,    15,    15,     4,
      75,   492,    48,    48,   193,    48,     6,     7,    48,     9,
      10,     4,   517,     4,    14,    75,    16,    17,    18,     4,
     417,     4,    22,    23,   494,    75,    48,    75,    14,     4,
       4,   220,     4,     4,    48,    58,    48,    58,   508,   436,
       4,    18,    15,    75,    48,    75,    75,    63,    58,    15,
      58,    51,     4,   523,     4,     4,     4,     4,     4,   456,
      58,    58,     4,     4,     4,     4,    58,     4,    58,   258,
      58,     4,    35,   578,    74,    75,    76,    77,    78,   584,
      80,    38,    58,   232,   589,   476,   610,   195,    58,   559,
      58,   488,   225,   282,   528,   284,    58,   286,    58,   288,
     570,   290,    58,   292,    58,   294,   553,   296,   652,   298,
     515,   300,   434,   302,    58,   304,   364,   306,   462,   308,
     517,   310,   234,   312,    58,   563,   315,   615,   248,   318,
      -1,    -1,   321,    -1,    -1,   324,    -1,    -1,   327,    -1,
     610,   330,   612,    -1,   333,   615,    -1,   336,    -1,    -1,
     339,    -1,    -1,   342,    -1,    -1,   345,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   354,    -1,   356,    -1,    -1,
     359,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   578,    -1,    -1,   654,    -1,   375,   584,   377,    -1,
     379,    -1,   589,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     389,    -1,   672,    -1,    -1,    -1,    -1,    -1,    -1,     5,
      -1,    -1,    -1,     9,    10,    11,    12,    13,    -1,    -1,
      -1,    17,    -1,    -1,    -1,    -1,    22,    -1,   417,    -1,
      26,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     4,    -1,     6,     7,   436,     9,    10,
      11,    -1,    13,    14,    -1,    16,    17,    18,    54,    -1,
      -1,    22,    23,    59,    -1,    -1,    -1,   456,    -1,    -1,
      66,    -1,    -1,    -1,    -1,    71,    -1,    73,    74,    -1,
      76,    77,    -1,    -1,    -1,    -1,    -1,    -1,    84,    -1,
      51,    -1,    -1,    -1,   406,    -1,   408,   409,   410,   488,
     412,   413,   414,    -1,    -1,    -1,    -1,   103,   104,    -1,
      -1,    -1,    -1,    74,    75,    76,    77,    78,    -1,    80,
      -1,    -1,    -1,    -1,    -1,    -1,   122,   123,   517,    -1,
     126,   127,   128,   129,   130,   131,   132,   133,   134,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,    -1,    -1,    -1,
      -1,    -1,   158,   159,    -1,   161,   162,    -1,    -1,    -1,
     166,    -1,    -1,    -1,   170,   171,    -1,   173,   174,   175,
      -1,   177,    -1,   179,    -1,    -1,   182,   183,   500,   578,
     186,    -1,    -1,    -1,    -1,   584,    -1,    -1,    -1,   195,
     589,   197,   198,    -1,   200,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   215,
      -1,   533,   534,   535,   536,   537,    -1,    -1,   540,    -1,
     542,    -1,   544,   545,    -1,   547,   548,    -1,    -1,    -1,
     236,     4,    -1,     6,     7,   557,     9,    10,    11,    -1,
      13,    14,     8,    16,    -1,    18,    19,    -1,    14,    22,
      23,    -1,    -1,    -1,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    -1,    -1,   596,   597,    -1,   599,    51,    -1,
     602,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   613,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    74,    75,    76,    77,    78,    -1,    80,    -1,    -1,
      -1,    -1,   634,   635,    -1,   637,   638,    -1,    -1,    -1,
      -1,    -1,    -1,   645,    -1,   647,    -1,   649,    -1,   651,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   347,    -1,   349,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   678,    -1,   680,    -1,
     682,    -1,   684,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     4,    -1,     6,     7,   381,     9,    10,    11,    -1,
      13,    14,    -1,    16,    17,    18,   392,    -1,    -1,    22,
      23,    -1,    -1,    -1,    -1,   401,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     5,    -1,    -1,    -1,     9,    10,
      11,    12,    13,   419,    -1,    -1,    17,     4,    51,     6,
       7,    22,     9,    10,    11,    26,    13,    14,   434,    16,
      17,    18,    -1,    -1,    -1,    22,    23,    -1,    -1,    -1,
      -1,    74,    75,    76,    77,    78,    -1,    80,    -1,    -1,
      -1,    -1,    -1,    54,    -1,    -1,    -1,   463,    59,    -1,
      -1,    -1,    -1,    -1,    51,    66,    -1,    -1,    -1,   475,
      71,    -1,    73,    74,    -1,    76,    77,    -1,    -1,    -1,
      -1,    -1,    -1,    84,    -1,    -1,   492,    74,    75,    76,
      77,    78,    -1,    80,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   103,   104,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   520,    -1,    -1,    -1,   524,    -1,
      -1,   122,   123,   529,    -1,   126,   127,   128,   129,   130,
     131,   132,   133,   134,   135,   136,   137,   138,   139,   140,
     141,   142,   143,   144,   145,   146,   147,   148,   149,   150,
     151,   152,    -1,    -1,    -1,    -1,    -1,   158,    -1,    -1,
     161,   162,    -1,    -1,    -1,   166,    -1,    -1,    -1,   170,
     171,    -1,   173,    -1,   175,    -1,   177,    -1,   179,    -1,
      -1,   182,   183,    -1,    -1,   186,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   195,    -1,   197,   198,    -1,   200,
      -1,     0,     1,    -1,    -1,    -1,    -1,     6,     7,    -1,
       9,    10,    -1,    -1,   215,    14,    -1,    16,    -1,    18,
       8,    -1,    -1,    22,    23,    -1,    14,    -1,    -1,    -1,
      -1,    -1,    20,    21,    -1,   236,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      49,    50,    51,    -1,    -1,    54,    -1,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    -1,    68,
      69,    70,    71,    72,    -1,    74,    75,    76,    77,    78,
      -1,    80,     0,     1,    -1,    -1,     4,    -1,     6,     7,
      -1,     9,    10,    11,    -1,    13,    14,     8,    16,    -1,
      18,    12,    -1,    14,    22,    23,    -1,    -1,    -1,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    -1,    -1,    -1,
      -1,    49,    50,    51,    -1,    -1,    54,    -1,    -1,    -1,
      -1,    59,    60,    -1,    -1,    63,   347,    65,    66,    -1,
      68,    69,    70,    -1,    72,    -1,    74,    75,    76,    77,
      78,    -1,    80,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,     0,     1,    -1,    -1,     4,    -1,     6,     7,
     381,     9,    10,    11,    -1,    13,    14,    -1,    16,    -1,
      18,   392,    -1,    -1,    22,    23,    -1,    -1,    -1,    -1,
     401,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   419,    -1,
      -1,    49,    50,    51,    -1,    -1,    54,    -1,    -1,    -1,
      -1,    59,    60,   434,    -1,    63,    -1,    65,    66,    -1,
      68,    69,    70,    -1,    72,    -1,    74,    75,    76,    77,
      78,    -1,    80,    14,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   463,    -1,    -1,    -1,    -1,     1,    -1,    -1,
       4,    -1,     6,     7,   475,     9,    10,    11,    -1,    13,
      14,    -1,    16,    -1,    18,    -1,    -1,    -1,    22,    23,
      51,   492,    -1,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    -1,    70,
      71,    72,    -1,    -1,    75,    49,    50,    51,    -1,   520,
      54,    -1,    -1,   524,    58,    59,    60,    -1,   529,    63,
      -1,    65,    66,    -1,    68,    69,    70,    71,    72,    -1,
      74,    75,    76,    77,    78,     1,    80,    -1,     4,    -1,
       6,     7,    -1,     9,    10,    11,    -1,    13,    14,    -1,
      16,    -1,    18,    -1,    -1,    -1,    22,    23,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     4,    -1,
       6,     7,    -1,     9,    10,    11,    -1,    13,    14,    -1,
      16,    17,    18,    49,    50,    51,    22,    23,    54,    -1,
      -1,    -1,    58,    59,    60,    -1,    -1,    63,    -1,    65,
      66,    -1,    68,    69,    70,    -1,    72,    -1,    74,    75,
      76,    77,    78,     1,    80,    51,    -1,    -1,     6,     7,
      -1,     9,    10,    -1,    -1,    -1,    14,    -1,    16,    -1,
      18,    -1,    -1,    -1,    22,    23,    -1,    -1,    74,    75,
      76,    77,    78,    -1,    80,    -1,     4,    -1,     6,     7,
      -1,     9,    10,    11,    -1,    13,    14,    -1,    16,    17,
      18,    49,    50,    51,    22,    23,    54,    -1,    56,    -1,
      58,    59,    60,    61,    62,    63,    -1,    65,    66,    -1,
      68,    69,    70,    -1,    72,    -1,    74,    75,    76,    77,
      78,     1,    80,    51,    -1,    -1,     6,     7,    -1,     9,
      10,    -1,    -1,    -1,    14,    -1,    16,    -1,    18,    -1,
      -1,    -1,    22,    23,    -1,    -1,    74,    75,    76,    77,
      78,    -1,    80,    -1,     4,    -1,     6,     7,    -1,     9,
      10,    11,    -1,    13,    14,    -1,    16,    -1,    18,    49,
      50,    51,    22,    23,    54,    -1,    56,    57,    58,    59,
      60,    -1,    -1,    63,    -1,    65,    66,    -1,    68,    69,
      70,    -1,    72,    -1,    74,    75,    76,    77,    78,     1,
      80,    51,    -1,    -1,     6,     7,    -1,     9,    10,    -1,
      -1,    -1,    14,    -1,    16,    -1,    18,    -1,    -1,    -1,
      22,    23,    -1,    -1,    74,    75,    76,    77,    78,    -1,
      80,    -1,     4,    -1,     6,     7,    -1,     9,    10,    -1,
      -1,    -1,    14,    -1,    16,    17,    18,    49,    50,    51,
      22,    23,    54,    -1,    -1,    -1,    58,    59,    60,    -1,
      -1,    63,    -1,    65,    66,    -1,    68,    69,    70,    71,
      72,    -1,    74,    75,    76,    77,    78,     1,    80,    51,
      -1,    -1,     6,     7,    -1,     9,    10,    -1,    -1,    -1,
      14,    -1,    16,    -1,    18,    -1,    -1,    -1,    22,    23,
      -1,    -1,    74,    75,    76,    77,    78,    -1,    80,    -1,
      -1,    -1,     6,     7,    -1,     9,    10,    -1,    -1,    -1,
      14,    -1,    16,    17,    18,    49,    50,    51,    22,    23,
      54,    -1,    -1,    -1,    58,    59,    60,    -1,    -1,    63,
      64,    65,    66,    -1,    68,    69,    70,    -1,    72,    -1,
      74,    75,    76,    77,    78,     1,    80,    51,    -1,    -1,
       6,     7,    -1,     9,    10,    -1,    -1,    -1,    14,    -1,
      16,    -1,    18,    -1,    -1,    -1,    22,    23,    -1,    -1,
      74,    75,    76,    77,    78,    -1,    80,    -1,    -1,    -1,
       6,     7,    -1,     9,    10,    -1,    -1,    -1,    14,    -1,
      16,    17,    18,    49,    50,    51,    22,    23,    54,    -1,
      -1,    -1,    58,    59,    60,    -1,    -1,    63,    -1,    65,
      66,    -1,    68,    69,    70,    -1,    72,    -1,    74,    75,
      76,    77,    78,     1,    80,    51,    -1,    -1,     6,     7,
      -1,     9,    10,    -1,    -1,    -1,    14,    -1,    16,    -1,
      18,    -1,    -1,    -1,    22,    23,    -1,    -1,    74,    75,
      76,    77,    78,    -1,    80,    -1,    -1,    -1,     6,     7,
      -1,     9,    10,    11,    12,    -1,    14,    15,    16,    -1,
      18,    49,    50,    51,    22,    23,    54,    -1,    -1,    -1,
      58,    59,    60,    -1,    -1,    63,    -1,    65,    66,    -1,
      68,    69,    70,    -1,    72,    -1,    74,    75,    76,    77,
      78,     1,    80,    51,    -1,    -1,     6,     7,    -1,     9,
      10,    -1,    -1,    -1,    14,    -1,    16,    -1,    18,     8,
      -1,    -1,    22,    23,    -1,    14,    74,    75,    76,    77,
      78,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    49,
      50,    51,    -1,    -1,    54,    -1,    -1,    -1,    58,    59,
      60,    -1,    -1,    63,    -1,    65,    66,    -1,    68,    69,
      70,    -1,    72,    -1,    74,    75,    76,    77,    78,     1,
      80,    -1,    -1,    -1,     6,     7,    -1,     9,    10,    -1,
      -1,    -1,    14,    -1,    16,    -1,    18,    -1,    -1,    -1,
      22,    23,     4,    -1,     6,     7,    -1,     9,    10,    11,
      -1,    13,    14,    -1,    16,    -1,    18,    19,    -1,    -1,
      22,    23,    -1,    -1,    -1,    -1,    -1,    49,    50,    51,
      -1,    -1,    54,    -1,    -1,    -1,    -1,    59,    60,    -1,
      -1,    63,    -1,    65,    66,    -1,    68,    69,    70,    51,
      72,    -1,    74,    75,    76,    77,    78,    -1,    80,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    74,    75,    76,    77,    78,     4,    80,     6,
       7,    -1,     9,    10,    11,    -1,    13,    14,    -1,    16,
      -1,    18,    19,    -1,    -1,    22,    23,     4,    -1,     6,
       7,    -1,     9,    10,    11,    -1,    13,    14,    -1,    16,
      -1,    18,    19,    -1,    -1,    22,    23,     4,    -1,     6,
       7,    -1,     9,    10,    51,    -1,    -1,    14,    -1,    16,
      -1,    18,    19,    -1,    -1,    22,    23,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    51,    -1,    -1,    74,    75,    76,
      77,    78,    -1,    80,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    51,    -1,    -1,    74,    75,    76,
      77,    78,    -1,    80,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    74,    75,    76,
      77,    78,    -1,    80,     6,     7,    -1,     9,    10,    -1,
      -1,    -1,    14,    -1,    16,    -1,    18,    19,    -1,    -1,
      22,    23,     6,     7,    -1,     9,    10,    -1,    -1,    -1,
      14,    -1,    16,    -1,    18,    19,    -1,    -1,    22,    23,
       6,     7,    -1,     9,    10,    -1,    -1,    -1,    14,    51,
      16,    -1,    18,    19,    -1,    -1,    22,    23,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    -1,    -1,
      -1,    -1,    74,    75,    76,    77,    78,    -1,    80,    -1,
      -1,    -1,    -1,    -1,    -1,    51,    -1,    -1,    -1,    -1,
      74,    75,    76,    77,    78,    -1,    80,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    74,    75,
      76,    77,    78,    -1,    80,     6,     7,    -1,     9,    10,
      11,    12,    -1,    14,    -1,    16,    -1,    18,    19,    -1,
      -1,    22,    23,     6,     7,    -1,     9,    10,    11,    12,
      -1,    14,    15,    16,    -1,    18,    -1,    -1,    -1,    22,
      23,     6,     7,    -1,     9,    10,    11,    12,    -1,    14,
      51,    16,    -1,    18,    -1,    -1,    -1,    22,    23,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    -1,
      -1,    -1,    -1,    74,    75,    76,    77,    78,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    51,    -1,    -1,    -1,
      -1,    74,    75,    76,    77,    78,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    74,
      75,    76,    77,    78,     6,     7,    -1,     9,    10,    -1,
      12,    -1,    14,    -1,    16,    -1,    18,    -1,    -1,    -1,
      22,    23,     6,     7,    -1,     9,    10,    -1,    12,    -1,
      14,    -1,    16,    -1,    18,    -1,    -1,    -1,    22,    23,
       6,     7,    -1,     9,    10,    -1,    12,    -1,    14,    51,
      16,    -1,    18,    -1,    -1,    -1,    22,    23,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    -1,    -1,
      72,    -1,    74,    75,    76,    77,    78,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    51,    -1,    -1,    72,    -1,
      74,    75,    76,    77,    78,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    74,    75,
      76,    77,    78,     6,     7,    -1,     9,    10,    -1,    12,
      -1,    14,    -1,    16,    -1,    18,    -1,    -1,    -1,    22,
      23,     6,     7,    -1,     9,    10,    -1,    12,    -1,    14,
      -1,    16,    -1,    18,    -1,    -1,    -1,    22,    23,     6,
       7,    -1,     9,    10,    -1,    12,    -1,    14,    51,    16,
      -1,    18,    -1,    -1,    -1,    22,    23,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    51,    -1,    -1,    -1,
      -1,    74,    75,    76,    77,    78,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    51,    -1,    -1,    -1,    -1,    74,
      75,    76,    77,    78,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    74,    75,    76,
      77,    78,     6,     7,    -1,     9,    10,    -1,    12,    -1,
      14,    -1,    16,    -1,    18,    -1,    -1,    -1,    22,    23,
       6,     7,    -1,     9,    10,    -1,    12,    -1,    14,    -1,
      16,    -1,    18,    -1,    -1,    -1,    22,    23,     6,     7,
      -1,     9,    10,    -1,    12,    -1,    14,    51,    16,    -1,
      18,    -1,    -1,    -1,    22,    23,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    51,    -1,    -1,    -1,    -1,
      74,    75,    76,    77,    78,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    51,    -1,    -1,    -1,    -1,    74,    75,
      76,    77,    78,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    74,    75,    76,    77,
      78,     6,     7,    -1,     9,    10,    -1,    12,    -1,    14,
      -1,    16,    -1,    18,    -1,    -1,    -1,    22,    23,     6,
       7,    -1,     9,    10,    -1,    12,    -1,    14,    -1,    16,
      -1,    18,    -1,    -1,    -1,    22,    23,     6,     7,    -1,
       9,    10,    -1,    12,    -1,    14,    51,    16,    -1,    18,
      -1,    -1,    -1,    22,    23,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    51,    -1,    -1,    -1,    -1,    74,
      75,    76,    77,    78,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    -1,    -1,    -1,    -1,    74,    75,    76,
      77,    78,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    74,    75,    76,    77,    78,
       6,     7,    -1,     9,    10,    -1,    12,    -1,    14,    -1,
      16,    -1,    18,    -1,    -1,    -1,    22,    23,     6,     7,
      -1,     9,    10,    -1,    12,    -1,    14,    -1,    16,    -1,
      18,    -1,    -1,    -1,    22,    23,     6,     7,    -1,     9,
      10,    -1,    -1,    -1,    14,    51,    16,    -1,    18,    -1,
      -1,    -1,    22,    23,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    51,    -1,    -1,    -1,    -1,    74,    75,
      76,    77,    78,    14,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    51,    -1,    -1,    -1,    -1,    74,    75,    76,    77,
      78,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    74,    75,    76,    77,    78,    -1,
      51,    -1,    -1,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,     4,    70,
      71,    72,     8,    -1,    75,    11,    12,    13,    14,    -1,
      -1,    -1,    -1,    -1,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    47,    -1,     4,    -1,    -1,    -1,     8,    -1,    55,
      11,    12,    13,    14,    -1,    -1,    -1,    -1,    -1,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    47,     8,    -1,    -1,
      -1,    12,    -1,    14,    55,    -1,    -1,    -1,    -1,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    47,    48,     8,    -1,
      -1,    11,    12,    -1,    14,    15,    -1,    -1,    -1,    -1,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    47,     8,    -1,
      -1,    11,    12,    -1,    14,    15,    -1,    -1,    -1,    -1,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    47,     8,    -1,
      -1,    -1,    12,    -1,    14,    -1,    -1,    -1,    -1,    -1,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    47,     8,    -1,
      -1,    -1,    12,    -1,    14,    -1,    -1,    -1,    -1,    -1,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    47,     8,    -1,
      -1,    -1,    12,    -1,    14,    -1,    -1,    -1,    -1,    -1,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    47,     8,    -1,
      -1,    -1,    12,    -1,    14,    -1,    -1,    -1,    -1,    -1,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,     8,    -1,    -1,    -1,
      12,    -1,    14,    -1,    -1,    -1,    -1,    -1,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,     8,    -1,    -1,    -1,    12,    -1,
      14,    -1,    -1,    -1,    -1,    -1,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
       8,    -1,    -1,    -1,    12,    -1,    14,    -1,    -1,    -1,
      -1,    -1,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,     8,    -1,    -1,    -1,
      12,    -1,    14,    -1,    -1,    -1,    -1,    -1,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,     8,    -1,    -1,    -1,
      -1,    -1,    14,    -1,    -1,    -1,    -1,    -1,    20,    21,
      -1,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    -1,    70,    71,    72,    -1,    -1,    75,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    -1,    70,    71,    72,    -1,    -1,    75
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     1,     4,     6,     7,     9,    10,    11,    13,    14,
      16,    18,    22,    23,    49,    50,    51,    54,    59,    60,
      63,    65,    66,    68,    69,    70,    72,    74,    75,    76,
      77,    78,    80,    91,    92,    93,    94,    95,    96,    98,
      99,   101,   109,   117,   119,   123,   125,   126,   132,   133,
     134,   135,   142,   149,   150,   157,   161,   164,   166,    16,
      75,    98,   123,    98,   123,   124,     4,    17,    80,    98,
     123,   127,   129,   130,     4,    19,   127,   130,    98,   123,
      98,   123,     4,    75,    14,    98,   116,   123,    16,    75,
      14,    75,   116,     4,    11,    13,    92,   165,    98,   123,
       6,     7,    10,    14,    18,    74,    75,    76,    77,    78,
      79,    97,     0,    95,     4,    11,    13,    92,    80,    94,
      97,     8,    12,    14,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    47,    48,   118,   120,   121,   122,     8,    14,    20,
      21,    36,    37,   118,   120,   122,    48,    98,   123,   152,
     130,    14,    20,    14,    20,    11,    15,    11,    15,    11,
      15,    17,   127,   130,    17,   129,   130,     4,    11,    13,
      17,    80,    98,   123,   128,   131,    19,   127,   130,    19,
     130,    19,    58,    75,    80,   136,   137,   138,     4,    11,
      13,    40,    80,   114,   168,    11,    12,    75,    98,   100,
     123,   132,     4,    11,    13,    55,   145,   146,    17,    75,
     111,   113,    14,    48,   112,    75,    48,     4,    11,    13,
      55,    67,    80,   163,    92,    92,    92,    58,    71,    15,
     100,    19,   100,    20,    80,    94,    94,    98,   123,    15,
     100,    54,    55,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    70,    71,    72,    75,
     169,    98,   123,    98,   123,    98,   123,    98,   123,    98,
     123,    98,   123,    98,   123,    98,   123,    98,   123,    98,
     123,    98,   123,    98,   123,    98,   123,    98,   123,    98,
     123,    98,   123,    12,    98,   123,    12,    98,   123,    12,
      98,   123,    12,    98,   123,    12,    98,   123,    12,    98,
     123,    12,    98,   123,    12,    98,   123,    12,    98,   123,
      12,    98,   123,    12,    98,   123,   166,    12,   100,    14,
      75,    98,   169,    98,   123,    98,   123,    12,    98,   123,
     166,     4,    11,    13,    80,   153,    17,   100,    75,   169,
     100,    75,    98,   169,    98,   123,    98,   123,    98,   123,
      17,   130,    17,    17,     4,    13,    11,    80,    98,   123,
     128,    19,   130,    19,    19,    20,     4,    58,    80,   137,
     168,    14,   139,     4,     4,    75,   102,     4,    51,    52,
      53,    58,   103,   105,   107,    12,    98,   123,   132,    11,
      15,     4,     4,   145,    55,    92,   143,    48,    17,    11,
      15,   113,    75,   114,    48,    98,   123,   158,     4,     4,
       4,    11,    13,     4,    11,    13,     4,    92,   162,   165,
      15,    19,    75,    94,    15,    98,   123,    15,    75,    98,
       4,     4,   153,    61,    80,   154,   167,    15,    15,    17,
      19,    75,     4,   168,   100,    18,    75,   140,    44,   114,
     114,   114,   114,   114,   114,   114,    12,    98,   123,   132,
       4,    56,    57,    58,   147,   148,    75,    48,    75,    15,
     112,    92,   115,   158,     4,    11,    13,    67,   159,     4,
       4,     4,     4,    58,    58,   154,    98,   123,     4,    58,
      61,    62,   147,   151,    61,    80,    15,   100,   140,    48,
     141,    75,    58,   103,   105,   107,    75,    99,   104,   108,
     109,   106,   137,    58,   105,   107,    58,   103,   107,    58,
       4,    11,    13,   116,    92,   144,    58,   112,    75,   114,
      58,    64,   110,    15,     4,     4,     4,    92,   160,    58,
     151,     4,    11,    13,    55,   156,   156,    98,   123,     4,
      11,    13,   144,    98,   123,     4,    19,   141,    98,   123,
     114,   114,   114,   114,   114,    58,    75,    99,    58,   109,
     114,    58,   137,   114,   114,   114,   114,   114,     4,     4,
     146,    58,   114,   112,   115,   159,    58,   144,     4,     4,
       4,    11,    13,    92,   155,   155,   156,   156,     4,     4,
      58,   156,   156,    58,   105,   107,    58,   103,   107,    58,
     114,   114,   114,   114,    58,   107,    58,   105,    58,   107,
      58,   103,   143,   115,   114,   110,   160,    58,     4,     4,
     155,   155,   155,   155,   114,   114,   114,   114,   114,   114,
     114,   114,   147,   148,   110,   115,    58,    58,   107,    58,
     105,    58,   107,    58,   103,    58,    58,    58,    58,   144,
     110,   114,   114,   114,   114,    58,    58,    58,    58
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_uint8 yyr1[] =
{
       0,    90,    91,    91,    91,    91,    92,    92,    92,    92,
      92,    93,    93,    93,    93,    94,    94,    94,    94,    94,
      94,    95,    95,    95,    95,    95,    95,    95,    95,    95,
      95,    95,    95,    95,    95,    95,    95,    95,    96,    96,
      97,    97,    97,    97,    97,    97,    97,    97,    97,    97,
      98,    98,    99,    99,    99,    99,    99,   100,   100,   100,
     100,   100,   100,   100,   100,   100,   100,   100,   100,   100,
     100,   101,   101,   101,   101,   101,   101,   101,   101,   101,
     101,   101,   101,   101,   101,   101,   101,   101,   101,   101,
     101,   101,   101,   101,   101,   102,   102,   103,   104,   104,
     104,   104,   105,   106,   106,   107,   108,   108,   109,   109,
     109,   109,   110,   110,   111,   112,   112,   112,   113,   113,
     114,   114,   114,   114,   114,   115,   115,   116,   116,   117,
     117,   118,   118,   118,   118,   118,   118,   118,   118,   118,
     118,   118,   118,   118,   118,   118,   118,   118,   118,   118,
     118,   118,   118,   118,   118,   118,   118,   118,   118,   118,
     118,   119,   119,   119,   119,   119,   119,   119,   119,   119,
     119,   119,   119,   119,   119,   119,   119,   119,   119,   120,
     120,   120,   120,   120,   120,   120,   120,   120,   120,   120,
     120,   120,   120,   120,   120,   120,   120,   120,   120,   120,
     120,   120,   120,   120,   120,   120,   120,   121,   121,   122,
     122,   122,   123,   123,   123,   123,   123,   123,   123,   123,
     123,   123,   123,   123,   123,   123,   123,   123,   123,   123,
     123,   123,   123,   123,   123,   123,   123,   123,   124,   124,
     124,   124,   124,   124,   125,   125,   125,   125,   125,   125,
     125,   125,   126,   126,   126,   126,   126,   126,   126,   126,
     127,   127,   128,   128,   128,   128,   129,   129,   130,   130,
     130,   130,   130,   130,   130,   130,   130,   131,   131,   132,
     132,   132,   132,   132,   132,   132,   132,   133,   133,   133,
     133,   133,   133,   133,   133,   133,   134,   135,   135,   136,
     136,   136,   136,   137,   137,   138,   138,   139,   139,   140,
     140,   141,   141,   141,   142,   142,   142,   143,   143,   144,
     144,   145,   145,   145,   145,   145,   146,   146,   146,   146,
     146,   146,   147,   147,   147,   147,   147,   147,   148,   148,
     148,   149,   149,   149,   149,   150,   150,   151,   151,   151,
     151,   151,   151,   151,   152,   152,   153,   153,   153,   153,
     153,   154,   154,   154,   154,   154,   154,   155,   155,   156,
     156,   156,   156,   156,   156,   156,   156,   156,   156,   156,
     156,   157,   157,   158,   158,   159,   159,   159,   159,   159,
     159,   159,   159,   160,   160,   161,   162,   162,   163,   163,
     163,   163,   163,   163,   163,   163,   163,   163,   163,   163,
     163,   163,   163,   163,   163,   163,   164,   164,   165,   165,
     165,   165,   165,   165,   166,   166,   166,   167,   167,   168,
     168,   169,   169,   169,   169,   169,   169,   169,   169,   169,
     169,   169,   169,   169,   169,   169,   169,   169,   169
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     1,     0,     1,     2,     3,     1,
       2,     3,     4,     3,     2,     1,     1,     1,     2,     2,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     2,
       1,     1,     1,     1,     1,     1,     1,     1,     3,     1,
       1,     3,     4,     4,     3,     3,     4,     1,     1,     1,
       1,     1,     2,     2,     2,     2,     2,     3,     3,     3,
       3,     6,     8,     8,    10,     8,    10,    10,    12,    10,
      12,     6,     8,     8,    10,     8,    10,    10,    12,    10,
      12,     6,     8,     4,     6,     1,     3,     4,     3,     3,
       2,     2,     4,     3,     2,     4,     3,     2,     8,    10,
       9,     6,     1,     1,     1,     3,     2,     0,     3,     1,
       1,     1,     2,     1,     2,     1,     0,     1,     1,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     3,     3,     3,
       3,     3,     3,     3,     3,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     3,
       3,     1,     2,     2,     3,     3,     3,     3,     3,     2,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     3,     3,     1,     4,     4,     3,     3,     3,
       3,     3,     3,     3,     3,     4,     4,     5,     3,     4,
       3,     2,     3,     4,     4,     5,     3,     4,     3,     2,
       2,     1,     1,     1,     2,     2,     2,     3,     3,     3,
       2,     2,     2,     3,     1,     1,     1,     2,     1,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     1,     1,     4,     4,     3,     4,     3,     3,
       3,     2,     2,     4,     5,     1,     3,     3,     0,     3,
       0,     2,     2,     0,     5,     7,     6,     1,     0,     1,
       0,     1,     2,     1,     2,     1,     1,     2,     3,     2,
       1,     0,     1,     2,     2,     2,     3,     3,     4,     6,
       5,     5,     7,     6,     8,     1,     1,     1,     1,     2,
       2,     2,     3,     3,     1,     1,     1,     2,     2,     1,
       1,     4,     4,     5,     5,     5,     5,     1,     0,     1,
       1,     1,     1,     2,     2,     2,     2,     3,     2,     3,
       0,     7,     9,     1,     1,     1,     1,     2,     1,     2,
       1,     2,     0,     1,     0,     5,     1,     0,     1,     1,
       1,     2,     2,     1,     2,     2,     2,     1,     2,     2,
       2,     3,     3,     2,     3,     3,     5,     3,     1,     2,
       2,     2,     1,     0,     1,     2,     2,     2,     3,     1,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
  YYLTYPE *yylloc;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif



static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yystrlen (yysymbol_name (yyarg[yyi]));
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp = yystpcpy (yyp, yysymbol_name (yyarg[yyi++]));
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  switch (yykind)
    {
    case YYSYMBOL_STR: /* "string"  */
            { delete ((*yyvaluep).str); }
        break;

    case YYSYMBOL_ID: /* "identifier"  */
            { delete ((*yyvaluep).str); }
        break;

    case YYSYMBOL_VARINT: /* "integer"  */
            { }
        break;

    case YYSYMBOL_VARFLOAT: /* "float"  */
            { }
        break;

    case YYSYMBOL_NUM: /* "number"  */
            { }
        break;

    case YYSYMBOL_PATH: /* "path"  */
            { delete ((*yyvaluep).path); }
        break;

    case YYSYMBOL_COMMENT: /* "line comment"  */
            { delete ((*yyvaluep).comment); }
        break;

    case YYSYMBOL_BLOCKCOMMENT: /* "block comment"  */
            { delete ((*yyvaluep).comment); }
        break;

    case YYSYMBOL_expressions: /* expressions  */
            { delete ((*yyvaluep).t_seq_exp); }
        break;

    case YYSYMBOL_recursiveExpression: /* recursiveExpression  */
            { for (auto e : *((*yyvaluep).t_list_exp)) delete e; delete ((*yyvaluep).t_list_exp); }
        break;

    case YYSYMBOL_expressionLineBreak: /* expressionLineBreak  */
            { delete ((*yyvaluep).mute); }
        break;

    case YYSYMBOL_expression: /* expression  */
            { delete ((*yyvaluep).t_exp); }
        break;

    case YYSYMBOL_implicitFunctionCall: /* implicitFunctionCall  */
            { delete ((*yyvaluep).t_call_exp); }
        break;

    case YYSYMBOL_implicitCallable: /* implicitCallable  */
            { delete ((*yyvaluep).t_string_exp); }
        break;

    case YYSYMBOL_functionCall: /* functionCall  */
            { delete ((*yyvaluep).t_call_exp); }
        break;

    case YYSYMBOL_simpleFunctionCall: /* simpleFunctionCall  */
            { delete ((*yyvaluep).t_call_exp); }
        break;

    case YYSYMBOL_functionArgs: /* functionArgs  */
            { for (auto e : *((*yyvaluep).t_list_exp)) delete e; delete ((*yyvaluep).t_list_exp); }
        break;

    case YYSYMBOL_classDeclaration: /* classDeclaration  */
            { delete ((*yyvaluep).t_exp); }
        break;

    case YYSYMBOL_superClassList: /* superClassList  */
            { for (auto e : *((*yyvaluep).t_list_exp)) delete e; delete ((*yyvaluep).t_list_exp); }
        break;

    case YYSYMBOL_enumerationDeclaration: /* enumerationDeclaration  */
            { for (auto e : *((*yyvaluep).t_list_exp)) delete e; delete ((*yyvaluep).t_list_exp); }
        break;

    case YYSYMBOL_enumerationBody: /* enumerationBody  */
            { for (auto e : *((*yyvaluep).t_list_exp)) delete e; delete ((*yyvaluep).t_list_exp); }
        break;

    case YYSYMBOL_propertiesDeclaration: /* propertiesDeclaration  */
            { for (auto e : *((*yyvaluep).t_list_exp)) delete e; delete ((*yyvaluep).t_list_exp); }
        break;

    case YYSYMBOL_propertiesBody: /* propertiesBody  */
            { for (auto e : *((*yyvaluep).t_list_exp)) delete e; delete ((*yyvaluep).t_list_exp); }
        break;

    case YYSYMBOL_methodsDeclaration: /* methodsDeclaration  */
            { for (auto e : *((*yyvaluep).t_list_exp)) delete e; delete ((*yyvaluep).t_list_exp); }
        break;

    case YYSYMBOL_methodsBody: /* methodsBody  */
            { for (auto e : *((*yyvaluep).t_list_exp)) delete e; delete ((*yyvaluep).t_list_exp); }
        break;

    case YYSYMBOL_functionDeclaration: /* functionDeclaration  */
            { delete ((*yyvaluep).t_function_dec); }
        break;

    case YYSYMBOL_functionDeclarationReturns: /* functionDeclarationReturns  */
            { for (auto e : *((*yyvaluep).t_list_var)) delete e; delete ((*yyvaluep).t_list_var); }
        break;

    case YYSYMBOL_functionDeclarationArguments: /* functionDeclarationArguments  */
            { for (auto e : *((*yyvaluep).t_list_var)) delete e; delete ((*yyvaluep).t_list_var); }
        break;

    case YYSYMBOL_idList: /* idList  */
            { for (auto e : *((*yyvaluep).t_list_var)) delete e; delete ((*yyvaluep).t_list_var); }
        break;

    case YYSYMBOL_functionBody: /* functionBody  */
            { delete ((*yyvaluep).t_seq_exp); }
        break;

    case YYSYMBOL_condition: /* condition  */
            { delete ((*yyvaluep).t_exp); }
        break;

    case YYSYMBOL_comparison: /* comparison  */
            { delete ((*yyvaluep).t_op_exp); }
        break;

    case YYSYMBOL_rightComparable: /* rightComparable  */
            { delete ((*yyvaluep).t_op_exp); }
        break;

    case YYSYMBOL_operation: /* operation  */
            { delete ((*yyvaluep).t_exp); }
        break;

    case YYSYMBOL_rightOperand: /* rightOperand  */
            { delete ((*yyvaluep).t_op_exp); }
        break;

    case YYSYMBOL_listableBegin: /* listableBegin  */
            { delete ((*yyvaluep).t_exp); }
        break;

    case YYSYMBOL_listableEnd: /* listableEnd  */
            { delete ((*yyvaluep).t_implicit_list); }
        break;

    case YYSYMBOL_variable: /* variable  */
            { delete ((*yyvaluep).t_exp); }
        break;

    case YYSYMBOL_variableFields: /* variableFields  */
            { for (auto e : *((*yyvaluep).t_list_exp)) delete e; delete ((*yyvaluep).t_list_exp); }
        break;

    case YYSYMBOL_cell: /* cell  */
            { delete ((*yyvaluep).t_cell_exp); }
        break;

    case YYSYMBOL_matrix: /* matrix  */
            { delete ((*yyvaluep).t_matrix_exp); }
        break;

    case YYSYMBOL_matrixOrCellLines: /* matrixOrCellLines  */
            { for (auto e : *((*yyvaluep).t_list_mline)) delete e; delete ((*yyvaluep).t_list_mline); }
        break;

    case YYSYMBOL_matrixOrCellLine: /* matrixOrCellLine  */
            { delete ((*yyvaluep).t_matrixline_exp); }
        break;

    case YYSYMBOL_matrixOrCellColumns: /* matrixOrCellColumns  */
            { for (auto e : *((*yyvaluep).t_list_exp)) delete e; delete ((*yyvaluep).t_list_exp); }
        break;

    case YYSYMBOL_variableDeclaration: /* variableDeclaration  */
            { delete ((*yyvaluep).t_assign_exp); }
        break;

    case YYSYMBOL_assignable: /* assignable  */
            { delete ((*yyvaluep).t_exp); }
        break;

    case YYSYMBOL_multipleResults: /* multipleResults  */
            { delete ((*yyvaluep).t_assignlist_exp); }
        break;

    case YYSYMBOL_argumentsControl: /* argumentsControl  */
            { delete ((*yyvaluep).t_arguments_exp); }
        break;

    case YYSYMBOL_argumentsDeclarations: /* argumentsDeclarations  */
            { delete ((*yyvaluep).t_arguments_exp); }
        break;

    case YYSYMBOL_argumentDeclaration: /* argumentDeclaration  */
            { delete ((*yyvaluep).t_argument_dec); }
        break;

    case YYSYMBOL_argumentName: /* argumentName  */
            { delete ((*yyvaluep).t_exp); }
        break;

    case YYSYMBOL_argumentDimension: /* argumentDimension  */
            { delete ((*yyvaluep).t_exp); }
        break;

    case YYSYMBOL_argumentValidators: /* argumentValidators  */
            { delete ((*yyvaluep).t_exp); }
        break;

    case YYSYMBOL_argumentDefaultValue: /* argumentDefaultValue  */
            { delete ((*yyvaluep).t_exp); }
        break;

    case YYSYMBOL_ifControl: /* ifControl  */
            { delete ((*yyvaluep).t_if_exp); }
        break;

    case YYSYMBOL_thenBody: /* thenBody  */
            { delete ((*yyvaluep).t_seq_exp); }
        break;

    case YYSYMBOL_elseBody: /* elseBody  */
            { delete ((*yyvaluep).t_seq_exp); }
        break;

    case YYSYMBOL_elseIfControl: /* elseIfControl  */
            { delete ((*yyvaluep).t_seq_exp); }
        break;

    case YYSYMBOL_selectControl: /* selectControl  */
            { delete ((*yyvaluep).t_select_exp); }
        break;

    case YYSYMBOL_selectable: /* selectable  */
            { delete ((*yyvaluep).t_exp); }
        break;

    case YYSYMBOL_casesControl: /* casesControl  */
            { for (auto e : *((*yyvaluep).t_list_case)) delete e; delete ((*yyvaluep).t_list_case); }
        break;

    case YYSYMBOL_caseBody: /* caseBody  */
            { delete ((*yyvaluep).t_seq_exp); }
        break;

    case YYSYMBOL_forControl: /* forControl  */
            { delete ((*yyvaluep).t_for_exp); }
        break;

    case YYSYMBOL_forIterator: /* forIterator  */
            { delete ((*yyvaluep).t_exp); }
        break;

    case YYSYMBOL_forBody: /* forBody  */
            { delete ((*yyvaluep).t_seq_exp); }
        break;

    case YYSYMBOL_whileControl: /* whileControl  */
            { delete ((*yyvaluep).t_while_exp); }
        break;

    case YYSYMBOL_whileBody: /* whileBody  */
            { delete ((*yyvaluep).t_seq_exp); }
        break;

    case YYSYMBOL_tryControl: /* tryControl  */
            { delete ((*yyvaluep).t_try_exp); }
        break;

    case YYSYMBOL_catchBody: /* catchBody  */
            { delete ((*yyvaluep).t_seq_exp); }
        break;

    case YYSYMBOL_returnControl: /* returnControl  */
            { delete ((*yyvaluep).t_return_exp); }
        break;

    case YYSYMBOL_keywords: /* keywords  */
            { delete ((*yyvaluep).t_simple_var); }
        break;

      default:
        break;
    }
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      yyerror_range[1] = yylloc;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: expressions  */
                                { SetTree((yyvsp[0].t_seq_exp)); print_rules("program", "expressions");}
    break;

  case 3: /* program: expressionLineBreak expressions  */
                                  { SetTree((yyvsp[0].t_seq_exp)); delete (yyvsp[-1].mute); print_rules("program", "expressionLineBreak expressions");}
    break;

  case 4: /* program: expressionLineBreak  */
                                {
                                    print_rules("program", "expressionLineBreak");
                                    ast::exps_t* tmp = new ast::exps_t;
                                    #ifdef BUILD_DEBUG_AST
                                        tmp->push_back(new ast::CommentExp((yyloc), new std::wstring(L"Empty body")));
                                    #endif
                                    SetTree(new ast::SeqExp((yyloc), *tmp));
                                    delete (yyvsp[0].mute);
                                }
    break;

  case 5: /* program: %empty  */
                                {
                                    print_rules("program", "Epsilon");
                                    ast::exps_t* tmp = new ast::exps_t;
                                    #ifdef BUILD_DEBUG_AST
                                        tmp->push_back(new ast::CommentExp((yyloc), new std::wstring(L"Empty body")));
                                    #endif
                                    SetTree(new ast::SeqExp((yyloc), *tmp));
                                }
    break;

  case 6: /* expressions: recursiveExpression  */
                                                {
                                                  print_rules("expressions", "recursiveExpression");
                                                  (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *(yyvsp[0].t_list_exp));
                                                }
    break;

  case 7: /* expressions: recursiveExpression expression  */
                                                {
                                                  print_rules("expressions", "recursiveExpression expression");
                                                  (yyvsp[0].t_exp)->setVerbose(true);
                                                  (yyvsp[-1].t_list_exp)->push_back((yyvsp[0].t_exp));
                                                  (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *(yyvsp[-1].t_list_exp));
                                                }
    break;

  case 8: /* expressions: recursiveExpression expression "line comment"  */
                                                {
                                                  print_rules("expressions", "recursiveExpression expression COMMENT");
                                                  (yyvsp[-1].t_exp)->setVerbose(true);
                                                  (yyvsp[-2].t_list_exp)->push_back((yyvsp[-1].t_exp));
                                                  (yyvsp[-2].t_list_exp)->push_back(new ast::CommentExp((yylsp[0]), (yyvsp[0].comment)));
                                                  (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *(yyvsp[-2].t_list_exp));
                                                }
    break;

  case 9: /* expressions: expression  */
                                                {
                                                  print_rules("expressions", "expression");
                                                  ast::exps_t* tmp = new ast::exps_t;
                                                  (yyvsp[0].t_exp)->setVerbose(true);
                                                  tmp->push_back((yyvsp[0].t_exp));
                                                  (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *tmp);
                                                }
    break;

  case 10: /* expressions: expression "line comment"  */
                                                {
                                                  print_rules("expressions", "expression COMMENT");
                                                  ast::exps_t* tmp = new ast::exps_t;
                                                  (yyvsp[-1].t_exp)->setVerbose(true);
                                                  tmp->push_back((yyvsp[-1].t_exp));
                                                  tmp->push_back(new ast::CommentExp((yylsp[0]), (yyvsp[0].comment)));
                                                  (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *tmp);
                                                }
    break;

  case 11: /* recursiveExpression: recursiveExpression expression expressionLineBreak  */
                                                      {
                              print_rules("recursiveExpression", "recursiveExpression expression expressionLineBreak");
                              (yyvsp[-1].t_exp)->setVerbose((yyvsp[0].mute)->bVerbose);
                              // set the expressionLineBreak last position to the expression
                              if((yyvsp[0].mute)->iNbBreaker)
                              {
                                (yyvsp[-1].t_exp)->getLocation().last_column = (yyvsp[0].mute)->iNbBreaker;
                              }
                              (yyvsp[-2].t_list_exp)->push_back((yyvsp[-1].t_exp));
                              (yyval.t_list_exp) = (yyvsp[-2].t_list_exp);
                              delete (yyvsp[0].mute);
                            }
    break;

  case 12: /* recursiveExpression: recursiveExpression expression "line comment" expressionLineBreak  */
                                                             {
                              print_rules("recursiveExpression", "recursiveExpression expression COMMENT expressionLineBreak");
                              (yyvsp[-2].t_exp)->setVerbose((yyvsp[0].mute)->bVerbose);
                              (yyvsp[-3].t_list_exp)->push_back((yyvsp[-2].t_exp));
                              (yyvsp[-3].t_list_exp)->push_back(new ast::CommentExp((yylsp[-1]), (yyvsp[-1].comment)));
                              (yyval.t_list_exp) = (yyvsp[-3].t_list_exp);
                              delete (yyvsp[0].mute);
                            }
    break;

  case 13: /* recursiveExpression: expression "line comment" expressionLineBreak  */
                                                {
                              print_rules("recursiveExpression", "expression COMMENT expressionLineBreak");
                              ast::exps_t* tmp = new ast::exps_t;
                              (yyvsp[-2].t_exp)->setVerbose((yyvsp[0].mute)->bVerbose);
                              tmp->push_back((yyvsp[-2].t_exp));
                              tmp->push_back(new ast::CommentExp((yylsp[-1]), (yyvsp[-1].comment)));
                              (yyval.t_list_exp) = tmp;
                              delete (yyvsp[0].mute);
                            }
    break;

  case 14: /* recursiveExpression: expression expressionLineBreak  */
                                            {
                              print_rules("recursiveExpression", "expression expressionLineBreak");
                              ast::exps_t* tmp = new ast::exps_t;
                              // set the expressionLineBreak last position to the expression
                              if((yyvsp[0].mute)->iNbBreaker)
                              {
                                (yyvsp[-1].t_exp)->getLocation().last_column = (yyvsp[0].mute)->iNbBreaker;
                              }
                              (yyvsp[-1].t_exp)->setVerbose((yyvsp[0].mute)->bVerbose);
                              tmp->push_back((yyvsp[-1].t_exp));
                              (yyval.t_list_exp) = tmp;
                              delete (yyvsp[0].mute);
                            }
    break;

  case 15: /* expressionLineBreak: ";"  */
                                { (yyval.mute) = new LineBreakStr(); (yyval.mute)->bVerbose = false; (yyval.mute)->iNbBreaker = (yylsp[0]).last_column; print_rules("expressionLineBreak", "SEMI"); }
    break;

  case 16: /* expressionLineBreak: ","  */
                                { (yyval.mute) = new LineBreakStr(); (yyval.mute)->bVerbose = true;  (yyval.mute)->iNbBreaker = (yylsp[0]).last_column; print_rules("expressionLineBreak", "COMMA"); }
    break;

  case 17: /* expressionLineBreak: "end of line"  */
                                { (yyval.mute) = new LineBreakStr(); (yyval.mute)->bVerbose = true;  (yyval.mute)->iNbBreaker = 0; print_rules("expressionLineBreak", "EOL");}
    break;

  case 18: /* expressionLineBreak: expressionLineBreak ";"  */
                                { (yyval.mute) = (yyvsp[-1].mute); print_rules("expressionLineBreak", "expressionLineBreak SEMI"); }
    break;

  case 19: /* expressionLineBreak: expressionLineBreak ","  */
                                { (yyval.mute) = (yyvsp[-1].mute); print_rules("expressionLineBreak", "expressionLineBreak COMMA"); }
    break;

  case 20: /* expressionLineBreak: expressionLineBreak "end of line"  */
                                { (yyval.mute) = (yyvsp[-1].mute); print_rules("expressionLineBreak", "expressionLineBreak EOL"); }
    break;

  case 21: /* expression: functionDeclaration  */
                                            { (yyval.t_exp) = (yyvsp[0].t_function_dec); print_rules("expression", "functionDeclaration");}
    break;

  case 22: /* expression: classDeclaration  */
                                            { (yyval.t_exp) = (yyvsp[0].t_exp); print_rules("expression", "classDeclaration");}
    break;

  case 23: /* expression: functionCall  */
                                            { (yyval.t_exp) = (yyvsp[0].t_call_exp); print_rules("expression", "functionCall");}
    break;

  case 24: /* expression: variableDeclaration  */
                                            { (yyval.t_exp) = (yyvsp[0].t_assign_exp); print_rules("expression", "variableDeclaration");}
    break;

  case 25: /* expression: argumentsControl  */
                                            { (yyval.t_exp) = (yyvsp[0].t_arguments_exp); print_rules("expression", "argumentsControl");}
    break;

  case 26: /* expression: ifControl  */
                                            { (yyval.t_exp) = (yyvsp[0].t_if_exp); print_rules("expression", "ifControl");}
    break;

  case 27: /* expression: selectControl  */
                                            { (yyval.t_exp) = (yyvsp[0].t_select_exp); print_rules("expression", "selectControl");}
    break;

  case 28: /* expression: forControl  */
                                            { (yyval.t_exp) = (yyvsp[0].t_for_exp); print_rules("expression", "forControl");}
    break;

  case 29: /* expression: whileControl  */
                                            { (yyval.t_exp) = (yyvsp[0].t_while_exp); print_rules("expression", "whileControl");}
    break;

  case 30: /* expression: tryControl  */
                                            { (yyval.t_exp) = (yyvsp[0].t_try_exp); print_rules("expression", "tryControl");}
    break;

  case 31: /* expression: variable  */
                                            { (yyval.t_exp) = (yyvsp[0].t_exp); print_rules("expression", "variable");}
    break;

  case 32: /* expression: implicitFunctionCall  */
                                            { (yyval.t_exp) = (yyvsp[0].t_call_exp); print_rules("expression", "implicitFunctionCall");}
    break;

  case 33: /* expression: "break"  */
                                            { (yyval.t_exp) = new ast::BreakExp((yyloc)); print_rules("expression", "BREAK");}
    break;

  case 34: /* expression: "continue"  */
                                            { (yyval.t_exp) = new ast::ContinueExp((yyloc)); print_rules("expression", "CONTINUE");}
    break;

  case 35: /* expression: returnControl  */
                                            { (yyval.t_exp) = (yyvsp[0].t_return_exp); print_rules("expression", "returnControl");}
    break;

  case 36: /* expression: "line comment"  */
                                            { (yyval.t_exp) = new ast::CommentExp((yyloc), (yyvsp[0].comment)); print_rules("expression", "COMMENT");}
    break;

  case 37: /* expression: error  */
                                   {
    print_rules("expression", "error");
    (yyval.t_exp) = new ast::CommentExp((yyloc), new std::wstring(L"@@ ERROR RECOVERY @@"));
    StopOnError();
  }
    break;

  case 38: /* implicitFunctionCall: implicitFunctionCall implicitCallable  */
                                             {
                          print_rules("implicitFunctionCall", "implicitFunctionCall implicitCallable");
                          (yyvsp[-1].t_call_exp)->addArg((yyvsp[0].t_string_exp));
                          (yyvsp[-1].t_call_exp)->setLocation((yyloc));
                          (yyval.t_call_exp) = (yyvsp[-1].t_call_exp);
                        }
    break;

  case 39: /* implicitFunctionCall: "identifier" implicitCallable  */
                                     {
                          print_rules("implicitFunctionCall", "ID implicitCallable");
                          ast::exps_t* tmp = new ast::exps_t;
                          tmp->push_back((yyvsp[0].t_string_exp));
                          (yyval.t_call_exp) = new ast::CallExp((yyloc), *new ast::SimpleVar((yylsp[-1]), symbol::Symbol(*(yyvsp[-1].str))), *tmp);
                          delete (yyvsp[-1].str);
                        }
    break;

  case 40: /* implicitCallable: "identifier"  */
                        { (yyval.t_string_exp) = new ast::StringExp((yyloc), *(yyvsp[0].str)); delete (yyvsp[0].str);print_rules("implicitCallable", "ID");}
    break;

  case 41: /* implicitCallable: "integer"  */
                        {
                              print_rules("implicitCallable", (yyvsp[0].number));
                              std::wstringstream tmp;
                              tmp << (yyvsp[0].number);
                              (yyval.t_string_exp) = new ast::StringExp((yyloc), tmp.str());
                        }
    break;

  case 42: /* implicitCallable: "number"  */
                        {
                              print_rules("implicitCallable", (yyvsp[0].number));
                              std::wstringstream tmp;
                              tmp << (yyvsp[0].number);
                              (yyval.t_string_exp) = new ast::StringExp((yyloc), tmp.str());
                        }
    break;

  case 43: /* implicitCallable: "float"  */
                        {
                              print_rules("implicitCallable", (yyvsp[0].number));
                              std::wstringstream tmp;
                              tmp << (yyvsp[0].number);
                              (yyval.t_string_exp) = new ast::StringExp((yyloc), tmp.str());
                        }
    break;

  case 44: /* implicitCallable: "string"  */
                        { (yyval.t_string_exp) = new ast::StringExp((yyloc), *(yyvsp[0].str)); delete (yyvsp[0].str);print_rules("implicitCallable", "STR");}
    break;

  case 45: /* implicitCallable: "$"  */
                        { (yyval.t_string_exp) = new ast::StringExp((yyloc), std::wstring(L"$")); print_rules("implicitCallable", "DOLLAR");}
    break;

  case 46: /* implicitCallable: "%t or %T"  */
                        { (yyval.t_string_exp) = new ast::StringExp((yyloc), std::wstring(L"%t")); print_rules("implicitCallable", "BOOLTRUE");}
    break;

  case 47: /* implicitCallable: "%f or %F"  */
                        { (yyval.t_string_exp) = new ast::StringExp((yyloc), std::wstring(L"%f")); print_rules("implicitCallable", "BOOLFALSE");}
    break;

  case 48: /* implicitCallable: implicitCallable "." "identifier"  */
                            {
                              print_rules("implicitCallable", "implicitCallable DOT ID");
                              std::wstringstream tmp;
                              tmp << (yyvsp[-2].t_string_exp)->getValue() << "." << *(yyvsp[0].str);
                              (yyval.t_string_exp) = new ast::StringExp((yyloc), tmp.str());
                              delete (yyvsp[0].str);
                        }
    break;

  case 49: /* implicitCallable: "path"  */
                        { (yyval.t_string_exp) = new ast::StringExp((yyloc), *(yyvsp[0].path)); delete (yyvsp[0].path);print_rules("implicitCallable", "PATH");}
    break;

  case 50: /* functionCall: simpleFunctionCall  */
                                { (yyval.t_call_exp) = (yyvsp[0].t_call_exp); print_rules("functionCall", "simpleFunctionCall");}
    break;

  case 51: /* functionCall: "(" functionCall ")"  */
                                { (yyval.t_call_exp) = (yyvsp[-1].t_call_exp); print_rules("functionCall", "LPAREN functionCall RPAREN");}
    break;

  case 52: /* simpleFunctionCall: "identifier" "(" functionArgs ")"  */
                                    { (yyval.t_call_exp) = new ast::CallExp((yyloc), *new ast::SimpleVar((yylsp[-3]), symbol::Symbol(*(yyvsp[-3].str))), *(yyvsp[-1].t_list_exp)); delete (yyvsp[-3].str);print_rules("simpleFunctionCall", "ID LPAREN functionArgs RPAREN");}
    break;

  case 53: /* simpleFunctionCall: "identifier" "{" functionArgs "}"  */
                                    { (yyval.t_call_exp) = new ast::CellCallExp((yyloc), *new ast::SimpleVar((yylsp[-3]), symbol::Symbol(*(yyvsp[-3].str))), *(yyvsp[-1].t_list_exp)); delete (yyvsp[-3].str);print_rules("simpleFunctionCall", "ID LBRACE functionArgs RBRACE");}
    break;

  case 54: /* simpleFunctionCall: "identifier" "(" ")"  */
                                    { (yyval.t_call_exp) = new ast::CallExp((yyloc), *new ast::SimpleVar((yylsp[-2]), symbol::Symbol(*(yyvsp[-2].str))), *new ast::exps_t); delete (yyvsp[-2].str);print_rules("simpleFunctionCall", "ID LPAREN RPAREN");}
    break;

  case 55: /* simpleFunctionCall: "identifier" "{" "}"  */
                                    { (yyval.t_call_exp) = new ast::CellCallExp((yyloc), *new ast::SimpleVar((yylsp[-2]), symbol::Symbol(*(yyvsp[-2].str))), *new ast::exps_t); delete (yyvsp[-2].str);print_rules("simpleFunctionCall", "ID LBRACE RBRACE");}
    break;

  case 56: /* simpleFunctionCall: "enumeration" "(" functionArgs ")"  */
                                         { (yyval.t_call_exp) = new ast::CallExp((yyloc), *new ast::SimpleVar((yylsp[-3]), symbol::Symbol(L"enumeration")), *(yyvsp[-1].t_list_exp)); print_rules("simpleFunctionCall", "ENUMERATION LPAREN functionArgs RPAREN");}
    break;

  case 57: /* functionArgs: variable  */
                                            {(yyval.t_list_exp) = new ast::exps_t;(yyval.t_list_exp)->push_back((yyvsp[0].t_exp));print_rules("functionArgs", "variable");}
    break;

  case 58: /* functionArgs: functionCall  */
                                            {(yyval.t_list_exp) = new ast::exps_t;(yyval.t_list_exp)->push_back((yyvsp[0].t_call_exp));print_rules("functionArgs", "functionCall");}
    break;

  case 59: /* functionArgs: ":"  */
                                            {(yyval.t_list_exp) = new ast::exps_t;(yyval.t_list_exp)->push_back(new ast::ColonVar((yylsp[0])));print_rules("functionArgs", "COLON");}
    break;

  case 60: /* functionArgs: variableDeclaration  */
                                            {(yyval.t_list_exp) = new ast::exps_t;(yyval.t_list_exp)->push_back((yyvsp[0].t_assign_exp));print_rules("functionArgs", "variableDeclaration");}
    break;

  case 61: /* functionArgs: ","  */
                                            {(yyval.t_list_exp) = new ast::exps_t;(yyval.t_list_exp)->push_back(new ast::NilExp((yylsp[0])));(yyval.t_list_exp)->push_back(new ast::NilExp((yylsp[0])));print_rules("functionArgs", "COMMA");}
    break;

  case 62: /* functionArgs: "," variable  */
                                            {(yyval.t_list_exp) = new ast::exps_t;(yyval.t_list_exp)->push_back(new ast::NilExp((yylsp[-1])));(yyval.t_list_exp)->push_back((yyvsp[0].t_exp));print_rules("functionArgs", "COMMA variable");}
    break;

  case 63: /* functionArgs: "," functionCall  */
                                            {(yyval.t_list_exp) = new ast::exps_t;(yyval.t_list_exp)->push_back(new ast::NilExp((yylsp[-1])));(yyval.t_list_exp)->push_back((yyvsp[0].t_call_exp));print_rules("functionArgs", "COMMA functionCall");}
    break;

  case 64: /* functionArgs: "," ":"  */
                                            {(yyval.t_list_exp) = new ast::exps_t;(yyval.t_list_exp)->push_back(new ast::NilExp((yylsp[-1])));(yyval.t_list_exp)->push_back(new ast::ColonVar((yylsp[0])));print_rules("functionArgs", "COMMA COLON");}
    break;

  case 65: /* functionArgs: "," variableDeclaration  */
                                            {(yyval.t_list_exp) = new ast::exps_t;(yyval.t_list_exp)->push_back(new ast::NilExp((yylsp[-1])));(yyval.t_list_exp)->push_back((yyvsp[0].t_assign_exp));print_rules("functionArgs", "COMMA variableDeclaration");}
    break;

  case 66: /* functionArgs: functionArgs ","  */
                                            {(yyvsp[-1].t_list_exp)->push_back(new ast::NilExp((yylsp[0])));(yyval.t_list_exp) = (yyvsp[-1].t_list_exp);print_rules("functionArgs", "functionArgs COMMA");}
    break;

  case 67: /* functionArgs: functionArgs "," variable  */
                                            {(yyvsp[-2].t_list_exp)->push_back((yyvsp[0].t_exp));(yyval.t_list_exp) = (yyvsp[-2].t_list_exp);print_rules("functionArgs", "functionArgs COMMA variable");}
    break;

  case 68: /* functionArgs: functionArgs "," functionCall  */
                                            {(yyvsp[-2].t_list_exp)->push_back((yyvsp[0].t_call_exp));(yyval.t_list_exp) = (yyvsp[-2].t_list_exp);print_rules("functionArgs", "functionArgs COMMA functionCall");}
    break;

  case 69: /* functionArgs: functionArgs "," ":"  */
                                            {(yyvsp[-2].t_list_exp)->push_back(new ast::ColonVar((yylsp[-2])));(yyval.t_list_exp) = (yyvsp[-2].t_list_exp);print_rules("functionArgs", "functionArgs COMMA COLON");}
    break;

  case 70: /* functionArgs: functionArgs "," variableDeclaration  */
                                            {(yyvsp[-2].t_list_exp)->push_back((yyvsp[0].t_assign_exp));(yyval.t_list_exp) = (yyvsp[-2].t_list_exp);print_rules("functionArgs", "functionArgs COMMA variableDeclaration");}
    break;

  case 71: /* classDeclaration: "classdef" "identifier" declarationBreak enumerationDeclaration declarationBreak "end"  */
                                                                         { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-4].str)), *new ast::exps_t, *(yyvsp[-2].t_list_exp), *new ast::exps_t, *new ast::exps_t); }
    break;

  case 72: /* classDeclaration: "classdef" "identifier" "<" superClassList declarationBreak enumerationDeclaration declarationBreak "end"  */
                                                                                             { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-6].str)), *(yyvsp[-4].t_list_exp), *(yyvsp[-2].t_list_exp), *new ast::exps_t, *new ast::exps_t); }
    break;

  case 73: /* classDeclaration: "classdef" "identifier" declarationBreak enumerationDeclaration declarationBreak propertiesDeclaration declarationBreak "end"  */
                                                                                                                  { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-6].str)), *new ast::exps_t, *(yyvsp[-4].t_list_exp), *(yyvsp[-2].t_list_exp), *new ast::exps_t); }
    break;

  case 74: /* classDeclaration: "classdef" "identifier" "<" superClassList declarationBreak enumerationDeclaration declarationBreak propertiesDeclaration declarationBreak "end"  */
                                                                                                                                    { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-8].str)), *(yyvsp[-6].t_list_exp), *(yyvsp[-4].t_list_exp), *(yyvsp[-2].t_list_exp), *new ast::exps_t); }
    break;

  case 75: /* classDeclaration: "classdef" "identifier" declarationBreak enumerationDeclaration declarationBreak methodsDeclaration declarationBreak "end"  */
                                                                                                               { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-6].str)), *new ast::exps_t, *(yyvsp[-4].t_list_exp), *new ast::exps_t, *(yyvsp[-2].t_list_exp)); }
    break;

  case 76: /* classDeclaration: "classdef" "identifier" "<" superClassList declarationBreak enumerationDeclaration declarationBreak methodsDeclaration declarationBreak "end"  */
                                                                                                                                 { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-8].str)), *(yyvsp[-6].t_list_exp), *(yyvsp[-4].t_list_exp), *new ast::exps_t, *(yyvsp[-2].t_list_exp)); }
    break;

  case 77: /* classDeclaration: "classdef" "identifier" declarationBreak enumerationDeclaration declarationBreak propertiesDeclaration declarationBreak methodsDeclaration declarationBreak "end"  */
                                                                                                                                                      { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-8].str)), *new ast::exps_t, *(yyvsp[-6].t_list_exp), *(yyvsp[-4].t_list_exp), *(yyvsp[-2].t_list_exp)); }
    break;

  case 78: /* classDeclaration: "classdef" "identifier" "<" superClassList declarationBreak enumerationDeclaration declarationBreak propertiesDeclaration declarationBreak methodsDeclaration declarationBreak "end"  */
                                                                                                                                                                        { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-10].str)), *(yyvsp[-8].t_list_exp), *(yyvsp[-6].t_list_exp), *(yyvsp[-4].t_list_exp), *(yyvsp[-2].t_list_exp)); }
    break;

  case 79: /* classDeclaration: "classdef" "identifier" declarationBreak enumerationDeclaration declarationBreak methodsDeclaration declarationBreak propertiesDeclaration declarationBreak "end"  */
                                                                                                                                                      { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-8].str)), *new ast::exps_t, *(yyvsp[-6].t_list_exp), *(yyvsp[-2].t_list_exp), *(yyvsp[-4].t_list_exp)); }
    break;

  case 80: /* classDeclaration: "classdef" "identifier" "<" superClassList declarationBreak enumerationDeclaration declarationBreak methodsDeclaration declarationBreak propertiesDeclaration declarationBreak "end"  */
                                                                                                                                                                        { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-10].str)), *(yyvsp[-8].t_list_exp), *(yyvsp[-6].t_list_exp), *(yyvsp[-2].t_list_exp), *(yyvsp[-4].t_list_exp)); }
    break;

  case 81: /* classDeclaration: "classdef" "identifier" declarationBreak propertiesDeclaration declarationBreak "end"  */
                                                                          { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-4].str)), *new ast::exps_t, *new ast::exps_t, *(yyvsp[-2].t_list_exp), *new ast::exps_t); }
    break;

  case 82: /* classDeclaration: "classdef" "identifier" "<" superClassList declarationBreak propertiesDeclaration declarationBreak "end"  */
                                                                                            { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-6].str)), *(yyvsp[-4].t_list_exp), *new ast::exps_t, *(yyvsp[-2].t_list_exp), *new ast::exps_t); }
    break;

  case 83: /* classDeclaration: "classdef" "identifier" declarationBreak propertiesDeclaration declarationBreak enumerationDeclaration declarationBreak "end"  */
                                                                                                                  { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-6].str)), *new ast::exps_t, *(yyvsp[-2].t_list_exp), *(yyvsp[-4].t_list_exp), *new ast::exps_t); }
    break;

  case 84: /* classDeclaration: "classdef" "identifier" "<" superClassList declarationBreak propertiesDeclaration declarationBreak enumerationDeclaration declarationBreak "end"  */
                                                                                                                                    { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-8].str)), *(yyvsp[-6].t_list_exp), *(yyvsp[-2].t_list_exp), *(yyvsp[-4].t_list_exp), *new ast::exps_t); }
    break;

  case 85: /* classDeclaration: "classdef" "identifier" declarationBreak propertiesDeclaration declarationBreak methodsDeclaration declarationBreak "end"  */
                                                                                                              { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-6].str)), *new ast::exps_t, *new ast::exps_t, *(yyvsp[-4].t_list_exp), *(yyvsp[-2].t_list_exp)); }
    break;

  case 86: /* classDeclaration: "classdef" "identifier" "<" superClassList declarationBreak propertiesDeclaration declarationBreak methodsDeclaration declarationBreak "end"  */
                                                                                                                                { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-8].str)), *(yyvsp[-6].t_list_exp), *new ast::exps_t, *(yyvsp[-4].t_list_exp), *(yyvsp[-2].t_list_exp)); }
    break;

  case 87: /* classDeclaration: "classdef" "identifier" declarationBreak propertiesDeclaration declarationBreak enumerationDeclaration declarationBreak methodsDeclaration declarationBreak "end"  */
                                                                                                                                                      { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-8].str)), *new ast::exps_t, *(yyvsp[-4].t_list_exp), *(yyvsp[-6].t_list_exp), *(yyvsp[-2].t_list_exp)); }
    break;

  case 88: /* classDeclaration: "classdef" "identifier" "<" superClassList declarationBreak propertiesDeclaration declarationBreak enumerationDeclaration declarationBreak methodsDeclaration declarationBreak "end"  */
                                                                                                                                                                        { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-10].str)), *(yyvsp[-8].t_list_exp), *(yyvsp[-4].t_list_exp), *(yyvsp[-6].t_list_exp), *(yyvsp[-2].t_list_exp)); }
    break;

  case 89: /* classDeclaration: "classdef" "identifier" declarationBreak propertiesDeclaration declarationBreak methodsDeclaration declarationBreak enumerationDeclaration declarationBreak "end"  */
                                                                                                                                                      { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-8].str)), *new ast::exps_t, *(yyvsp[-2].t_list_exp), *(yyvsp[-6].t_list_exp), *(yyvsp[-4].t_list_exp)); }
    break;

  case 90: /* classDeclaration: "classdef" "identifier" "<" superClassList declarationBreak propertiesDeclaration declarationBreak methodsDeclaration declarationBreak enumerationDeclaration declarationBreak "end"  */
                                                                                                                                                                        { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-10].str)), *(yyvsp[-8].t_list_exp), *(yyvsp[-2].t_list_exp), *(yyvsp[-4].t_list_exp), *(yyvsp[-6].t_list_exp)); }
    break;

  case 91: /* classDeclaration: "classdef" "identifier" declarationBreak methodsDeclaration declarationBreak "end"  */
                                                                       { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-4].str)), *new ast::exps_t, *new ast::exps_t, *new ast::exps_t, *(yyvsp[-2].t_list_exp)); }
    break;

  case 92: /* classDeclaration: "classdef" "identifier" "<" superClassList declarationBreak methodsDeclaration declarationBreak "end"  */
                                                                                         { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-6].str)), *(yyvsp[-4].t_list_exp), *new ast::exps_t, *new ast::exps_t, *(yyvsp[-2].t_list_exp)); }
    break;

  case 93: /* classDeclaration: "classdef" "identifier" declarationBreak "end"  */
                                                 { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-2].str)), *new ast::exps_t, *new ast::exps_t, *new ast::exps_t, *new ast::exps_t); }
    break;

  case 94: /* classDeclaration: "classdef" "identifier" "<" superClassList declarationBreak "end"  */
                                                                   { (yyval.t_exp) = new ast::ClassDec((yyloc), symbol::Symbol(*(yyvsp[-4].str)), *(yyvsp[-2].t_list_exp), *new ast::exps_t, *new ast::exps_t, *new ast::exps_t); }
    break;

  case 95: /* superClassList: "identifier"  */
   { (yyval.t_list_exp) = new ast::exps_t; (yyval.t_list_exp)->push_back(new ast::SimpleVar((yylsp[0]), symbol::Symbol(*(yyvsp[0].str)))); }
    break;

  case 96: /* superClassList: superClassList "&" "identifier"  */
                        { (yyval.t_list_exp) = (yyvsp[-2].t_list_exp); (yyval.t_list_exp)->push_back(new ast::SimpleVar((yylsp[0]), symbol::Symbol(*(yyvsp[0].str))));}
    break;

  case 97: /* enumerationDeclaration: "enumeration" declarationBreak enumerationBody "end"  */
                                                 { (yyval.t_list_exp) = (yyvsp[-1].t_list_exp); }
    break;

  case 98: /* enumerationBody: enumerationBody "identifier" declarationBreak  */
                                    { (yyval.t_list_exp) = (yyvsp[-2].t_list_exp); (yyval.t_list_exp)->push_back(new ast::SimpleVar((yylsp[-1]), symbol::Symbol(*(yyvsp[-1].str)))); }
    break;

  case 99: /* enumerationBody: enumerationBody simpleFunctionCall declarationBreak  */
                                                      { (yyval.t_list_exp) = (yyvsp[-2].t_list_exp); (yyval.t_list_exp)->push_back((yyvsp[-1].t_call_exp)); }
    break;

  case 100: /* enumerationBody: "identifier" declarationBreak  */
                      { (yyval.t_list_exp) = new ast::exps_t; (yyval.t_list_exp)->push_back(new ast::SimpleVar((yylsp[-1]), symbol::Symbol(*(yyvsp[-1].str)))); }
    break;

  case 101: /* enumerationBody: simpleFunctionCall declarationBreak  */
                                      { (yyval.t_list_exp) = new ast::exps_t; (yyval.t_list_exp)->push_back((yyvsp[-1].t_call_exp)); }
    break;

  case 102: /* propertiesDeclaration: "properties" declarationBreak propertiesBody "end"  */
                                               { (yyval.t_list_exp) = (yyvsp[-1].t_list_exp); }
    break;

  case 103: /* propertiesBody: propertiesBody argumentDeclaration declarationBreak  */
                                                    { (yyval.t_list_exp) = (yyvsp[-2].t_list_exp); (yyval.t_list_exp)->push_back((yyvsp[-1].t_argument_dec)); }
    break;

  case 104: /* propertiesBody: argumentDeclaration declarationBreak  */
                                       { (yyval.t_list_exp) = new ast::exps_t; (yyval.t_list_exp)->push_back((yyvsp[-1].t_argument_dec)); }
    break;

  case 105: /* methodsDeclaration: "methods" declarationBreak methodsBody "end"  */
                                         { (yyval.t_list_exp) = (yyvsp[-1].t_list_exp); }
    break;

  case 106: /* methodsBody: methodsBody functionDeclaration declarationBreak  */
                                                 { (yyval.t_list_exp) = (yyvsp[-2].t_list_exp); (yyval.t_list_exp)->push_back((yyvsp[-1].t_function_dec)); print_rules("methodsBody", "methodsBody functionDeclaration declarationBreak"); }
    break;

  case 107: /* methodsBody: functionDeclaration declarationBreak  */
                                       { (yyval.t_list_exp) = new ast::exps_t; (yyval.t_list_exp)->push_back((yyvsp[-1].t_function_dec)); print_rules("methodsBody", "functionDeclaration declarationBreak"); }
    break;

  case 108: /* functionDeclaration: "function" "identifier" "=" "identifier" functionDeclarationArguments declarationBreak functionBody endfunction  */
                                                                                             {
                  print_rules("functionDeclaration", "FUNCTION ID ASSIGN ID functionDeclarationArguments declarationBreak functionBody endfunction");
                  ast::exps_t* tmp = new ast::exps_t;
                  tmp->push_back(new ast::SimpleVar((yylsp[-6]), symbol::Symbol(*(yyvsp[-6].str))));
                  (yyval.t_function_dec) = new ast::FunctionDec((yyloc),
                                symbol::Symbol(*(yyvsp[-4].str)),
                                *new ast::ArrayListVar((yylsp[-3]), *(yyvsp[-3].t_list_var)),
                                *new ast::ArrayListVar((yylsp[-6]), *tmp),
                                *(yyvsp[-1].t_seq_exp));
                  delete (yyvsp[-6].str);
                  delete (yyvsp[-4].str);
                }
    break;

  case 109: /* functionDeclaration: "function" "[" functionDeclarationReturns "]" "=" "identifier" functionDeclarationArguments declarationBreak functionBody endfunction  */
                                                                                                                                     {
                  print_rules("functionDeclaration", "FUNCTION LBRACK functionDeclarationReturns RBRACK ASSIGN ID functionDeclarationArguments declarationBreak functionBody endfunction");
                  (yyval.t_function_dec) = new ast::FunctionDec((yyloc),
                                symbol::Symbol(*(yyvsp[-4].str)),
                                *new ast::ArrayListVar((yylsp[-3]), *(yyvsp[-3].t_list_var)),
                                *new ast::ArrayListVar((yylsp[-7]) ,*(yyvsp[-7].t_list_var)),
                                *(yyvsp[-1].t_seq_exp));
                  delete (yyvsp[-4].str);
                }
    break;

  case 110: /* functionDeclaration: "function" "[" "]" "=" "identifier" functionDeclarationArguments declarationBreak functionBody endfunction  */
                                                                                                          {
                  print_rules("functionDeclaration", "FUNCTION LBRACK RBRACK ASSIGN ID functionDeclarationArguments declarationBreak functionBody endfunction");
                  ast::exps_t* tmp = new ast::exps_t;
                  (yyval.t_function_dec) = new ast::FunctionDec((yyloc),
                                symbol::Symbol(*(yyvsp[-4].str)),
                                *new ast::ArrayListVar((yylsp[-3]), *(yyvsp[-3].t_list_var)),
                                *new ast::ArrayListVar((yylsp[-7]), *tmp),
                                *(yyvsp[-1].t_seq_exp));
                  delete (yyvsp[-4].str);
                }
    break;

  case 111: /* functionDeclaration: "function" "identifier" functionDeclarationArguments declarationBreak functionBody endfunction  */
                                                                                     {
                  print_rules("functionDeclaration", "FUNCTION ID functionDeclarationArguments declarationBreak functionBody endfunction");
                  ast::exps_t* tmp = new ast::exps_t;
                  (yyval.t_function_dec) = new ast::FunctionDec((yyloc),
                                symbol::Symbol(*(yyvsp[-4].str)),
                                *new ast::ArrayListVar((yylsp[-3]), *(yyvsp[-3].t_list_var)),
                                *new ast::ArrayListVar((yyloc), *tmp),
                                *(yyvsp[-1].t_seq_exp));
                  delete (yyvsp[-4].str);
                }
    break;

  case 114: /* functionDeclarationReturns: idList  */
        { (yyval.t_list_var) = (yyvsp[0].t_list_var); print_rules("functionDeclarationReturns", "idList");}
    break;

  case 115: /* functionDeclarationArguments: "(" idList ")"  */
                            { (yyval.t_list_var) = (yyvsp[-1].t_list_var); print_rules("functionDeclarationArguments", "LPAREN idList RPAREN");}
    break;

  case 116: /* functionDeclarationArguments: "(" ")"  */
                            { (yyval.t_list_var) = new ast::exps_t;    print_rules("functionDeclarationArguments", "LPAREN RPAREN");}
    break;

  case 117: /* functionDeclarationArguments: %empty  */
                            { (yyval.t_list_var) = new ast::exps_t;    print_rules("functionDeclarationArguments", "Epsilon");}
    break;

  case 118: /* idList: idList "," "identifier"  */
                {
                    print_rules("idList", "idList COMMA ID");
                    (yyvsp[-2].t_list_var)->push_back(new ast::SimpleVar((yylsp[0]), symbol::Symbol(*(yyvsp[0].str))));
                    delete (yyvsp[0].str);
                    (yyval.t_list_var) = (yyvsp[-2].t_list_var);
                }
    break;

  case 119: /* idList: "identifier"  */
                {
                    print_rules("idList", "ID");
                    (yyval.t_list_var) = new ast::exps_t;
                    (yyval.t_list_var)->push_back(new ast::SimpleVar((yyloc), symbol::Symbol(*(yyvsp[0].str))));
                    delete (yyvsp[0].str);
                }
    break;

  case 120: /* declarationBreak: lineEnd  */
                { /* !! Do Nothing !! */ print_rules("declarationBreak", "lineEnd");}
    break;

  case 121: /* declarationBreak: ";"  */
                { /* !! Do Nothing !! */ print_rules("declarationBreak", "SEMI");}
    break;

  case 122: /* declarationBreak: ";" "end of line"  */
                { /* !! Do Nothing !! */ print_rules("declarationBreak", "SEMI EOL");}
    break;

  case 123: /* declarationBreak: ","  */
                { /* !! Do Nothing !! */ print_rules("declarationBreak", "COMMA");}
    break;

  case 124: /* declarationBreak: "," "end of line"  */
                { /* !! Do Nothing !! */ print_rules("declarationBreak", "COMMA EOL");}
    break;

  case 125: /* functionBody: expressions  */
                    {
                        print_rules("functionBody", "expressions");
                        (yyvsp[0].t_seq_exp)->getLocation().last_line = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_line;
                        (yyvsp[0].t_seq_exp)->getLocation().last_column = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_column;
                        (yyval.t_seq_exp) = (yyvsp[0].t_seq_exp);
                    }
    break;

  case 126: /* functionBody: %empty  */
                    {
                        print_rules("functionBody", "Epsilon");
                        ast::exps_t* tmp = new ast::exps_t;
                        #ifdef BUILD_DEBUG_AST
                            tmp->push_back(new ast::CommentExp((yyloc), new std::wstring(L"Empty function body")));
                        #endif
                        (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *tmp);
                    }
    break;

  case 127: /* condition: functionCall  */
                                    { (yyval.t_exp) = (yyvsp[0].t_call_exp); print_rules("condition", "functionCall");}
    break;

  case 128: /* condition: variable  */
                                    { (yyval.t_exp) = (yyvsp[0].t_exp); print_rules("condition", "variable");}
    break;

  case 129: /* comparison: variable rightComparable  */
                                {
                      print_rules("comparison", "variable rightComparable");
                      delete &((yyvsp[0].t_op_exp)->getLeft());
                      (yyvsp[0].t_op_exp)->setLeft(*(yyvsp[-1].t_exp));
                      (yyvsp[0].t_op_exp)->setLocation((yyloc));
                      (yyval.t_op_exp) = (yyvsp[0].t_op_exp);
                    }
    break;

  case 130: /* comparison: functionCall rightComparable  */
                                      {
                      print_rules("comparison", "functionCall rightComparable");
                      delete &((yyvsp[0].t_op_exp)->getLeft());
                      (yyvsp[0].t_op_exp)->setLeft(*(yyvsp[-1].t_call_exp));
                      (yyvsp[0].t_op_exp)->setLocation((yyloc));
                      (yyval.t_op_exp) = (yyvsp[0].t_op_exp);
                    }
    break;

  case 131: /* rightComparable: "&" variable  */
                        { (yyval.t_op_exp) = new ast::LogicalOpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::LogicalOpExp::logicalAnd, *(yyvsp[0].t_exp)); print_rules("rightComparable", "AND variable");}
    break;

  case 132: /* rightComparable: "&" functionCall  */
                        { (yyval.t_op_exp) = new ast::LogicalOpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::LogicalOpExp::logicalAnd, *(yyvsp[0].t_call_exp)); print_rules("rightComparable", "AND functionCall");}
    break;

  case 133: /* rightComparable: "&" ":"  */
                        { (yyval.t_op_exp) = new ast::LogicalOpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::LogicalOpExp::logicalAnd, * new ast::ColonVar((yyloc))); print_rules("rightComparable", "AND COLON");}
    break;

  case 134: /* rightComparable: "&&" variable  */
                        { (yyval.t_op_exp) = new ast::LogicalOpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::LogicalOpExp::logicalShortCutAnd, *(yyvsp[0].t_exp)); print_rules("rightComparable", "ANDAND variable");}
    break;

  case 135: /* rightComparable: "&&" functionCall  */
                        { (yyval.t_op_exp) = new ast::LogicalOpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::LogicalOpExp::logicalShortCutAnd, *(yyvsp[0].t_call_exp)); print_rules("rightComparable", "ANDAND functionCall");}
    break;

  case 136: /* rightComparable: "&&" ":"  */
                        { (yyval.t_op_exp) = new ast::LogicalOpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::LogicalOpExp::logicalShortCutAnd, * new ast::ColonVar((yyloc))); print_rules("rightComparable", "ANDAND COLON");}
    break;

  case 137: /* rightComparable: "|" variable  */
                        { (yyval.t_op_exp) = new ast::LogicalOpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::LogicalOpExp::logicalOr, *(yyvsp[0].t_exp)); print_rules("rightComparable", "OR variable");}
    break;

  case 138: /* rightComparable: "|" functionCall  */
                        { (yyval.t_op_exp) = new ast::LogicalOpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::LogicalOpExp::logicalOr, *(yyvsp[0].t_call_exp)); print_rules("rightComparable", "OR functionCall");}
    break;

  case 139: /* rightComparable: "|" ":"  */
                        { (yyval.t_op_exp) = new ast::LogicalOpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::LogicalOpExp::logicalOr, * new ast::ColonVar((yyloc))); print_rules("rightComparable", "OR COLON");}
    break;

  case 140: /* rightComparable: "||" variable  */
                        { (yyval.t_op_exp) = new ast::LogicalOpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::LogicalOpExp::logicalShortCutOr, *(yyvsp[0].t_exp)); print_rules("rightComparable", "OROR variable");}
    break;

  case 141: /* rightComparable: "||" functionCall  */
                        { (yyval.t_op_exp) = new ast::LogicalOpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::LogicalOpExp::logicalShortCutOr, *(yyvsp[0].t_call_exp)); print_rules("rightComparable", "OROR functionCall");}
    break;

  case 142: /* rightComparable: "||" ":"  */
                        { (yyval.t_op_exp) = new ast::LogicalOpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::LogicalOpExp::logicalShortCutOr, * new ast::ColonVar((yyloc))); print_rules("rightComparable", "OROR COLON");}
    break;

  case 143: /* rightComparable: "==" variable  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::eq, *(yyvsp[0].t_exp)); print_rules("rightComparable", "EQ variable");}
    break;

  case 144: /* rightComparable: "==" functionCall  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::eq, *(yyvsp[0].t_call_exp)); print_rules("rightComparable", "EQ functionCall");}
    break;

  case 145: /* rightComparable: "==" ":"  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::eq, * new ast::ColonVar((yyloc))); print_rules("rightComparable", "EQ COLON");}
    break;

  case 146: /* rightComparable: "<> or ~=" variable  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::ne, *(yyvsp[0].t_exp)); print_rules("rightComparable", "NE variable");}
    break;

  case 147: /* rightComparable: "<> or ~=" functionCall  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::ne, *(yyvsp[0].t_call_exp)); print_rules("rightComparable", "NE functionCall");}
    break;

  case 148: /* rightComparable: "<> or ~=" ":"  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::ne, * new ast::ColonVar((yyloc))); print_rules("rightComparable", "NE COLON");}
    break;

  case 149: /* rightComparable: ">" variable  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::gt, *(yyvsp[0].t_exp)); print_rules("rightComparable", "GT variable");}
    break;

  case 150: /* rightComparable: ">" functionCall  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::gt, *(yyvsp[0].t_call_exp)); print_rules("rightComparable", "GT functionCall");}
    break;

  case 151: /* rightComparable: ">" ":"  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::gt, * new ast::ColonVar((yyloc))); print_rules("rightComparable", "GT COLON");}
    break;

  case 152: /* rightComparable: "<" variable  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::lt, *(yyvsp[0].t_exp)); print_rules("rightComparable", "LT variable");}
    break;

  case 153: /* rightComparable: "<" functionCall  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::lt, *(yyvsp[0].t_call_exp)); print_rules("rightComparable", "LT functionCall");}
    break;

  case 154: /* rightComparable: "<" ":"  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::lt, * new ast::ColonVar((yyloc))); print_rules("rightComparable", "LT COLON");}
    break;

  case 155: /* rightComparable: ">=" variable  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::ge, *(yyvsp[0].t_exp)); print_rules("rightComparable", "GE variable");}
    break;

  case 156: /* rightComparable: ">=" functionCall  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::ge, *(yyvsp[0].t_call_exp)); print_rules("rightComparable", "GE functionCall");}
    break;

  case 157: /* rightComparable: ">=" ":"  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::ge, * new ast::ColonVar((yyloc))); print_rules("rightComparable", "GE COLON");}
    break;

  case 158: /* rightComparable: "<=" variable  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::le, *(yyvsp[0].t_exp)); print_rules("rightComparable", "LE variable");}
    break;

  case 159: /* rightComparable: "<=" functionCall  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::le, *(yyvsp[0].t_call_exp)); print_rules("rightComparable", "LE functionCall");}
    break;

  case 160: /* rightComparable: "<=" ":"  */
                        { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::le, * new ast::ColonVar((yyloc))); print_rules("rightComparable", "LE COLON");}
    break;

  case 161: /* operation: variable rightOperand  */
                                 {
                      print_rules("operation", "rightOperand");
                      delete &((yyvsp[0].t_op_exp)->getLeft());
                      (yyvsp[0].t_op_exp)->setLeft(*(yyvsp[-1].t_exp));
                      (yyvsp[0].t_op_exp)->setLocation((yyloc));
                      (yyval.t_exp) = (yyvsp[0].t_op_exp);
                    }
    break;

  case 162: /* operation: functionCall rightOperand  */
                                   {
                      print_rules("operation", "functionCall rightOperand");
                      delete &((yyvsp[0].t_op_exp)->getLeft());
                      (yyvsp[0].t_op_exp)->setLeft(*(yyvsp[-1].t_call_exp));
                      (yyvsp[0].t_op_exp)->setLocation((yyloc));
                      (yyval.t_exp) = (yyvsp[0].t_op_exp);
                    }
    break;

  case 163: /* operation: "-" variable  */
                                        { if ((yyvsp[0].t_exp)->isDoubleExp()) { (yyval.t_exp) = (yyvsp[0].t_exp)->getAs<ast::DoubleExp>()->neg();  (yyvsp[0].t_exp)->setLocation((yyloc));} else { (yyval.t_exp) = new ast::OpExp((yyloc), *new ast::DoubleExp((yyloc), 0.0), ast::OpExp::unaryMinus, *(yyvsp[0].t_exp)); } print_rules("operation", "MINUS variable");}
    break;

  case 164: /* operation: "-" functionCall  */
                                        { (yyval.t_exp) = new ast::OpExp((yyloc), *new ast::DoubleExp((yyloc), 0.0), ast::OpExp::unaryMinus, *(yyvsp[0].t_call_exp)); print_rules("operation", "MINUS functionCall");}
    break;

  case 165: /* operation: "+" variable  */
                                        { if ((yyvsp[0].t_exp)->isDoubleExp()) { (yyval.t_exp) = (yyvsp[0].t_exp);} else { (yyval.t_exp) = new ast::OpExp((yyloc), *new ast::DoubleExp((yyloc), 0.0), ast::OpExp::unaryPlus, *(yyvsp[0].t_exp)); } print_rules("operation", "PLUS variable");}
    break;

  case 166: /* operation: "+" functionCall  */
                                        { (yyval.t_exp) = new ast::OpExp((yyloc), *new ast::DoubleExp((yyloc), 0.0), ast::OpExp::unaryPlus, *(yyvsp[0].t_call_exp)); print_rules("operation", "PLUS functionCall");}
    break;

  case 167: /* operation: variable "** or ^" variable  */
                                        { (yyval.t_exp) = new ast::OpExp((yyloc), *(yyvsp[-2].t_exp), ast::OpExp::power, *(yyvsp[0].t_exp)); print_rules("operation", "variable POWER variable");}
    break;

  case 168: /* operation: variable "** or ^" functionCall  */
                                        { (yyval.t_exp) = new ast::OpExp((yyloc), *(yyvsp[-2].t_exp), ast::OpExp::power, *(yyvsp[0].t_call_exp)); print_rules("operation", "variable POWER functionCall");}
    break;

  case 169: /* operation: functionCall "** or ^" variable  */
                                        { (yyval.t_exp) = new ast::OpExp((yyloc), *(yyvsp[-2].t_call_exp), ast::OpExp::power, *(yyvsp[0].t_exp)); print_rules("operation", "functionCall POWER variable");}
    break;

  case 170: /* operation: functionCall "** or ^" functionCall  */
                                        { (yyval.t_exp) = new ast::OpExp((yyloc), *(yyvsp[-2].t_call_exp), ast::OpExp::power, *(yyvsp[0].t_call_exp)); print_rules("operation", "functionCall POWER functionCall");}
    break;

  case 171: /* operation: variable ".^" variable  */
                                        { (yyval.t_exp) = new ast::OpExp((yyloc), *(yyvsp[-2].t_exp), ast::OpExp::dotpower, *(yyvsp[0].t_exp)); print_rules("operation", "variable DOTPOWER variable");}
    break;

  case 172: /* operation: variable ".^" functionCall  */
                                        { (yyval.t_exp) = new ast::OpExp((yyloc), *(yyvsp[-2].t_exp), ast::OpExp::dotpower, *(yyvsp[0].t_call_exp)); print_rules("operation", "variable DOTPOWER functionCall");}
    break;

  case 173: /* operation: functionCall ".^" variable  */
                                        { (yyval.t_exp) = new ast::OpExp((yyloc), *(yyvsp[-2].t_call_exp), ast::OpExp::dotpower, *(yyvsp[0].t_exp)); print_rules("operation", "functionCall DOTPOWER variable");}
    break;

  case 174: /* operation: functionCall ".^" functionCall  */
                                        { (yyval.t_exp) = new ast::OpExp((yyloc), *(yyvsp[-2].t_call_exp), ast::OpExp::dotpower, *(yyvsp[0].t_call_exp)); print_rules("operation", "functionCall DOTPOWER functionCall");}
    break;

  case 175: /* operation: variable "'"  */
                                        { (yyval.t_exp) = new ast::TransposeExp((yyloc), *(yyvsp[-1].t_exp), ast::TransposeExp::_Conjugate_); print_rules("operation", "variable QUOTE");}
    break;

  case 176: /* operation: variable ".'"  */
                                        { (yyval.t_exp) = new ast::TransposeExp((yyloc), *(yyvsp[-1].t_exp), ast::TransposeExp::_NonConjugate_); print_rules("operation", "variable DOTQUOTE");}
    break;

  case 177: /* operation: functionCall "'"  */
                                        { (yyval.t_exp) = new ast::TransposeExp((yyloc), *(yyvsp[-1].t_call_exp), ast::TransposeExp::_Conjugate_); print_rules("operation", "functionCall QUOTE");}
    break;

  case 178: /* operation: functionCall ".'"  */
                                        { (yyval.t_exp) = new ast::TransposeExp((yyloc), *(yyvsp[-1].t_call_exp), ast::TransposeExp::_NonConjugate_); print_rules("operation", "functionCall DOTQUOTE");}
    break;

  case 179: /* rightOperand: "+" variable  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::plus, *(yyvsp[0].t_exp)); print_rules("rightOperand", "PLUS variable");}
    break;

  case 180: /* rightOperand: "+" functionCall  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::plus, *(yyvsp[0].t_call_exp)); print_rules("rightOperand", "PLUS functionCall");}
    break;

  case 181: /* rightOperand: "-" variable  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::minus, *(yyvsp[0].t_exp)); print_rules("rightOperand", "MINUS variable");}
    break;

  case 182: /* rightOperand: "-" functionCall  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::minus, *(yyvsp[0].t_call_exp)); print_rules("rightOperand", "MINUS functionCall");}
    break;

  case 183: /* rightOperand: "*" variable  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::times, *(yyvsp[0].t_exp)); print_rules("rightOperand", "TIMES variable");}
    break;

  case 184: /* rightOperand: "*" functionCall  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::times, *(yyvsp[0].t_call_exp)); print_rules("rightOperand", "TIMES functionCall");}
    break;

  case 185: /* rightOperand: ".*" variable  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::dottimes, *(yyvsp[0].t_exp)); print_rules("rightOperand", "DOTTIMES variable");}
    break;

  case 186: /* rightOperand: ".*" functionCall  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::dottimes, *(yyvsp[0].t_call_exp)); print_rules("rightOperand", "DOTTIMES functionCall");}
    break;

  case 187: /* rightOperand: ".*." variable  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::krontimes, *(yyvsp[0].t_exp)); print_rules("rightOperand", "KRONTIMES variable");}
    break;

  case 188: /* rightOperand: ".*." functionCall  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::krontimes, *(yyvsp[0].t_call_exp)); print_rules("rightOperand", "KRONTIMES functionCall");}
    break;

  case 189: /* rightOperand: "*." variable  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::controltimes, *(yyvsp[0].t_exp)); print_rules("rightOperand", "CONTROLTIMES variable");}
    break;

  case 190: /* rightOperand: "*." functionCall  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::controltimes, *(yyvsp[0].t_call_exp)); print_rules("rightOperand", "CONTROLTIMES functionCall    ");}
    break;

  case 191: /* rightOperand: "/" variable  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::rdivide, *(yyvsp[0].t_exp)); print_rules("rightOperand", "RDIVIDE variable");}
    break;

  case 192: /* rightOperand: "/" functionCall  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::rdivide, *(yyvsp[0].t_call_exp)); print_rules("rightOperand", "RDIVIDE functionCall");}
    break;

  case 193: /* rightOperand: "./" variable  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::dotrdivide, *(yyvsp[0].t_exp)); print_rules("rightOperand", "DOTRDIVIDE variable");}
    break;

  case 194: /* rightOperand: "./" functionCall  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::dotrdivide, *(yyvsp[0].t_call_exp)); print_rules("rightOperand", "DOTRDIVIDE functionCall");}
    break;

  case 195: /* rightOperand: "./." variable  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::kronrdivide, *(yyvsp[0].t_exp)); print_rules("rightOperand", "KRONRDIVIDE variable");}
    break;

  case 196: /* rightOperand: "./." functionCall  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::kronrdivide, *(yyvsp[0].t_call_exp)); print_rules("rightOperand", "KRONRDIVIDE functionCall");}
    break;

  case 197: /* rightOperand: "/." variable  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::controlrdivide, *(yyvsp[0].t_exp)); print_rules("rightOperand", "CONTROLRDIVIDE variable");}
    break;

  case 198: /* rightOperand: "/." functionCall  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::controlrdivide, *(yyvsp[0].t_call_exp)); print_rules("rightOperand", "CONTROLRDIVIDE functionCall");}
    break;

  case 199: /* rightOperand: "\\" variable  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::ldivide, *(yyvsp[0].t_exp)); print_rules("rightOperand", "LDIVIDE variable");}
    break;

  case 200: /* rightOperand: "\\" functionCall  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::ldivide, *(yyvsp[0].t_call_exp)); print_rules("rightOperand", "LDIVIDE functionCall");}
    break;

  case 201: /* rightOperand: ".\\" variable  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::dotldivide, *(yyvsp[0].t_exp)); print_rules("rightOperand", "DOTLDIVIDE variable");}
    break;

  case 202: /* rightOperand: ".\\" functionCall  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::dotldivide, *(yyvsp[0].t_call_exp)); print_rules("rightOperand", "DOTLDIVIDE functionCall");}
    break;

  case 203: /* rightOperand: ".\\." variable  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::kronldivide, *(yyvsp[0].t_exp)); print_rules("rightOperand", "KRONLDIVIDE variable");}
    break;

  case 204: /* rightOperand: ".\\." functionCall  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::kronldivide, *(yyvsp[0].t_call_exp)); print_rules("rightOperand", "KRONLDIVIDE functionCall");}
    break;

  case 205: /* rightOperand: "\\." variable  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::controlldivide, *(yyvsp[0].t_exp)); print_rules("rightOperand", "CONTROLLDIVIDE variable");}
    break;

  case 206: /* rightOperand: "\\." functionCall  */
                                { (yyval.t_op_exp) = new ast::OpExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), ast::OpExp::controlldivide, *(yyvsp[0].t_call_exp)); print_rules("rightOperand", "CONTROLLDIVIDE functionCall");}
    break;

  case 207: /* listableBegin: ":" variable  */
                        { (yyval.t_exp) = (yyvsp[0].t_exp); print_rules("listableBegin", "COLON variable");}
    break;

  case 208: /* listableBegin: ":" functionCall  */
                        { (yyval.t_exp) = (yyvsp[0].t_call_exp); print_rules("listableBegin", "COLON functionCall");}
    break;

  case 209: /* listableEnd: listableBegin ":" variable  */
                                    { (yyval.t_implicit_list) = new ast::ListExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), *(yyvsp[-2].t_exp), *(yyvsp[0].t_exp), true); print_rules("listableEnd", "listableBegin COLON variable");}
    break;

  case 210: /* listableEnd: listableBegin ":" functionCall  */
                                    { (yyval.t_implicit_list) = new ast::ListExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), *(yyvsp[-2].t_exp), *(yyvsp[0].t_call_exp), true); print_rules("listableEnd", "listableBegin COLON functionCall");}
    break;

  case 211: /* listableEnd: listableBegin  */
                                    { (yyval.t_implicit_list) = new ast::ListExp((yyloc), *new ast::CommentExp((yyloc), new std::wstring(L"Should not stay in that state")), *new ast::DoubleExp((yyloc), 1.0), *(yyvsp[0].t_exp)); print_rules("listableEnd", "listableBegin ");}
    break;

  case 212: /* variable: "~ or @" variable  */
                                            { (yyval.t_exp) = new ast::NotExp((yyloc), *(yyvsp[0].t_exp)); print_rules("variable", "NOT variable");}
    break;

  case 213: /* variable: "~ or @" functionCall  */
                                            { (yyval.t_exp) = new ast::NotExp((yyloc), *(yyvsp[0].t_call_exp)); print_rules("variable", "NOT functionCall");}
    break;

  case 214: /* variable: variable "." "identifier"  */
                                            { (yyval.t_exp) = new ast::FieldExp((yyloc), *(yyvsp[-2].t_exp), *new ast::SimpleVar((yyloc), symbol::Symbol(*(yyvsp[0].str)))); delete (yyvsp[0].str);print_rules("variable", "variable DOT ID");}
    break;

  case 215: /* variable: variable "." keywords  */
                                            { (yyval.t_exp) = new ast::FieldExp((yyloc), *(yyvsp[-2].t_exp), *(yyvsp[0].t_simple_var)); print_rules("variable", "variable DOT keywords");}
    break;

  case 216: /* variable: variable "." functionCall  */
                                            {
                              print_rules("variable", "variable DOT functionCall");
                              (yyvsp[0].t_call_exp)->setName(new ast::FieldExp((yyloc), *(yyvsp[-2].t_exp), (yyvsp[0].t_call_exp)->getName()));
                              (yyvsp[0].t_call_exp)->setLocation((yyloc));
                              (yyval.t_exp) = (yyvsp[0].t_call_exp);
}
    break;

  case 217: /* variable: functionCall "." "identifier"  */
                                            { (yyval.t_exp) = new ast::FieldExp((yyloc), *(yyvsp[-2].t_call_exp), *new ast::SimpleVar((yyloc), symbol::Symbol(*(yyvsp[0].str)))); delete (yyvsp[0].str); print_rules("variable", "functionCall DOT ID");}
    break;

  case 218: /* variable: functionCall "." keywords  */
                                            { (yyval.t_exp) = new ast::FieldExp((yyloc), *(yyvsp[-2].t_call_exp), *(yyvsp[0].t_simple_var)); print_rules("variable", "functionCall DOT keywords");}
    break;

  case 219: /* variable: variable listableEnd  */
                                            {
    print_rules("variable", "variable listableEnd");
    (yyval.t_exp) = new ast::ListExp((yyloc), *(yyvsp[-1].t_exp), *((yyvsp[0].t_implicit_list)->getStep().clone()), *((yyvsp[0].t_implicit_list)->getEnd().clone()), (yyvsp[0].t_implicit_list)->hasExplicitStep());
    delete((yyvsp[0].t_implicit_list));
}
    break;

  case 220: /* variable: functionCall listableEnd  */
                                                   {
    print_rules("variable", "functionCall listableEnd");
    (yyval.t_exp) = new ast::ListExp((yyloc), *(yyvsp[-1].t_call_exp), *((yyvsp[0].t_implicit_list)->getStep().clone()), *((yyvsp[0].t_implicit_list)->getEnd().clone()), (yyvsp[0].t_implicit_list)->hasExplicitStep());
    delete((yyvsp[0].t_implicit_list));
}
    break;

  case 221: /* variable: matrix  */
                                            { (yyval.t_exp) = (yyvsp[0].t_matrix_exp); print_rules("variable", "matrix");}
    break;

  case 222: /* variable: cell  */
                                            { (yyval.t_exp) = (yyvsp[0].t_cell_exp); print_rules("variable", "cell");}
    break;

  case 223: /* variable: operation  */
                                            { (yyval.t_exp) = (yyvsp[0].t_exp); print_rules("variable", "operation");}
    break;

  case 224: /* variable: "identifier"  */
                                            { (yyval.t_exp) = new ast::SimpleVar((yyloc), symbol::Symbol(*(yyvsp[0].str))); delete (yyvsp[0].str);print_rules("variable", "ID");}
    break;

  case 225: /* variable: "integer"  */
                                            { (yyval.t_exp) = new ast::DoubleExp((yyloc), (yyvsp[0].number)); print_rules("variable", (yyvsp[0].number));}
    break;

  case 226: /* variable: "number"  */
                                            { (yyval.t_exp) = new ast::DoubleExp((yyloc), (yyvsp[0].number)); print_rules("variable", (yyvsp[0].number));}
    break;

  case 227: /* variable: "float"  */
                                            { (yyval.t_exp) = new ast::DoubleExp((yyloc), (yyvsp[0].number)); print_rules("variable", (yyvsp[0].number));}
    break;

  case 228: /* variable: "string"  */
                                            { (yyval.t_exp) = new ast::StringExp((yyloc), *(yyvsp[0].str)); delete (yyvsp[0].str);print_rules("variable", "STR");}
    break;

  case 229: /* variable: "$"  */
                                            { (yyval.t_exp) = new ast::DollarVar((yyloc)); print_rules("variable", "DOLLAR");}
    break;

  case 230: /* variable: "%t or %T"  */
                                            { (yyval.t_exp) = new ast::BoolExp((yyloc), true); print_rules("variable", "BOOLTRUE");}
    break;

  case 231: /* variable: "%f or %F"  */
                                            { (yyval.t_exp) = new ast::BoolExp((yyloc), false); print_rules("variable", "BOOLFALSE");}
    break;

  case 232: /* variable: "(" variable ")"  */
                                            { (yyval.t_exp) = (yyvsp[-1].t_exp); print_rules("variable", "LPAREN variable RPAREN");}
    break;

  case 233: /* variable: "(" variableFields ")"  */
                                            { (yyval.t_exp) = new ast::ArrayListExp((yyloc), *(yyvsp[-1].t_list_exp)); print_rules("variable", "LPAREN variableFields RPAREN");}
    break;

  case 234: /* variable: comparison  */
                                            { (yyval.t_exp) = (yyvsp[0].t_op_exp); print_rules("variable", "comparison");}
    break;

  case 235: /* variable: variable "(" functionArgs ")"  */
                                            { (yyval.t_exp) = new ast::CallExp((yyloc), *(yyvsp[-3].t_exp), *(yyvsp[-1].t_list_exp)); print_rules("variable", "variable LPAREN functionArgs RPAREN");}
    break;

  case 236: /* variable: functionCall "(" functionArgs ")"  */
                                            { (yyval.t_exp) = new ast::CallExp((yyloc), *(yyvsp[-3].t_call_exp), *(yyvsp[-1].t_list_exp)); print_rules("variable", "functionCall LPAREN functionArgs RPAREN");}
    break;

  case 237: /* variable: functionCall "(" ")"  */
                                            { (yyval.t_exp) = new ast::CallExp((yyloc), *(yyvsp[-2].t_call_exp), *new ast::exps_t); print_rules("variable", "functionCall LPAREN RPAREN");}
    break;

  case 238: /* variableFields: variableFields "," variable  */
                                     {
                    print_rules("variableFields", "variableFields COMMA variable");
                      (yyvsp[-2].t_list_exp)->push_back((yyvsp[0].t_exp));
                      (yyval.t_list_exp) = (yyvsp[-2].t_list_exp);
                    }
    break;

  case 239: /* variableFields: variableFields "," functionCall  */
                                       {
                    print_rules("variableFields", "variableFields COMMA functionCall");
                      (yyvsp[-2].t_list_exp)->push_back((yyvsp[0].t_call_exp));
                      (yyval.t_list_exp) = (yyvsp[-2].t_list_exp);
                    }
    break;

  case 240: /* variableFields: variable "," variable  */
                                 {
                      print_rules("variableFields", "variable COMMA variable");
                      (yyval.t_list_exp) = new ast::exps_t;
                      (yyval.t_list_exp)->push_back((yyvsp[-2].t_exp));
                      (yyval.t_list_exp)->push_back((yyvsp[0].t_exp));
                    }
    break;

  case 241: /* variableFields: functionCall "," functionCall  */
                                     {
                      print_rules("variableFields", "functionCall COMMA functionCall");
                      (yyval.t_list_exp) = new ast::exps_t;
                      (yyval.t_list_exp)->push_back((yyvsp[-2].t_call_exp));
                      (yyval.t_list_exp)->push_back((yyvsp[0].t_call_exp));
                    }
    break;

  case 242: /* variableFields: functionCall "," variable  */
                                     {
                      print_rules("variableFields", "functionCall COMMA variable");
                      (yyval.t_list_exp) = new ast::exps_t;
                      (yyval.t_list_exp)->push_back((yyvsp[-2].t_call_exp));
                      (yyval.t_list_exp)->push_back((yyvsp[0].t_exp));
                    }
    break;

  case 243: /* variableFields: variable "," functionCall  */
                                     {
                      print_rules("variableFields", "variable COMMA functionCall");
                      (yyval.t_list_exp) = new ast::exps_t;
                      (yyval.t_list_exp)->push_back((yyvsp[-2].t_exp));
                      (yyval.t_list_exp)->push_back((yyvsp[0].t_call_exp));
}
    break;

  case 244: /* cell: "{" matrixOrCellLines "}"  */
                                                            { (yyval.t_cell_exp) = new ast::CellExp((yyloc), *(yyvsp[-1].t_list_mline)); print_rules("cell", "LBRACE matrixOrCellLines RBRACE");}
    break;

  case 245: /* cell: "{" "end of line" matrixOrCellLines "}"  */
                                                            { (yyval.t_cell_exp) = new ast::CellExp((yyloc), *(yyvsp[-1].t_list_mline)); print_rules("cell", "variable COMMA functionCall");}
    break;

  case 246: /* cell: "{" matrixOrCellLines matrixOrCellColumns "}"  */
                                                            {
                                  print_rules("cell", "LBRACE matrixOrCellLines matrixOrCellColumns RBRACE");
                                  (yyvsp[-2].t_list_mline)->push_back(new ast::MatrixLineExp((yylsp[-1]), *(yyvsp[-1].t_list_exp)));
                                  (yyval.t_cell_exp) = new ast::CellExp((yyloc), *(yyvsp[-2].t_list_mline));
                                }
    break;

  case 247: /* cell: "{" "end of line" matrixOrCellLines matrixOrCellColumns "}"  */
                                                            {
                                  print_rules("cell", "LBRACE EOL matrixOrCellLines matrixOrCellColumns RBRACE");
                                  (yyvsp[-2].t_list_mline)->push_back(new ast::MatrixLineExp((yylsp[-1]), *(yyvsp[-1].t_list_exp)));
                                  (yyval.t_cell_exp) = new ast::CellExp((yyloc), *(yyvsp[-2].t_list_mline));
                                }
    break;

  case 248: /* cell: "{" matrixOrCellColumns "}"  */
                                                            {
                                  print_rules("cell", "LBRACE matrixOrCellColumns RBRACE");
                                  ast::exps_t* tmp = new ast::exps_t;
                                  tmp->push_back(new ast::MatrixLineExp((yylsp[-1]), *(yyvsp[-1].t_list_exp)));
                                  (yyval.t_cell_exp) = new ast::CellExp((yyloc), *tmp);
                                }
    break;

  case 249: /* cell: "{" "end of line" matrixOrCellColumns "}"  */
                                                            {
                                  print_rules("cell", "LBRACE EOL matrixOrCellColumns RBRACE");
                                  ast::exps_t* tmp = new ast::exps_t;
                                  tmp->push_back(new ast::MatrixLineExp((yylsp[-1]), *(yyvsp[-1].t_list_exp)));
                                  (yyval.t_cell_exp) = new ast::CellExp((yyloc), *tmp);
                                }
    break;

  case 250: /* cell: "{" "end of line" "}"  */
                                { ast::exps_t* tmp = new ast::exps_t;(yyval.t_cell_exp) = new ast::CellExp((yyloc), *tmp); print_rules("cell", "LBRACE EOL RBRACE");}
    break;

  case 251: /* cell: "{" "}"  */
                                { ast::exps_t* tmp = new ast::exps_t;(yyval.t_cell_exp) = new ast::CellExp((yyloc), *tmp); print_rules("cell", "LBRACE RBRACE");}
    break;

  case 252: /* matrix: "[" matrixOrCellLines "]"  */
                                                                {(yyval.t_matrix_exp) = new ast::MatrixExp((yyloc), *(yyvsp[-1].t_list_mline)); print_rules("matrix", "LBRACK matrixOrCellLines RBRACK");}
    break;

  case 253: /* matrix: "[" "end of line" matrixOrCellLines "]"  */
                                                                {(yyval.t_matrix_exp) = new ast::MatrixExp((yyloc), *(yyvsp[-1].t_list_mline)); print_rules("matrix", "LBRACK EOL matrixOrCellLines RBRACK");}
    break;

  case 254: /* matrix: "[" matrixOrCellLines matrixOrCellColumns "]"  */
                                                                {(yyvsp[-2].t_list_mline)->push_back(new ast::MatrixLineExp((yylsp[-1]), *(yyvsp[-1].t_list_exp)));(yyval.t_matrix_exp) = new ast::MatrixExp((yyloc), *(yyvsp[-2].t_list_mline));print_rules("matrix", "LBRACK matrixOrCellLines matrixOrCellColumns RBRACK");}
    break;

  case 255: /* matrix: "[" "end of line" matrixOrCellLines matrixOrCellColumns "]"  */
                                                                {(yyvsp[-2].t_list_mline)->push_back(new ast::MatrixLineExp((yylsp[-1]), *(yyvsp[-1].t_list_exp)));(yyval.t_matrix_exp) = new ast::MatrixExp((yyloc), *(yyvsp[-2].t_list_mline));print_rules("matrix", "BRACK EOL matrixOrCellLines matrixOrCellColumns RBRACK");}
    break;

  case 256: /* matrix: "[" matrixOrCellColumns "]"  */
                                                                {ast::exps_t* tmp = new ast::exps_t;tmp->push_back(new ast::MatrixLineExp((yylsp[-1]), *(yyvsp[-1].t_list_exp)));(yyval.t_matrix_exp) = new ast::MatrixExp((yyloc), *tmp);print_rules("matrix", "LBRACK matrixOrCellColumns RBRACK");}
    break;

  case 257: /* matrix: "[" "end of line" matrixOrCellColumns "]"  */
                                                                {ast::exps_t* tmp = new ast::exps_t;tmp->push_back(new ast::MatrixLineExp((yylsp[-1]), *(yyvsp[-1].t_list_exp)));(yyval.t_matrix_exp) = new ast::MatrixExp((yyloc), *tmp);print_rules("matrix", "LBRACK EOL matrixOrCellColumns RBRACK");}
    break;

  case 258: /* matrix: "[" "end of line" "]"  */
                                                                {ast::exps_t* tmp = new ast::exps_t;(yyval.t_matrix_exp) = new ast::MatrixExp((yyloc), *tmp); print_rules("matrix", "LBRACK EOL RBRACK");}
    break;

  case 259: /* matrix: "[" "]"  */
                                                                {ast::exps_t* tmp = new ast::exps_t;(yyval.t_matrix_exp) = new ast::MatrixExp((yyloc), *tmp); print_rules("matrix", "LBRACK RBRACK");}
    break;

  case 260: /* matrixOrCellLines: matrixOrCellLines matrixOrCellLine  */
                                    {(yyvsp[-1].t_list_mline)->push_back((yyvsp[0].t_matrixline_exp));(yyval.t_list_mline) = (yyvsp[-1].t_list_mline);print_rules("matrixOrCellLines", "matrixOrCellLines matrixOrCellLine");}
    break;

  case 261: /* matrixOrCellLines: matrixOrCellLine  */
                                    {(yyval.t_list_mline) = new ast::exps_t;(yyval.t_list_mline)->push_back((yyvsp[0].t_matrixline_exp));print_rules("matrixOrCellLines", "matrixOrCellLine");}
    break;

  case 262: /* matrixOrCellLineBreak: ";"  */
                                { /* !! Do Nothing !! */ print_rules("matrixOrCellLineBreak", "SEMI");}
    break;

  case 263: /* matrixOrCellLineBreak: "end of line"  */
                                { /* !! Do Nothing !! */ print_rules("matrixOrCellLineBreak", "EOL");}
    break;

  case 264: /* matrixOrCellLineBreak: matrixOrCellLineBreak "end of line"  */
                                { /* !! Do Nothing !! */ print_rules("matrixOrCellLineBreak", "matrixOrCellLineBreak EOL");}
    break;

  case 265: /* matrixOrCellLineBreak: matrixOrCellLineBreak ";"  */
                                { /* !! Do Nothing !! */ print_rules("matrixOrCellLineBreak", "matrixOrCellLineBreak SEMI");}
    break;

  case 266: /* matrixOrCellLine: matrixOrCellColumns matrixOrCellLineBreak  */
                                                                        { (yyval.t_matrixline_exp) = new ast::MatrixLineExp((yyloc), *(yyvsp[-1].t_list_exp)); print_rules("matrixOrCellLine", "matrixOrCellColumns matrixOrCellLineBreak ");}
    break;

  case 267: /* matrixOrCellLine: matrixOrCellColumns matrixOrCellColumnsBreak matrixOrCellLineBreak  */
                                                                        { (yyval.t_matrixline_exp) = new ast::MatrixLineExp((yyloc), *(yyvsp[-2].t_list_exp)); print_rules("matrixOrCellLine", "matrixOrCellColumns matrixOrCellColumnsBreak matrixOrCellLineBreak");}
    break;

  case 268: /* matrixOrCellColumns: matrixOrCellColumns matrixOrCellColumnsBreak variable  */
                                                                            {(yyvsp[-2].t_list_exp)->push_back((yyvsp[0].t_exp));(yyval.t_list_exp) = (yyvsp[-2].t_list_exp);print_rules("matrixOrCellColumns", "matrixOrCellColumns matrixOrCellColumnsBreak variable");}
    break;

  case 269: /* matrixOrCellColumns: matrixOrCellColumns matrixOrCellColumnsBreak functionCall  */
                                                                            {(yyvsp[-2].t_list_exp)->push_back((yyvsp[0].t_call_exp));(yyval.t_list_exp) = (yyvsp[-2].t_list_exp);print_rules("matrixOrCellColumns", "matrixOrCellColumns matrixOrCellColumnsBreak functionCall");}
    break;

  case 270: /* matrixOrCellColumns: matrixOrCellColumns variable  */
                                                                            {(yyvsp[-1].t_list_exp)->push_back((yyvsp[0].t_exp));(yyval.t_list_exp) = (yyvsp[-1].t_list_exp);print_rules("matrixOrCellColumns", "matrixOrCellColumns variable");}
    break;

  case 271: /* matrixOrCellColumns: matrixOrCellColumns functionCall  */
                                                                            {(yyvsp[-1].t_list_exp)->push_back((yyvsp[0].t_call_exp));(yyval.t_list_exp) = (yyvsp[-1].t_list_exp);print_rules("matrixOrCellColumns", "matrixOrCellColumns functionCall");}
    break;

  case 272: /* matrixOrCellColumns: matrixOrCellColumns "line comment"  */
                                                                            {(yyvsp[-1].t_list_exp)->push_back(new ast::CommentExp((yylsp[0]), (yyvsp[0].comment)));(yyval.t_list_exp) = (yyvsp[-1].t_list_exp);print_rules("matrixOrCellColumns", "matrixOrCellColumns COMMENT");}
    break;

  case 273: /* matrixOrCellColumns: matrixOrCellColumns matrixOrCellColumnsBreak "line comment"  */
                                                                            {(yyvsp[-2].t_list_exp)->push_back(new ast::CommentExp((yylsp[0]), (yyvsp[0].comment)));(yyval.t_list_exp) = (yyvsp[-2].t_list_exp);print_rules("matrixOrCellColumns", "matrixOrCellColumns matrixOrCellColumnsBreak COMMENT");}
    break;

  case 274: /* matrixOrCellColumns: variable  */
                                                                            {(yyval.t_list_exp) = new ast::exps_t;(yyval.t_list_exp)->push_back((yyvsp[0].t_exp));print_rules("matrixOrCellColumns", "variable");}
    break;

  case 275: /* matrixOrCellColumns: functionCall  */
                                                                            {(yyval.t_list_exp) = new ast::exps_t;(yyval.t_list_exp)->push_back((yyvsp[0].t_call_exp));print_rules("matrixOrCellColumns", "functionCall");}
    break;

  case 276: /* matrixOrCellColumns: "line comment"  */
                                                                            {(yyval.t_list_exp) = new ast::exps_t;(yyval.t_list_exp)->push_back(new ast::CommentExp((yyloc), (yyvsp[0].comment)));print_rules("matrixOrCellColumns", "COMMENT");}
    break;

  case 277: /* matrixOrCellColumnsBreak: matrixOrCellColumnsBreak ","  */
                                { /* !! Do Nothing !! */ print_rules("matrixOrCellColumnsBreak", "matrixOrCellColumnsBreak COMMA");}
    break;

  case 278: /* matrixOrCellColumnsBreak: ","  */
                                { /* !! Do Nothing !! */ print_rules("matrixOrCellColumnsBreak", "COMMA");}
    break;

  case 279: /* variableDeclaration: assignable "=" variable  */
                                                        { (yyval.t_assign_exp) = new ast::AssignExp((yyloc), *(yyvsp[-2].t_exp), *(yyvsp[0].t_exp)); print_rules("variableDeclaration", "assignable ASSIGN variable");}
    break;

  case 280: /* variableDeclaration: assignable "=" functionCall  */
                                                        { (yyval.t_assign_exp) = new ast::AssignExp((yyloc), *(yyvsp[-2].t_exp), *(yyvsp[0].t_call_exp)); print_rules("variableDeclaration", "assignable ASSIGN functionCall");}
    break;

  case 281: /* variableDeclaration: functionCall "=" variable  */
                                                        { (yyval.t_assign_exp) = new ast::AssignExp((yyloc), *(yyvsp[-2].t_call_exp), *(yyvsp[0].t_exp)); print_rules("variableDeclaration", "functionCall ASSIGN variable");}
    break;

  case 282: /* variableDeclaration: functionCall "=" functionCall  */
                                                        { (yyval.t_assign_exp) = new ast::AssignExp((yyloc), *(yyvsp[-2].t_call_exp), *(yyvsp[0].t_call_exp)); print_rules("variableDeclaration", "functionCall ASSIGN functionCall");}
    break;

  case 283: /* variableDeclaration: assignable "=" ":"  */
                                                        { (yyval.t_assign_exp) = new ast::AssignExp((yyloc), *(yyvsp[-2].t_exp), *new ast::ColonVar((yylsp[0]))); print_rules("variableDeclaration", "assignable ASSIGN COLON");}
    break;

  case 284: /* variableDeclaration: functionCall "=" ":"  */
                                                        { (yyval.t_assign_exp) = new ast::AssignExp((yyloc), *(yyvsp[-2].t_call_exp), *new ast::ColonVar((yylsp[0]))); print_rules("variableDeclaration", "functionCall ASSIGN COLON");}
    break;

  case 285: /* variableDeclaration: assignable "=" returnControl  */
                                                        { (yyval.t_assign_exp) = new ast::AssignExp((yyloc), *(yyvsp[-2].t_exp), *(yyvsp[0].t_return_exp)); print_rules("variableDeclaration", "assignable ASSIGN returnControl");}
    break;

  case 286: /* variableDeclaration: functionCall "=" returnControl  */
                                                        { (yyval.t_assign_exp) = new ast::AssignExp((yyloc), *(yyvsp[-2].t_call_exp), *(yyvsp[0].t_return_exp)); print_rules("variableDeclaration", "functionCall ASSIGN returnControl");}
    break;

  case 287: /* assignable: variable "." "identifier"  */
                                                { (yyval.t_exp) = new ast::FieldExp((yyloc), *(yyvsp[-2].t_exp), *new ast::SimpleVar((yyloc), symbol::Symbol(*(yyvsp[0].str)))); delete (yyvsp[0].str);print_rules("assignable", "variable DOT ID");}
    break;

  case 288: /* assignable: variable "." keywords  */
                                                { (yyval.t_exp) = new ast::FieldExp((yyloc), *(yyvsp[-2].t_exp), *(yyvsp[0].t_simple_var)); print_rules("assignable", "variable DOT keywords");}
    break;

  case 289: /* assignable: variable "." functionCall  */
                                                { (yyvsp[0].t_call_exp)->setName(new ast::FieldExp((yyloc), *(yyvsp[-2].t_exp), (yyvsp[0].t_call_exp)->getName()));(yyvsp[0].t_call_exp)->setLocation((yyloc));(yyval.t_exp) = (yyvsp[0].t_call_exp);print_rules("assignable", "variable DOT functionCall");}
    break;

  case 290: /* assignable: functionCall "." "identifier"  */
                                                { (yyval.t_exp) = new ast::FieldExp((yyloc), *(yyvsp[-2].t_call_exp), *new ast::SimpleVar((yyloc), symbol::Symbol(*(yyvsp[0].str)))); delete (yyvsp[0].str); print_rules("assignable", "functionCall DOT ID");}
    break;

  case 291: /* assignable: functionCall "." keywords  */
                                                { (yyval.t_exp) = new ast::FieldExp((yyloc), *(yyvsp[-2].t_call_exp), *(yyvsp[0].t_simple_var)); print_rules("assignable", "functionCall DOT keywords");}
    break;

  case 292: /* assignable: "identifier"  */
                                                { (yyval.t_exp) = new ast::SimpleVar((yyloc), symbol::Symbol(*(yyvsp[0].str))); delete (yyvsp[0].str);print_rules("assignable", "ID");}
    break;

  case 293: /* assignable: multipleResults  */
                                                { (yyval.t_exp) = (yyvsp[0].t_assignlist_exp); print_rules("assignable", "multipleResults");}
    break;

  case 294: /* assignable: variable "(" functionArgs ")"  */
                                                { (yyval.t_exp) = new ast::CallExp((yyloc), *(yyvsp[-3].t_exp), *(yyvsp[-1].t_list_exp)); print_rules("assignable", "ariable LPAREN functionArgs RPAREN");}
    break;

  case 295: /* assignable: functionCall "(" functionArgs ")"  */
                                                { (yyval.t_exp) = new ast::CallExp((yyloc), *(yyvsp[-3].t_call_exp), *(yyvsp[-1].t_list_exp)); print_rules("assignable", "functionCall LPAREN functionArgs RPAREN");}
    break;

  case 296: /* multipleResults: "[" matrixOrCellColumns "]"  */
                                    { (yyval.t_assignlist_exp) = new ast::AssignListExp((yyloc), *(yyvsp[-1].t_list_exp)); print_rules("multipleResults", "LBRACK matrixOrCellColumns RBRACK");}
    break;

  case 297: /* argumentsControl: "arguments" "end of line" argumentsDeclarations "end"  */
                                                  { (yyval.t_arguments_exp) = (yyvsp[-1].t_arguments_exp); print_rules("argumentsControl", "ARGUMENTS EOL argumentsDeclarations END");}
    break;

  case 298: /* argumentsControl: "arguments" "end of line" "end"  */
                                  {
    print_rules("argumentsControl", "ARGUMENTS EOL argumentsDeclarations END");
    ast::exps_t* tmp = new ast::exps_t;
    #ifdef BUILD_DEBUG_AST
    tmp->push_back(new ast::CommentExp((yyloc), new std::wstring(L"Empty arguments")));
    #endif
    (yyval.t_arguments_exp) = new ast::ArgumentsExp((yyloc), *tmp);
}
    break;

  case 299: /* argumentsDeclarations: argumentsDeclarations argumentDeclaration lineEnd  */
                                                        { 
        (yyval.t_arguments_exp)->getExps().push_back((yyvsp[-1].t_argument_dec));
        (yyval.t_arguments_exp) = (yyvsp[-2].t_arguments_exp);
        print_rules("argumentsDeclarations", "argumentsDeclarations EOL argumentDeclaration EOL");
    }
    break;

  case 300: /* argumentsDeclarations: argumentsDeclarations "line comment" "end of line"  */
                                                        { 
        (yyval.t_arguments_exp)->getExps().push_back(new ast::CommentExp((yylsp[-1]), (yyvsp[-1].comment)));
        (yyval.t_arguments_exp) = (yyvsp[-2].t_arguments_exp);
        print_rules("argumentsDeclarations", "argumentsDeclarations EOL argumentDeclaration EOL");
    }
    break;

  case 301: /* argumentsDeclarations: argumentDeclaration lineEnd  */
                                                        { 
        ast::exps_t* tmp = new ast::exps_t;
        tmp->push_back((yyvsp[-1].t_argument_dec));
        (yyval.t_arguments_exp) = new ast::ArgumentsExp((yyloc), *tmp); 
        print_rules("argumentsDeclarations", "argumentDeclaration EOL");
    }
    break;

  case 302: /* argumentsDeclarations: "line comment" "end of line"  */
                                                        { 
        ast::exps_t* tmp = new ast::exps_t;
        tmp->push_back(new ast::CommentExp((yylsp[-1]), (yyvsp[-1].comment)));
        (yyval.t_arguments_exp) = new ast::ArgumentsExp((yyloc), *tmp); 
    }
    break;

  case 303: /* argumentDeclaration: argumentName argumentDimension argumentValidators argumentDefaultValue  */
                                                                                 { 
    (yyval.t_argument_dec) = new ast::ArgumentDec((yyloc),
                                *(yyvsp[-3].t_exp),
                                *(yyvsp[-2].t_exp),
                                *new ast::NilExp((yyloc)),
                                *(yyvsp[-1].t_exp),
                                *(yyvsp[0].t_exp));
                                print_rules("argumentDeclaration", "ID LPAREN RPAREN ID");
}
    break;

  case 304: /* argumentDeclaration: argumentName argumentDimension "identifier" argumentValidators argumentDefaultValue  */
                                                                                  { 
    (yyval.t_argument_dec) = new ast::ArgumentDec((yyloc),
                                *(yyvsp[-4].t_exp),
                                *(yyvsp[-3].t_exp),
                                *new ast::SimpleVar((yylsp[-2]), symbol::Symbol(*(yyvsp[-2].str))),
                                *(yyvsp[-1].t_exp),
                                *(yyvsp[0].t_exp));
                                print_rules("argumentDeclaration", "ID LPAREN RPAREN ID");
}
    break;

  case 305: /* argumentName: "identifier"  */
            { (yyval.t_exp) = new ast::SimpleVar((yyloc), symbol::Symbol(*(yyvsp[0].str))); print_rules("argumentName", "ID");}
    break;

  case 306: /* argumentName: "identifier" "." "identifier"  */
            { (yyval.t_exp) = new ast::FieldExp((yyloc), *new ast::SimpleVar((yylsp[-2]), symbol::Symbol(*(yyvsp[-2].str))), *new ast::SimpleVar((yylsp[0]), symbol::Symbol(*(yyvsp[0].str)))); print_rules("argumentName", "ID DOT ID");}
    break;

  case 307: /* argumentDimension: "(" functionArgs ")"  */
                                        { (yyval.t_exp) = new ast::ArrayListVar((yyloc), *(yyvsp[-1].t_list_exp)); }
    break;

  case 308: /* argumentDimension: %empty  */
                                        { (yyval.t_exp) = new ast::NilExp((yyloc)); }
    break;

  case 309: /* argumentValidators: "{" functionArgs "}"  */
                                        { (yyval.t_exp) = new ast::ArrayListVar((yyloc), *(yyvsp[-1].t_list_exp)); }
    break;

  case 310: /* argumentValidators: %empty  */
                                        { (yyval.t_exp) = new ast::NilExp((yyloc)); }
    break;

  case 311: /* argumentDefaultValue: "=" variable  */
                                        { (yyval.t_exp) = (yyvsp[0].t_exp); }
    break;

  case 312: /* argumentDefaultValue: "=" functionCall  */
                                        { (yyval.t_exp) = (yyvsp[0].t_call_exp); }
    break;

  case 313: /* argumentDefaultValue: %empty  */
                                        { (yyval.t_exp) = new ast::NilExp((yyloc)); }
    break;

  case 314: /* ifControl: "if" condition then thenBody "end"  */
                                                        { (yyval.t_if_exp) = new ast::IfExp((yyloc), *(yyvsp[-3].t_exp), *(yyvsp[-1].t_seq_exp)); print_rules("ifControl", "IF condition then thenBody END");}
    break;

  case 315: /* ifControl: "if" condition then thenBody else elseBody "end"  */
                                                        {
    if ((yyvsp[-1].t_seq_exp) != NULL)
    {
        (yyval.t_if_exp) = new ast::IfExp((yyloc), *(yyvsp[-5].t_exp), *(yyvsp[-3].t_seq_exp), *(yyvsp[-1].t_seq_exp));
    }
    else
    {
       (yyval.t_if_exp) = new ast::IfExp((yyloc), *(yyvsp[-5].t_exp), *(yyvsp[-3].t_seq_exp));
    }
    print_rules("ifControl", "IF condition then thenBody else elseBody END");
    }
    break;

  case 316: /* ifControl: "if" condition then thenBody elseIfControl "end"  */
                                                        { (yyval.t_if_exp) = new ast::IfExp((yyloc), *(yyvsp[-4].t_exp), *(yyvsp[-2].t_seq_exp), *(yyvsp[-1].t_seq_exp)); print_rules("ifControl", "IF condition then thenBody elseIfControl END");}
    break;

  case 317: /* thenBody: expressions  */
                {
            print_rules("thenBody", "expressions");
            (yyvsp[0].t_seq_exp)->getLocation().last_line = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_line;
            (yyvsp[0].t_seq_exp)->getLocation().last_column = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_column;
            (yyval.t_seq_exp) = (yyvsp[0].t_seq_exp);
                }
    break;

  case 318: /* thenBody: %empty  */
                {
    print_rules("thenBody", "Epsilon");
    ast::exps_t* tmp = new ast::exps_t;
    #ifdef BUILD_DEBUG_AST
    tmp->push_back(new ast::CommentExp((yyloc), new std::wstring(L"Empty then body")));
    #endif
    (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *tmp);
                }
    break;

  case 319: /* elseBody: expressions  */
                    {
                        print_rules("elseBody", "expressions");
                        (yyvsp[0].t_seq_exp)->getLocation().last_line = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_line;
                        (yyvsp[0].t_seq_exp)->getLocation().last_column = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_column;
                        (yyval.t_seq_exp) = (yyvsp[0].t_seq_exp);
                    }
    break;

  case 320: /* elseBody: %empty  */
                    {
                        #ifdef BUILD_DEBUG_AST
                            ast::exps_t* tmp = new ast::exps_t;
                            tmp->push_back(new ast::CommentExp((yyloc), new std::wstring(L"Empty else body")));
                            (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *tmp);
                        #else
                            (yyval.t_seq_exp) = NULL;
                        #endif
                        print_rules("elseBody", "Epsilon");
                    }
    break;

  case 321: /* ifConditionBreak: ";"  */
                { /* !! Do Nothing !! */ print_rules("ifConditionBreak", "SEMI");}
    break;

  case 322: /* ifConditionBreak: ";" "end of line"  */
                { /* !! Do Nothing !! */ print_rules("ifConditionBreak", "SEMI EOL");}
    break;

  case 323: /* ifConditionBreak: ","  */
                { /* !! Do Nothing !! */ print_rules("ifConditionBreak", "COMMA");}
    break;

  case 324: /* ifConditionBreak: "," "end of line"  */
                { /* !! Do Nothing !! */ print_rules("ifConditionBreak", "COMMA EOL");}
    break;

  case 325: /* ifConditionBreak: "end of line"  */
                { /* !! Do Nothing !! */ print_rules("ifConditionBreak", "EOL");}
    break;

  case 326: /* then: "then"  */
                                { /* !! Do Nothing !! */ print_rules("then", "THEN");}
    break;

  case 327: /* then: ifConditionBreak "then"  */
                                { /* !! Do Nothing !! */ print_rules("then", "ifConditionBreak THEN");}
    break;

  case 328: /* then: ifConditionBreak "then" "end of line"  */
                                { /* !! Do Nothing !! */ print_rules("then", "ifConditionBreak THEN EOL");}
    break;

  case 329: /* then: "then" ifConditionBreak  */
                                { /* !! Do Nothing !! */ print_rules("then", "THEN ifConditionBreak");}
    break;

  case 330: /* then: ifConditionBreak  */
                                { /* !! Do Nothing !! */ print_rules("then", "ifConditionBreak");}
    break;

  case 331: /* then: %empty  */
                                { /* !! Do Nothing !! */ print_rules("then", "Epsilon");}
    break;

  case 332: /* else: "else"  */
                    { /* !! Do Nothing !! */ print_rules("else", "ELSE");}
    break;

  case 333: /* else: "else" ","  */
                    { /* !! Do Nothing !! */ print_rules("else", "ELSE COMMA");}
    break;

  case 334: /* else: "else" ";"  */
                    { /* !! Do Nothing !! */ print_rules("else", "ELSE SEMI");}
    break;

  case 335: /* else: "else" "end of line"  */
                    { /* !! Do Nothing !! */ print_rules("else", "ELSE EOL");}
    break;

  case 336: /* else: "else" "," "end of line"  */
                    { /* !! Do Nothing !! */ print_rules("else", "ELSE COMMA EOL");}
    break;

  case 337: /* else: "else" ";" "end of line"  */
                    { /* !! Do Nothing !! */ print_rules("else", "ELSE SEMI EOL");}
    break;

  case 338: /* elseIfControl: "elseif" condition then thenBody  */
                                    {
                                        print_rules("elseIfControl", "ELSEIF condition then thenBody");
                                        ast::exps_t* tmp = new ast::exps_t;
                                        tmp->push_back(new ast::IfExp((yyloc), *(yyvsp[-2].t_exp), *(yyvsp[0].t_seq_exp)));
                                        (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *tmp);
                                    }
    break;

  case 339: /* elseIfControl: "elseif" condition then thenBody else elseBody  */
                                                              {
                                        print_rules("elseIfControl", "ELSEIF condition then thenBody else elseBody");
                                        ast::exps_t* tmp = new ast::exps_t;
                                        if( (yyvsp[0].t_seq_exp) == NULL)
                                        {
                                            tmp->push_back(new ast::IfExp((yyloc), *(yyvsp[-4].t_exp), *(yyvsp[-2].t_seq_exp)));
                                        }
                                        else
                                        {
                                            tmp->push_back(new ast::IfExp((yyloc), *(yyvsp[-4].t_exp), *(yyvsp[-2].t_seq_exp), *(yyvsp[0].t_seq_exp)));
                                        }
                                        (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *tmp);

                                    }
    break;

  case 340: /* elseIfControl: "elseif" condition then thenBody elseIfControl  */
                                                              {
                                        print_rules("elseIfControl", "ELSEIF condition then thenBody elseIfControl");
                                        ast::exps_t* tmp = new ast::exps_t;
                                        tmp->push_back(new ast::IfExp((yyloc), *(yyvsp[-3].t_exp), *(yyvsp[-1].t_seq_exp), *(yyvsp[0].t_seq_exp)));
                                        (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *tmp);
                                    }
    break;

  case 341: /* selectControl: select selectable selectConditionBreak casesControl "end"  */
                                                                                { (yyval.t_select_exp) = new ast::SelectExp((yyloc), *(yyvsp[-3].t_exp), *(yyvsp[-1].t_list_case)); print_rules("selectControl", "select selectable selectConditionBreak casesControl END");}
    break;

  case 342: /* selectControl: select selectable selectConditionBreak casesControl defaultCase elseBody "end"  */
                                                                                {
                                        if((yyvsp[-1].t_seq_exp) == NULL)
                                        {
                                            (yyval.t_select_exp) = new ast::SelectExp((yyloc), *(yyvsp[-5].t_exp), *(yyvsp[-3].t_list_case));
                                        }
                                        else
                                        {
                                            (yyval.t_select_exp) = new ast::SelectExp((yyloc), *(yyvsp[-5].t_exp), *(yyvsp[-3].t_list_case), *(yyvsp[-1].t_seq_exp));
                                        }
                                        print_rules("selectControl", "select selectable selectConditionBreak casesControl defaultCase elseBody END");
                                    }
    break;

  case 343: /* selectControl: select selectable "line comment" selectConditionBreak casesControl "end"  */
                                                                                { (yyval.t_select_exp) = new ast::SelectExp((yyloc), *(yyvsp[-4].t_exp), *(yyvsp[-1].t_list_case)); delete (yyvsp[-3].comment);print_rules("selectControl", "select selectable COMMENT selectConditionBreak casesControl END");}
    break;

  case 344: /* selectControl: select selectable "line comment" selectConditionBreak casesControl defaultCase elseBody "end"  */
                                                                                          {
                                        if((yyvsp[-1].t_seq_exp) == NULL)
                                        {
                                            (yyval.t_select_exp) = new ast::SelectExp((yyloc), *(yyvsp[-6].t_exp), *(yyvsp[-3].t_list_case));
                                        }
                                        else
                                        {
                                            (yyval.t_select_exp) = new ast::SelectExp((yyloc), *(yyvsp[-6].t_exp), *(yyvsp[-3].t_list_case), *(yyvsp[-1].t_seq_exp));
                                        }
                                        delete (yyvsp[-5].comment);
                                        print_rules("selectControl", "select selectable COMMENT selectConditionBreak casesControl defaultCase elseBody END");
                                    }
    break;

  case 345: /* select: "select"  */
            { /* !! Do Nothing !! */ print_rules("select", "SELECT");}
    break;

  case 346: /* select: "switch"  */
            { /* !! Do Nothing !! */ print_rules("select", "SWITCH");}
    break;

  case 347: /* defaultCase: else  */
                        { /* !! Do Nothing !! */ print_rules("defaultCase", "else");}
    break;

  case 348: /* defaultCase: "otherwise"  */
                        { /* !! Do Nothing !! */ print_rules("defaultCase", "OTHERWISE");}
    break;

  case 349: /* defaultCase: "otherwise" ","  */
                        { /* !! Do Nothing !! */ print_rules("defaultCase", "OTHERWISE COMMA");}
    break;

  case 350: /* defaultCase: "otherwise" ";"  */
                        { /* !! Do Nothing !! */ print_rules("defaultCase", "OTHERWISE SEMI");}
    break;

  case 351: /* defaultCase: "otherwise" "end of line"  */
                        { /* !! Do Nothing !! */ print_rules("defaultCase", "OTHERWISE EOL");}
    break;

  case 352: /* defaultCase: "otherwise" "," "end of line"  */
                        { /* !! Do Nothing !! */ print_rules("defaultCase", "OTHERWISE COMMA EOL");}
    break;

  case 353: /* defaultCase: "otherwise" ";" "end of line"  */
                        { /* !! Do Nothing !! */ print_rules("defaultCase", "OTHERWISE SEMI EOL");}
    break;

  case 354: /* selectable: variable  */
                { (yyval.t_exp) = (yyvsp[0].t_exp); print_rules("selectable", "variable");}
    break;

  case 355: /* selectable: functionCall  */
                { (yyval.t_exp) = (yyvsp[0].t_call_exp); print_rules("selectable", "functionCall");}
    break;

  case 356: /* selectConditionBreak: "end of line"  */
                { /* !! Do Nothing !! */ print_rules("selectConditionBreak", "EOL");}
    break;

  case 357: /* selectConditionBreak: "," "end of line"  */
                { /* !! Do Nothing !! */ print_rules("selectConditionBreak", "COMMA EOL");}
    break;

  case 358: /* selectConditionBreak: ";" "end of line"  */
                { /* !! Do Nothing !! */ print_rules("selectConditionBreak", "SEMI EOL");}
    break;

  case 359: /* selectConditionBreak: ","  */
                { /* !! Do Nothing !! */ print_rules("selectConditionBreak", "COMMA");}
    break;

  case 360: /* selectConditionBreak: ";"  */
                { /* !! Do Nothing !! */ print_rules("selectConditionBreak", "SEMI");}
    break;

  case 361: /* casesControl: "case" variable caseControlBreak caseBody  */
                                                            {(yyval.t_list_case) = new ast::exps_t;(yyval.t_list_case)->push_back(new ast::CaseExp((yyloc), *(yyvsp[-2].t_exp), *(yyvsp[0].t_seq_exp)));print_rules("casesControl", "CASE variable caseControlBreak caseBody");}
    break;

  case 362: /* casesControl: "case" functionCall caseControlBreak caseBody  */
                                                            {(yyval.t_list_case) = new ast::exps_t;(yyval.t_list_case)->push_back(new ast::CaseExp((yyloc), *(yyvsp[-2].t_call_exp), *(yyvsp[0].t_seq_exp)));print_rules("casesControl", "CASE functionCall caseControlBreak caseBody");}
    break;

  case 363: /* casesControl: comments "case" variable caseControlBreak caseBody  */
                                                            {(yyval.t_list_case) = new ast::exps_t;(yyval.t_list_case)->push_back(new ast::CaseExp((yyloc), *(yyvsp[-2].t_exp), *(yyvsp[0].t_seq_exp)));print_rules("casesControl", "comments CASE variable caseControlBreak caseBody");}
    break;

  case 364: /* casesControl: comments "case" functionCall caseControlBreak caseBody  */
                                                            {(yyval.t_list_case) = new ast::exps_t;(yyval.t_list_case)->push_back(new ast::CaseExp((yyloc), *(yyvsp[-2].t_call_exp), *(yyvsp[0].t_seq_exp)));print_rules("casesControl", "comments CASE functionCall caseControlBreak caseBody");}
    break;

  case 365: /* casesControl: casesControl "case" variable caseControlBreak caseBody  */
                                                            {(yyvsp[-4].t_list_case)->push_back(new ast::CaseExp((yyloc), *(yyvsp[-2].t_exp), *(yyvsp[0].t_seq_exp)));(yyval.t_list_case) = (yyvsp[-4].t_list_case);print_rules("casesControl", "casesControl CASE variable caseControlBreak caseBody");}
    break;

  case 366: /* casesControl: casesControl "case" functionCall caseControlBreak caseBody  */
                                                            {(yyvsp[-4].t_list_case)->push_back(new ast::CaseExp((yyloc), *(yyvsp[-2].t_call_exp), *(yyvsp[0].t_seq_exp)));(yyval.t_list_case) = (yyvsp[-4].t_list_case);print_rules("casesControl", "casesControl CASE functionCall caseControlBreak caseBody");}
    break;

  case 367: /* caseBody: expressions  */
                {
                    print_rules("caseBody", "expressions");
                    (yyvsp[0].t_seq_exp)->getLocation().last_line = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_line;
                    (yyvsp[0].t_seq_exp)->getLocation().last_column = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_column;
                    (yyval.t_seq_exp) = (yyvsp[0].t_seq_exp);
                }
    break;

  case 368: /* caseBody: %empty  */
                {
                    print_rules("caseBody", "Epsilon");
                    ast::exps_t* tmp = new ast::exps_t;
                    #ifdef BUILD_DEBUG_AST
                        tmp->push_back(new ast::CommentExp((yyloc), new std::wstring(L"Empty case body")));
                    #endif
                    (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *tmp);
                }
    break;

  case 369: /* caseControlBreak: "then"  */
                                    { /* !! Do Nothing !! */ print_rules("caseControlBreak", "THEN");}
    break;

  case 370: /* caseControlBreak: ","  */
                                    { /* !! Do Nothing !! */ print_rules("caseControlBreak", "COMMA");}
    break;

  case 371: /* caseControlBreak: ";"  */
                                    { /* !! Do Nothing !! */ print_rules("caseControlBreak", "SEMI");}
    break;

  case 372: /* caseControlBreak: "end of line"  */
                                    { /* !! Do Nothing !! */ print_rules("caseControlBreak", "EOL");}
    break;

  case 373: /* caseControlBreak: "then" "end of line"  */
                                    { /* !! Do Nothing !! */ print_rules("caseControlBreak", "THEN EOL");}
    break;

  case 374: /* caseControlBreak: "," "end of line"  */
                                    { /* !! Do Nothing !! */ print_rules("caseControlBreak", "COMMA EOL");}
    break;

  case 375: /* caseControlBreak: ";" "end of line"  */
                                    { /* !! Do Nothing !! */ print_rules("caseControlBreak", "SEMI EOL");}
    break;

  case 376: /* caseControlBreak: "then" ","  */
                                    { /* !! Do Nothing !! */ print_rules("caseControlBreak", "THEN COMMA");}
    break;

  case 377: /* caseControlBreak: "then" "," "end of line"  */
                                    { /* !! Do Nothing !! */ print_rules("caseControlBreak", "THEN COMMA EOL");}
    break;

  case 378: /* caseControlBreak: "then" ";"  */
                                    { /* !! Do Nothing !! */ print_rules("caseControlBreak", "THEN SEMI");}
    break;

  case 379: /* caseControlBreak: "then" ";" "end of line"  */
                                    { /* !! Do Nothing !! */ print_rules("caseControlBreak", "THEN SEMI EOL");}
    break;

  case 380: /* caseControlBreak: %empty  */
                                    { /* !! Do Nothing !! */ print_rules("caseControlBreak", "Epsilon");}
    break;

  case 381: /* forControl: "for" "identifier" "=" forIterator forConditionBreak forBody "end"  */
                                                                        { (yyval.t_for_exp) = new ast::ForExp((yyloc), *new ast::VarDec((yylsp[-4]), symbol::Symbol(*(yyvsp[-5].str)), *(yyvsp[-3].t_exp)), *(yyvsp[-1].t_seq_exp)); delete (yyvsp[-5].str);print_rules("forControl", "FOR ID ASSIGN forIterator forConditionBreak forBody END    ");}
    break;

  case 382: /* forControl: "for" "(" "identifier" "=" forIterator ")" forConditionBreak forBody "end"  */
                                                                        { (yyval.t_for_exp) = new ast::ForExp((yyloc), *new ast::VarDec((yylsp[-5]), symbol::Symbol(*(yyvsp[-6].str)), *(yyvsp[-4].t_exp)), *(yyvsp[-1].t_seq_exp)); delete (yyvsp[-6].str);print_rules("forControl", "FOR LPAREN ID ASSIGN forIterator RPAREN forConditionBreak forBody END");}
    break;

  case 383: /* forIterator: functionCall  */
                                { (yyval.t_exp) = (yyvsp[0].t_call_exp); print_rules("forIterator", "functionCall");}
    break;

  case 384: /* forIterator: variable  */
                                { (yyval.t_exp) = (yyvsp[0].t_exp); print_rules("forIterator", "variable");}
    break;

  case 385: /* forConditionBreak: "end of line"  */
                    { /* !! Do Nothing !! */ print_rules("forConditionBreak", "EOL");}
    break;

  case 386: /* forConditionBreak: ";"  */
                    { /* !! Do Nothing !! */ print_rules("forConditionBreak", "SEMI");}
    break;

  case 387: /* forConditionBreak: ";" "end of line"  */
                    { /* !! Do Nothing !! */ print_rules("forConditionBreak", "SEMI EOL");}
    break;

  case 388: /* forConditionBreak: ","  */
                    { /* !! Do Nothing !! */ print_rules("forConditionBreak", "COMMA");}
    break;

  case 389: /* forConditionBreak: "," "end of line"  */
                    { /* !! Do Nothing !! */ print_rules("forConditionBreak", "COMMA EOL");}
    break;

  case 390: /* forConditionBreak: "do"  */
                    { /* !! Do Nothing !! */ print_rules("forConditionBreak", "DO");}
    break;

  case 391: /* forConditionBreak: "do" "end of line"  */
                    { /* !! Do Nothing !! */ print_rules("forConditionBreak", "DO EOL");}
    break;

  case 392: /* forConditionBreak: %empty  */
                    { /* !! Do Nothing !! */ print_rules("forConditionBreak", "Epsilon");}
    break;

  case 393: /* forBody: expressions  */
                {
                    print_rules("forBody", "expressions");
                    (yyvsp[0].t_seq_exp)->getLocation().last_line = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_line;
                    (yyvsp[0].t_seq_exp)->getLocation().last_column = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_column;
                    (yyval.t_seq_exp) = (yyvsp[0].t_seq_exp);
                }
    break;

  case 394: /* forBody: %empty  */
                {
                    print_rules("forBody", "Epsilon");
                    ast::exps_t* tmp = new ast::exps_t;
                    #ifdef BUILD_DEBUG_AST
                        tmp->push_back(new ast::CommentExp((yyloc), new std::wstring(L"Empty for body")));
                    #endif
                    (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *tmp);
                }
    break;

  case 395: /* whileControl: "while" condition whileConditionBreak whileBody "end"  */
                                                    { (yyval.t_while_exp) = new ast::WhileExp((yyloc), *(yyvsp[-3].t_exp), *(yyvsp[-1].t_seq_exp)); print_rules("whileControl", "WHILE condition whileConditionBreak whileBody END");}
    break;

  case 396: /* whileBody: expressions  */
                    {
                        print_rules("whileBody", "expressions");
                        (yyvsp[0].t_seq_exp)->getLocation().last_line = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_line;
                        (yyvsp[0].t_seq_exp)->getLocation().last_column = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_column;
                        (yyval.t_seq_exp) = (yyvsp[0].t_seq_exp);
                    }
    break;

  case 397: /* whileBody: %empty  */
                    {
                        print_rules("whileBody", "Epsilon");
                        ast::exps_t* tmp = new ast::exps_t;
                        #ifdef BUILD_DEBUG_AST
                            tmp->push_back(new ast::CommentExp((yyloc), new std::wstring(L"Empty while body")));
                        #endif
                        (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *tmp);
                    }
    break;

  case 398: /* whileConditionBreak: ","  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "COMMA");}
    break;

  case 399: /* whileConditionBreak: ";"  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "SEMI");}
    break;

  case 400: /* whileConditionBreak: "do"  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "DO");}
    break;

  case 401: /* whileConditionBreak: "do" ","  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "DO COMMA");}
    break;

  case 402: /* whileConditionBreak: "do" ";"  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "DO SEMI");}
    break;

  case 403: /* whileConditionBreak: "then"  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "THEN");}
    break;

  case 404: /* whileConditionBreak: "then" ","  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "THEN COMMA");}
    break;

  case 405: /* whileConditionBreak: "then" ";"  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "THEN SEMI");}
    break;

  case 406: /* whileConditionBreak: "line comment" "end of line"  */
                        { delete (yyvsp[-1].comment); print_rules("whileConditionBreak", "COMMENT EOL");}
    break;

  case 407: /* whileConditionBreak: "end of line"  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "EOL");}
    break;

  case 408: /* whileConditionBreak: "," "end of line"  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "COMMA EOL");}
    break;

  case 409: /* whileConditionBreak: ";" "end of line"  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "SEMI EOL");}
    break;

  case 410: /* whileConditionBreak: "do" "end of line"  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "SEMI EOL");}
    break;

  case 411: /* whileConditionBreak: "do" "," "end of line"  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "DO COMMA EOL");}
    break;

  case 412: /* whileConditionBreak: "do" ";" "end of line"  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "DO SEMI EOL");}
    break;

  case 413: /* whileConditionBreak: "then" "end of line"  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "THEN EOL");}
    break;

  case 414: /* whileConditionBreak: "then" "," "end of line"  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "THEN COMMA EOL");}
    break;

  case 415: /* whileConditionBreak: "then" ";" "end of line"  */
                        { /* !! Do Nothing !! */ print_rules("whileConditionBreak", "THEN SEMI EOL");}
    break;

  case 416: /* tryControl: "try" catchBody "catch" catchBody "end"  */
                                    { (yyval.t_try_exp) =new ast::TryCatchExp((yyloc), *(yyvsp[-3].t_seq_exp), *(yyvsp[-1].t_seq_exp)); print_rules("tryControl", "TRY catchBody CATCH catchBody END");}
    break;

  case 417: /* tryControl: "try" catchBody "end"  */
                                    {
                                        print_rules("tryControl", "TRY catchBody END");
                                        ast::exps_t* tmp = new ast::exps_t;
                                        #ifdef BUILD_DEBUG_AST
                                            tmp->push_back(new ast::CommentExp((yyloc), new std::wstring(L"Empty catch body")));
                                        #endif
                                        (yyval.t_try_exp) = new ast::TryCatchExp((yyloc), *(yyvsp[-1].t_seq_exp), *new ast::SeqExp((yyloc), *tmp));
                                    }
    break;

  case 418: /* catchBody: expressions  */
                    {
                        print_rules("catchBody", "expressions");
                        (yyvsp[0].t_seq_exp)->getLocation().last_line = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_line;
                        (yyvsp[0].t_seq_exp)->getLocation().last_column = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_column;
                        (yyval.t_seq_exp) = (yyvsp[0].t_seq_exp);
                    }
    break;

  case 419: /* catchBody: "end of line" expressions  */
                    {
                        print_rules("catchBody", "EOL expressions");
                        (yyvsp[0].t_seq_exp)->getLocation().last_line = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_line;
                        (yyvsp[0].t_seq_exp)->getLocation().last_column = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_column;
                        (yyval.t_seq_exp) = (yyvsp[0].t_seq_exp);
                    }
    break;

  case 420: /* catchBody: ";" expressions  */
                    {
                        print_rules("catchBody", "SEMI expressions");
                        (yyvsp[0].t_seq_exp)->getLocation().last_line = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_line;
                        (yyvsp[0].t_seq_exp)->getLocation().last_column = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_column;
                        (yyval.t_seq_exp) = (yyvsp[0].t_seq_exp);
                    }
    break;

  case 421: /* catchBody: "," expressions  */
                    {
                        print_rules("catchBody", "COMMA expressions");
                        (yyvsp[0].t_seq_exp)->getLocation().last_line = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_line;
                        (yyvsp[0].t_seq_exp)->getLocation().last_column = (yyvsp[0].t_seq_exp)->getExps().back()->getLocation().last_column;
                        (yyval.t_seq_exp) = (yyvsp[0].t_seq_exp);
                    }
    break;

  case 422: /* catchBody: "end of line"  */
                    {
                        print_rules("catchBody", "EOL");
                        ast::exps_t* tmp = new ast::exps_t;
                        #ifdef BUILD_DEBUG_AST
                            tmp->push_back(new ast::CommentExp((yyloc), new std::wstring(L"Empty catch body")));
                        #endif
                        (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *tmp);
                    }
    break;

  case 423: /* catchBody: %empty  */
                    {
                        print_rules("catchBody", "Epsilon");
                        ast::exps_t* tmp = new ast::exps_t;
                        #ifdef BUILD_DEBUG_AST
                            tmp->push_back(new ast::CommentExp((yyloc), new std::wstring(L"Empty catch body")));
                        #endif
                        (yyval.t_seq_exp) = new ast::SeqExp((yyloc), *tmp);
                    }
    break;

  case 424: /* returnControl: "return"  */
                        { (yyval.t_return_exp) = new ast::ReturnExp((yyloc)); print_rules("returnControl", "RETURN");}
    break;

  case 425: /* returnControl: "return" variable  */
                        { (yyval.t_return_exp) = new ast::ReturnExp((yyloc), (yyvsp[0].t_exp)); print_rules("returnControl", "RETURN variable");}
    break;

  case 426: /* returnControl: "return" functionCall  */
                        { (yyval.t_return_exp) = new ast::ReturnExp((yyloc), (yyvsp[0].t_call_exp)); print_rules("returnControl", "RETURN functionCall");}
    break;

  case 427: /* comments: "line comment" "end of line"  */
                        { delete (yyvsp[-1].comment); print_rules("comments", "COMMENT EOL");}
    break;

  case 428: /* comments: comments "line comment" "end of line"  */
                        { delete (yyvsp[-1].comment); print_rules("comments", "comments COMMENT EOL");}
    break;

  case 429: /* lineEnd: "end of line"  */
                { print_rules("lineEnd", "EOL");}
    break;

  case 430: /* lineEnd: "line comment" "end of line"  */
                { delete (yyvsp[-1].comment); print_rules("lineEnd", "COMMENT EOL");}
    break;

  case 431: /* keywords: "if"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"if"));           print_rules("keywords", "IF");}
    break;

  case 432: /* keywords: "then"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"then"));         print_rules("keywords", "THEN");}
    break;

  case 433: /* keywords: "else"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"else"));         print_rules("keywords", "ELSE");}
    break;

  case 434: /* keywords: "elseif"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"elseif"));       print_rules("keywords", "ELSEIF");}
    break;

  case 435: /* keywords: "end"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"end"));          print_rules("keywords", "END");}
    break;

  case 436: /* keywords: "select"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"select"));       print_rules("keywords", "SELECT");}
    break;

  case 437: /* keywords: "switch"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"switch"));       print_rules("keywords", "SWITCH");}
    break;

  case 438: /* keywords: "otherwise"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"otherwise"));    print_rules("keywords", "OTHERWISE");}
    break;

  case 439: /* keywords: "case"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"case"));         print_rules("keywords", "CASE");}
    break;

  case 440: /* keywords: "function"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"function"));     print_rules("keywords", "FUNCTION");}
    break;

  case 441: /* keywords: "endfunction"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"endfunction"));  print_rules("keywords", "ENDFUNCTION");}
    break;

  case 442: /* keywords: "for"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"for"));          print_rules("keywords", "FOR");}
    break;

  case 443: /* keywords: "while"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"while"));        print_rules("keywords", "WHILE");}
    break;

  case 444: /* keywords: "do"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"do"));           print_rules("keywords", "DO");}
    break;

  case 445: /* keywords: "break"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"break"));        print_rules("keywords", "BREAK");}
    break;

  case 446: /* keywords: "try"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"try"));          print_rules("keywords", "TRY");}
    break;

  case 447: /* keywords: "catch"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"catch"));        print_rules("keywords", "CATCH");}
    break;

  case 448: /* keywords: "return"  */
                { (yyval.t_simple_var) = new ast::SimpleVar((yyloc), symbol::Symbol(L"return"));       print_rules("keywords", "RETURN");}
    break;



      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken, &yylloc};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  yyerror_range[1] = yylloc;
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, &yylloc);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}



bool endsWith(const std::string & str, const std::string & end)
{
    if (end.size() > str.size())
    {
    return false;
    }

    return std::equal(end.rbegin(), end.rend(), str.rbegin());
}

void yyerror(std::string msg) {
    if (!endsWith(msg, "FLEX_ERROR") && !ParserSingleInstance::isStrictMode()
       || ParserSingleInstance::getExitStatus() == Parser::Succeded)
    {
        wchar_t* pstMsg = to_wide_string(msg.c_str());
        ParserSingleInstance::PrintError(pstMsg);
        ParserSingleInstance::setExitStatus(Parser::Failed);
    delete ParserSingleInstance::getTree();
        FREE(pstMsg);
    }
}

