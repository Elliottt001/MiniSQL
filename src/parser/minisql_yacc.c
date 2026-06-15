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
#line 1 "minisql.y"

  #include <stdio.h>
  #include "parser/parser.h"

  extern char *yytext;
  extern int yylex(void);
  int yyerror(char* error);

#line 80 "minisql_yacc.c"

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

#include "parser/minisql_yacc.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_CREATE = 3,                     /* CREATE  */
  YYSYMBOL_DROP = 4,                       /* DROP  */
  YYSYMBOL_SELECT = 5,                     /* SELECT  */
  YYSYMBOL_INSERT = 6,                     /* INSERT  */
  YYSYMBOL_DELETE = 7,                     /* DELETE  */
  YYSYMBOL_UPDATE = 8,                     /* UPDATE  */
  YYSYMBOL_TRXBEGIN = 9,                   /* TRXBEGIN  */
  YYSYMBOL_TRXCOMMIT = 10,                 /* TRXCOMMIT  */
  YYSYMBOL_TRXROLLBACK = 11,               /* TRXROLLBACK  */
  YYSYMBOL_QUIT = 12,                      /* QUIT  */
  YYSYMBOL_EXECFILE = 13,                  /* EXECFILE  */
  YYSYMBOL_SHOW = 14,                      /* SHOW  */
  YYSYMBOL_USE = 15,                       /* USE  */
  YYSYMBOL_USING = 16,                     /* USING  */
  YYSYMBOL_DATABASE = 17,                  /* DATABASE  */
  YYSYMBOL_DATABASES = 18,                 /* DATABASES  */
  YYSYMBOL_TABLE = 19,                     /* TABLE  */
  YYSYMBOL_TABLES = 20,                    /* TABLES  */
  YYSYMBOL_INDEX = 21,                     /* INDEX  */
  YYSYMBOL_INDEXES = 22,                   /* INDEXES  */
  YYSYMBOL_ON = 23,                        /* ON  */
  YYSYMBOL_FROM = 24,                      /* FROM  */
  YYSYMBOL_WHERE = 25,                     /* WHERE  */
  YYSYMBOL_INTO = 26,                      /* INTO  */
  YYSYMBOL_SET = 27,                       /* SET  */
  YYSYMBOL_VALUES = 28,                    /* VALUES  */
  YYSYMBOL_PRIMARY = 29,                   /* PRIMARY  */
  YYSYMBOL_KEY = 30,                       /* KEY  */
  YYSYMBOL_UNIQUE = 31,                    /* UNIQUE  */
  YYSYMBOL_CHAR = 32,                      /* CHAR  */
  YYSYMBOL_INT = 33,                       /* INT  */
  YYSYMBOL_FLOAT = 34,                     /* FLOAT  */
  YYSYMBOL_AND = 35,                       /* AND  */
  YYSYMBOL_OR = 36,                        /* OR  */
  YYSYMBOL_NOT = 37,                       /* NOT  */
  YYSYMBOL_IS = 38,                        /* IS  */
  YYSYMBOL_FLAGNULL = 39,                  /* FLAGNULL  */
  YYSYMBOL_IDENTIFIER = 40,                /* IDENTIFIER  */
  YYSYMBOL_STRING = 41,                    /* STRING  */
  YYSYMBOL_NUMBER = 42,                    /* NUMBER  */
  YYSYMBOL_EQ = 43,                        /* EQ  */
  YYSYMBOL_NE = 44,                        /* NE  */
  YYSYMBOL_LE = 45,                        /* LE  */
  YYSYMBOL_GE = 46,                        /* GE  */
  YYSYMBOL_ORDER = 47,                     /* ORDER  */
  YYSYMBOL_BY = 48,                        /* BY  */
  YYSYMBOL_ASC = 49,                       /* ASC  */
  YYSYMBOL_DESC = 50,                      /* DESC  */
  YYSYMBOL_GROUP = 51,                     /* GROUP  */
  YYSYMBOL_JOIN = 52,                      /* JOIN  */
  YYSYMBOL_INNER = 53,                     /* INNER  */
  YYSYMBOL_54_ = 54,                       /* ';'  */
  YYSYMBOL_55_ = 55,                       /* '('  */
  YYSYMBOL_56_ = 56,                       /* ')'  */
  YYSYMBOL_57_ = 57,                       /* ','  */
  YYSYMBOL_58_ = 58,                       /* '.'  */
  YYSYMBOL_59_ = 59,                       /* '*'  */
  YYSYMBOL_60_ = 60,                       /* '<'  */
  YYSYMBOL_61_ = 61,                       /* '>'  */
  YYSYMBOL_YYACCEPT = 62,                  /* $accept  */
  YYSYMBOL_start = 63,                     /* start  */
  YYSYMBOL_sql = 64,                       /* sql  */
  YYSYMBOL_sql_create_database = 65,       /* sql_create_database  */
  YYSYMBOL_sql_drop_database = 66,         /* sql_drop_database  */
  YYSYMBOL_sql_show_databases = 67,        /* sql_show_databases  */
  YYSYMBOL_sql_use_database = 68,          /* sql_use_database  */
  YYSYMBOL_sql_show_tables = 69,           /* sql_show_tables  */
  YYSYMBOL_sql_create_table = 70,          /* sql_create_table  */
  YYSYMBOL_column_list = 71,               /* column_list  */
  YYSYMBOL_column_definition_list = 72,    /* column_definition_list  */
  YYSYMBOL_column_definition = 73,         /* column_definition  */
  YYSYMBOL_column_type = 74,               /* column_type  */
  YYSYMBOL_sql_drop_table = 75,            /* sql_drop_table  */
  YYSYMBOL_sql_create_index = 76,          /* sql_create_index  */
  YYSYMBOL_sql_drop_index = 77,            /* sql_drop_index  */
  YYSYMBOL_sql_show_indexes = 78,          /* sql_show_indexes  */
  YYSYMBOL_sql_select = 79,                /* sql_select  */
  YYSYMBOL_select_select_tail = 80,        /* select_select_tail  */
  YYSYMBOL_join_clause = 81,               /* join_clause  */
  YYSYMBOL_group_by_clause = 82,           /* group_by_clause  */
  YYSYMBOL_order_by_clause = 83,           /* order_by_clause  */
  YYSYMBOL_order_by_items = 84,            /* order_by_items  */
  YYSYMBOL_order_by_item = 85,             /* order_by_item  */
  YYSYMBOL_select_columns = 86,            /* select_columns  */
  YYSYMBOL_where_conditions = 87,          /* where_conditions  */
  YYSYMBOL_connector = 88,                 /* connector  */
  YYSYMBOL_where_condition = 89,           /* where_condition  */
  YYSYMBOL_column_value = 90,              /* column_value  */
  YYSYMBOL_operator = 91,                  /* operator  */
  YYSYMBOL_sql_insert = 92,                /* sql_insert  */
  YYSYMBOL_column_values = 93,             /* column_values  */
  YYSYMBOL_sql_delete = 94,                /* sql_delete  */
  YYSYMBOL_sql_update = 95,                /* sql_update  */
  YYSYMBOL_update_values = 96,             /* update_values  */
  YYSYMBOL_update_value = 97,              /* update_value  */
  YYSYMBOL_sql_trx_begin = 98,             /* sql_trx_begin  */
  YYSYMBOL_sql_trx_commit = 99,            /* sql_trx_commit  */
  YYSYMBOL_sql_trx_rollback = 100,         /* sql_trx_rollback  */
  YYSYMBOL_sql_quit = 101,                 /* sql_quit  */
  YYSYMBOL_sql_exec_file = 102             /* sql_exec_file  */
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
typedef yytype_uint8 yy_state_t;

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

#if !defined yyoverflow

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
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  53
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   152

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  62
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  41
/* YYNRULES -- Number of rules.  */
#define YYNRULES  90
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  175

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   308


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
      55,    56,    59,     2,    57,     2,    58,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    54,
      60,     2,    61,     2,     2,     2,     2,     2,     2,     2,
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
      45,    46,    47,    48,    49,    50,    51,    52,    53
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    38,    38,    45,    46,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    59,    60,    61,
      62,    63,    67,    74,    81,    87,    94,   100,   110,   114,
     120,   124,   127,   134,   139,   147,   150,   153,   160,   167,
     175,   189,   196,   202,   216,   217,   221,   226,   230,   237,
     246,   257,   264,   271,   275,   281,   285,   289,   296,   299,
     306,   311,   317,   320,   326,   334,   337,   340,   346,   349,
     352,   355,   358,   361,   364,   367,   373,   383,   387,   393,
     397,   407,   414,   429,   433,   439,   447,   453,   459,   465,
     471
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "CREATE", "DROP",
  "SELECT", "INSERT", "DELETE", "UPDATE", "TRXBEGIN", "TRXCOMMIT",
  "TRXROLLBACK", "QUIT", "EXECFILE", "SHOW", "USE", "USING", "DATABASE",
  "DATABASES", "TABLE", "TABLES", "INDEX", "INDEXES", "ON", "FROM",
  "WHERE", "INTO", "SET", "VALUES", "PRIMARY", "KEY", "UNIQUE", "CHAR",
  "INT", "FLOAT", "AND", "OR", "NOT", "IS", "FLAGNULL", "IDENTIFIER",
  "STRING", "NUMBER", "EQ", "NE", "LE", "GE", "ORDER", "BY", "ASC", "DESC",
  "GROUP", "JOIN", "INNER", "';'", "'('", "')'", "','", "'.'", "'*'",
  "'<'", "'>'", "$accept", "start", "sql", "sql_create_database",
  "sql_drop_database", "sql_show_databases", "sql_use_database",
  "sql_show_tables", "sql_create_table", "column_list",
  "column_definition_list", "column_definition", "column_type",
  "sql_drop_table", "sql_create_index", "sql_drop_index",
  "sql_show_indexes", "sql_select", "select_select_tail", "join_clause",
  "group_by_clause", "order_by_clause", "order_by_items", "order_by_item",
  "select_columns", "where_conditions", "connector", "where_condition",
  "column_value", "operator", "sql_insert", "column_values", "sql_delete",
  "sql_update", "update_values", "update_value", "sql_trx_begin",
  "sql_trx_commit", "sql_trx_rollback", "sql_quit", "sql_exec_file", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-93)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
      45,    46,    47,   -37,   -11,     8,    -6,   -93,   -93,   -93,
     -93,    -1,    52,     3,    41,    15,   -93,   -93,   -93,   -93,
     -93,   -93,   -93,   -93,   -93,   -93,   -93,   -93,   -93,   -93,
     -93,   -93,   -93,   -93,   -93,    33,    35,    36,    37,    38,
      39,    23,   -93,   -93,    57,    42,    43,    58,   -93,   -93,
     -93,   -93,   -93,   -93,   -93,   -93,    29,    63,   -93,   -93,
     -93,    48,    49,    59,    65,    51,   -21,    53,   -93,   -16,
      40,    54,    55,    67,    44,    66,    -7,    50,    56,    60,
      54,    61,    62,    64,    68,   -93,   -16,   -16,   -16,   -25,
       1,   -15,   -93,   -25,    54,    51,    69,    70,   -93,   -93,
      71,   -93,   -21,    48,   -23,    72,    74,    76,    77,   -93,
     -93,   -93,   -93,   -93,   -93,    73,    75,   -93,   -93,   -93,
     -93,   -93,   -93,   -93,   -93,   -25,   -93,   -93,    54,   -93,
     -15,   -93,    48,    79,   -93,   -93,    78,   -93,   -39,   -93,
      80,   -93,    82,    84,   -25,   -93,   -93,   -93,    83,    85,
      81,   -93,   -93,    72,    86,    87,   -93,   -93,   -93,    88,
     -93,    89,    90,   -93,    92,    93,    96,    95,    91,   100,
     102,    94,   -93,   103,   -93
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     0,     0,     0,    86,    87,    88,
      89,     0,     0,     0,     0,     0,     3,     4,     5,     6,
       7,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,     0,     0,     0,     0,     0,
       0,    29,    58,    59,     0,     0,     0,     0,    90,    24,
      26,    42,    25,     1,     2,    22,     0,     0,    23,    38,
      41,     0,     0,     0,    79,     0,     0,     0,    28,    44,
       0,     0,     0,    81,    84,     0,     0,     0,    31,     0,
       0,     0,     0,     0,     0,    43,    44,    44,    44,     0,
       0,    80,    61,     0,     0,     0,     0,     0,    35,    36,
      34,    27,     0,     0,    44,     0,     0,     0,     0,    45,
      47,    48,    67,    65,    66,    78,     0,    75,    74,    68,
      69,    70,    71,    72,    73,     0,    62,    63,     0,    85,
      82,    83,     0,     0,    33,    30,     0,    46,    55,    52,
      54,    51,     0,     0,     0,    76,    64,    60,     0,     0,
      39,    56,    57,     0,     0,     0,    77,    32,    37,     0,
      53,     0,     0,    40,     0,     0,     0,     0,     0,     0,
       0,     0,    50,     0,    49
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -93,   -93,   -93,   -93,   -93,   -93,   -93,   -93,   -93,   -61,
      -2,   -93,   -93,   -93,   -93,   -93,   -93,   -93,   -81,   -93,
     -93,   -93,   -50,   -93,   -93,   -76,   -93,   -20,   -92,   -93,
     -93,   -33,   -93,   -93,    10,   -93,   -93,   -93,   -93,   -93,
     -93
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,    14,    15,    16,    17,    18,    19,    20,    21,    43,
      77,    78,   100,    22,    23,    24,    25,    26,    85,    86,
      87,    88,   139,   140,    44,    91,   128,    92,   115,   125,
      27,   116,    28,    29,    73,    74,    30,    31,    32,    33,
      34
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      68,   129,    80,    41,   104,   109,   110,   111,    75,    80,
     151,   152,   126,   127,   112,    45,   113,   114,   130,    76,
     126,   127,    42,   137,    81,    97,    98,    99,    82,    83,
      84,    81,    46,   146,    47,    82,    83,    84,   117,   118,
      48,    53,   136,    52,   119,   120,   121,   122,     1,     2,
       3,     4,     5,     6,     7,     8,     9,    10,    11,    12,
      13,   123,   124,    35,    38,    36,    39,    37,    40,    54,
      49,   148,    50,    55,    51,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    66,    65,    67,    70,    41,    69,
      71,    72,    94,    79,    90,    89,    96,   159,    93,   142,
     135,    95,   134,   160,   107,   131,   101,   155,   147,   105,
     106,   156,   138,   102,   141,   103,     0,   143,     0,     0,
     108,   149,   154,     0,   132,   133,     0,   162,   163,   164,
     144,   145,     0,   167,   150,   166,   168,   153,   169,   157,
     171,   158,   172,   174,   161,     0,     0,     0,   165,   170,
       0,     0,   173
};

static const yytype_int16 yycheck[] =
{
      61,    93,    25,    40,    80,    86,    87,    88,    29,    25,
      49,    50,    35,    36,    39,    26,    41,    42,    94,    40,
      35,    36,    59,   104,    47,    32,    33,    34,    51,    52,
      53,    47,    24,   125,    40,    51,    52,    53,    37,    38,
      41,     0,   103,    40,    43,    44,    45,    46,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    60,    61,    17,    17,    19,    19,    21,    21,    54,
      18,   132,    20,    40,    22,    40,    40,    40,    40,    40,
      57,    24,    40,    40,    55,    27,    23,    28,    40,    40,
      25,    40,    25,    40,    40,    55,    30,    16,    43,    23,
     102,    57,    31,   153,    40,    95,    56,    23,   128,    48,
      48,   144,    40,    57,    40,    55,    -1,    40,    -1,    -1,
      52,    42,    40,    -1,    55,    55,    -1,    40,    40,    40,
      57,    56,    -1,    40,    56,    43,    40,    57,    43,    56,
      40,    56,    40,    40,    58,    -1,    -1,    -1,    58,    58,
      -1,    -1,    58
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,     4,     5,     6,     7,     8,     9,    10,    11,
      12,    13,    14,    15,    63,    64,    65,    66,    67,    68,
      69,    70,    75,    76,    77,    78,    79,    92,    94,    95,
      98,    99,   100,   101,   102,    17,    19,    21,    17,    19,
      21,    40,    59,    71,    86,    26,    24,    40,    41,    18,
      20,    22,    40,     0,    54,    40,    40,    40,    40,    40,
      40,    57,    24,    40,    40,    27,    55,    23,    71,    40,
      28,    25,    40,    96,    97,    29,    40,    72,    73,    40,
      25,    47,    51,    52,    53,    80,    81,    82,    83,    55,
      40,    87,    89,    43,    25,    57,    30,    32,    33,    34,
      74,    56,    57,    55,    87,    48,    48,    40,    52,    80,
      80,    80,    39,    41,    42,    90,    93,    37,    38,    43,
      44,    45,    46,    60,    61,    91,    35,    36,    88,    90,
      87,    96,    55,    55,    31,    72,    71,    80,    40,    84,
      85,    40,    23,    40,    57,    56,    90,    89,    71,    42,
      56,    49,    50,    57,    40,    23,    93,    56,    56,    16,
      84,    58,    40,    40,    40,    58,    43,    40,    40,    43,
      58,    40,    40,    58,    40
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    62,    63,    64,    64,    64,    64,    64,    64,    64,
      64,    64,    64,    64,    64,    64,    64,    64,    64,    64,
      64,    64,    65,    66,    67,    68,    69,    70,    71,    71,
      72,    72,    72,    73,    73,    74,    74,    74,    75,    76,
      76,    77,    78,    79,    80,    80,    80,    80,    80,    81,
      81,    82,    83,    84,    84,    85,    85,    85,    86,    86,
      87,    87,    88,    88,    89,    90,    90,    90,    91,    91,
      91,    91,    91,    91,    91,    91,    92,    93,    93,    94,
      94,    95,    95,    96,    96,    97,    98,    99,   100,   101,
     102
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     3,     3,     2,     2,     2,     6,     3,     1,
       3,     1,     5,     3,     2,     1,     1,     4,     3,     8,
      10,     3,     2,     5,     0,     2,     3,     2,     2,    11,
      10,     3,     3,     3,     1,     1,     2,     2,     1,     1,
       3,     1,     1,     1,     3,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     7,     3,     1,     3,
       5,     4,     6,     3,     1,     3,     1,     1,     1,     1,
       2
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




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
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
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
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






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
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

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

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

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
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
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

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


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* start: sql ';'  */
#line 38 "minisql.y"
          {
    (yyval.syntax_node) = (yyvsp[-1].syntax_node);
    MinisqlParserSetRoot((yyval.syntax_node));
  }
#line 1296 "minisql_yacc.c"
    break;

  case 3: /* sql: sql_create_database  */
#line 45 "minisql.y"
                      { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1302 "minisql_yacc.c"
    break;

  case 4: /* sql: sql_drop_database  */
#line 46 "minisql.y"
                      { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1308 "minisql_yacc.c"
    break;

  case 5: /* sql: sql_show_databases  */
#line 47 "minisql.y"
                       { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1314 "minisql_yacc.c"
    break;

  case 6: /* sql: sql_use_database  */
#line 48 "minisql.y"
                     { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1320 "minisql_yacc.c"
    break;

  case 7: /* sql: sql_show_tables  */
#line 49 "minisql.y"
                    { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1326 "minisql_yacc.c"
    break;

  case 8: /* sql: sql_create_table  */
#line 50 "minisql.y"
                     { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1332 "minisql_yacc.c"
    break;

  case 9: /* sql: sql_drop_table  */
#line 51 "minisql.y"
                   { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1338 "minisql_yacc.c"
    break;

  case 10: /* sql: sql_create_index  */
#line 52 "minisql.y"
                     { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1344 "minisql_yacc.c"
    break;

  case 11: /* sql: sql_drop_index  */
#line 53 "minisql.y"
                   { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1350 "minisql_yacc.c"
    break;

  case 12: /* sql: sql_show_indexes  */
#line 54 "minisql.y"
                     { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1356 "minisql_yacc.c"
    break;

  case 13: /* sql: sql_select  */
#line 55 "minisql.y"
               { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1362 "minisql_yacc.c"
    break;

  case 14: /* sql: sql_insert  */
#line 56 "minisql.y"
               { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1368 "minisql_yacc.c"
    break;

  case 15: /* sql: sql_delete  */
#line 57 "minisql.y"
               { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1374 "minisql_yacc.c"
    break;

  case 16: /* sql: sql_update  */
#line 58 "minisql.y"
               { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1380 "minisql_yacc.c"
    break;

  case 17: /* sql: sql_trx_begin  */
#line 59 "minisql.y"
                  { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1386 "minisql_yacc.c"
    break;

  case 18: /* sql: sql_trx_commit  */
#line 60 "minisql.y"
                   { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1392 "minisql_yacc.c"
    break;

  case 19: /* sql: sql_trx_rollback  */
#line 61 "minisql.y"
                     { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1398 "minisql_yacc.c"
    break;

  case 20: /* sql: sql_quit  */
#line 62 "minisql.y"
             { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1404 "minisql_yacc.c"
    break;

  case 21: /* sql: sql_exec_file  */
#line 63 "minisql.y"
                  { (yyval.syntax_node) = (yyvsp[0].syntax_node); }
#line 1410 "minisql_yacc.c"
    break;

  case 22: /* sql_create_database: CREATE DATABASE IDENTIFIER  */
#line 67 "minisql.y"
                             {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeCreateDB, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1419 "minisql_yacc.c"
    break;

  case 23: /* sql_drop_database: DROP DATABASE IDENTIFIER  */
#line 74 "minisql.y"
                           {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeDropDB, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1428 "minisql_yacc.c"
    break;

  case 24: /* sql_show_databases: SHOW DATABASES  */
#line 81 "minisql.y"
                 {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeShowDB, NULL);
  }
#line 1436 "minisql_yacc.c"
    break;

  case 25: /* sql_use_database: USE IDENTIFIER  */
#line 87 "minisql.y"
                 {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeUseDB, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1445 "minisql_yacc.c"
    break;

  case 26: /* sql_show_tables: SHOW TABLES  */
#line 94 "minisql.y"
              {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeShowTables, NULL);
  }
#line 1453 "minisql_yacc.c"
    break;

  case 27: /* sql_create_table: CREATE TABLE IDENTIFIER '(' column_definition_list ')'  */
#line 100 "minisql.y"
                                                         {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeCreateTable, NULL);
    pSyntaxNode list_node = CreateSyntaxNode(kNodeColumnDefinitionList, NULL);
    SyntaxNodeAddChildren(list_node, (yyvsp[-1].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-3].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), list_node);
  }
#line 1465 "minisql_yacc.c"
    break;

  case 28: /* column_list: IDENTIFIER ',' column_list  */
#line 110 "minisql.y"
                             {
    (yyval.syntax_node) = (yyvsp[-2].syntax_node);
    SyntaxNodeAddSibling((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1474 "minisql_yacc.c"
    break;

  case 29: /* column_list: IDENTIFIER  */
#line 114 "minisql.y"
               {
    (yyval.syntax_node) = (yyvsp[0].syntax_node);
  }
#line 1482 "minisql_yacc.c"
    break;

  case 30: /* column_definition_list: column_definition ',' column_definition_list  */
#line 120 "minisql.y"
                                               {
    (yyval.syntax_node) = (yyvsp[-2].syntax_node);
    SyntaxNodeAddSibling((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1491 "minisql_yacc.c"
    break;

  case 31: /* column_definition_list: column_definition  */
#line 124 "minisql.y"
                      {
    (yyval.syntax_node) = (yyvsp[0].syntax_node);
  }
#line 1499 "minisql_yacc.c"
    break;

  case 32: /* column_definition_list: PRIMARY KEY '(' column_list ')'  */
#line 127 "minisql.y"
                                    {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeColumnList, "primary keys");
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-1].syntax_node));
  }
#line 1508 "minisql_yacc.c"
    break;

  case 33: /* column_definition: IDENTIFIER column_type UNIQUE  */
#line 134 "minisql.y"
                                {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeColumnDefinition, "unique");
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-2].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-1].syntax_node));
  }
#line 1518 "minisql_yacc.c"
    break;

  case 34: /* column_definition: IDENTIFIER column_type  */
#line 139 "minisql.y"
                           {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeColumnDefinition, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-1].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1528 "minisql_yacc.c"
    break;

  case 35: /* column_type: INT  */
#line 147 "minisql.y"
      {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeColumnType, "int");
  }
#line 1536 "minisql_yacc.c"
    break;

  case 36: /* column_type: FLOAT  */
#line 150 "minisql.y"
          {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeColumnType, "float");
  }
#line 1544 "minisql_yacc.c"
    break;

  case 37: /* column_type: CHAR '(' NUMBER ')'  */
#line 153 "minisql.y"
                        {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeColumnType, "char");
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-1].syntax_node));
  }
#line 1553 "minisql_yacc.c"
    break;

  case 38: /* sql_drop_table: DROP TABLE IDENTIFIER  */
#line 160 "minisql.y"
                        {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeDropTable, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1562 "minisql_yacc.c"
    break;

  case 39: /* sql_create_index: CREATE INDEX IDENTIFIER ON IDENTIFIER '(' column_list ')'  */
#line 167 "minisql.y"
                                                            {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeCreateIndex, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-5].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-3].syntax_node));
    pSyntaxNode index_keys_node = CreateSyntaxNode(kNodeColumnList, "index keys");
    SyntaxNodeAddChildren(index_keys_node, (yyvsp[-1].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), index_keys_node);
  }
#line 1575 "minisql_yacc.c"
    break;

  case 40: /* sql_create_index: CREATE INDEX IDENTIFIER ON IDENTIFIER '(' column_list ')' USING IDENTIFIER  */
#line 175 "minisql.y"
                                                                               {
      (yyval.syntax_node) = CreateSyntaxNode(kNodeCreateIndex, NULL);
      SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-7].syntax_node));
      SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-5].syntax_node));
      pSyntaxNode index_keys_node = CreateSyntaxNode(kNodeColumnList, "index keys");
      SyntaxNodeAddChildren(index_keys_node, (yyvsp[-3].syntax_node));
      SyntaxNodeAddChildren((yyval.syntax_node), index_keys_node);
      pSyntaxNode index_type_node = CreateSyntaxNode(kNodeIndexType, "index type");
      SyntaxNodeAddChildren(index_type_node, (yyvsp[0].syntax_node));
      SyntaxNodeAddChildren((yyval.syntax_node), index_type_node);
  }
#line 1591 "minisql_yacc.c"
    break;

  case 41: /* sql_drop_index: DROP INDEX IDENTIFIER  */
#line 189 "minisql.y"
                        {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeDropIndex, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1600 "minisql_yacc.c"
    break;

  case 42: /* sql_show_indexes: SHOW INDEXES  */
#line 196 "minisql.y"
               {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeShowIndexes, NULL);
  }
#line 1608 "minisql_yacc.c"
    break;

  case 43: /* sql_select: SELECT select_columns FROM IDENTIFIER select_select_tail  */
#line 202 "minisql.y"
                                                           {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeSelect, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-3].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-1].syntax_node));
    if ((yyvsp[0].syntax_node) != NULL) {
      /* attach optional clauses as siblings of the table-name node */
      SyntaxNodeAddSibling((yyvsp[-1].syntax_node), (yyvsp[0].syntax_node));
    }
  }
#line 1622 "minisql_yacc.c"
    break;

  case 44: /* select_select_tail: %empty  */
#line 216 "minisql.y"
              { (yyval.syntax_node) = NULL; }
#line 1628 "minisql_yacc.c"
    break;

  case 45: /* select_select_tail: join_clause select_select_tail  */
#line 217 "minisql.y"
                                   {
    (yyval.syntax_node) = (yyvsp[-1].syntax_node);
    if ((yyvsp[0].syntax_node) != NULL) SyntaxNodeAddSibling((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1637 "minisql_yacc.c"
    break;

  case 46: /* select_select_tail: WHERE where_conditions select_select_tail  */
#line 221 "minisql.y"
                                              {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeConditions, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-1].syntax_node));
    if ((yyvsp[0].syntax_node) != NULL) SyntaxNodeAddSibling((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1647 "minisql_yacc.c"
    break;

  case 47: /* select_select_tail: group_by_clause select_select_tail  */
#line 226 "minisql.y"
                                       {
    (yyval.syntax_node) = (yyvsp[-1].syntax_node);
    if ((yyvsp[0].syntax_node) != NULL) SyntaxNodeAddSibling((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1656 "minisql_yacc.c"
    break;

  case 48: /* select_select_tail: order_by_clause select_select_tail  */
#line 230 "minisql.y"
                                       {
    (yyval.syntax_node) = (yyvsp[-1].syntax_node);
    if ((yyvsp[0].syntax_node) != NULL) SyntaxNodeAddSibling((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1665 "minisql_yacc.c"
    break;

  case 49: /* join_clause: INNER JOIN IDENTIFIER ON IDENTIFIER '.' IDENTIFIER EQ IDENTIFIER '.' IDENTIFIER  */
#line 237 "minisql.y"
                                                                                  {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeJoin, "inner");
    /* children: right_table, left_table_qual, left_col, right_table_qual, right_col */
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-8].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-6].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-4].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-2].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1679 "minisql_yacc.c"
    break;

  case 50: /* join_clause: JOIN IDENTIFIER ON IDENTIFIER '.' IDENTIFIER EQ IDENTIFIER '.' IDENTIFIER  */
#line 246 "minisql.y"
                                                                              {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeJoin, "inner");
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-8].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-6].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-4].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-2].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1692 "minisql_yacc.c"
    break;

  case 51: /* group_by_clause: GROUP BY IDENTIFIER  */
#line 257 "minisql.y"
                      {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeGroupBy, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1701 "minisql_yacc.c"
    break;

  case 52: /* order_by_clause: ORDER BY order_by_items  */
#line 264 "minisql.y"
                          {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeOrderBy, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1710 "minisql_yacc.c"
    break;

  case 53: /* order_by_items: order_by_item ',' order_by_items  */
#line 271 "minisql.y"
                                   {
    (yyval.syntax_node) = (yyvsp[-2].syntax_node);
    SyntaxNodeAddSibling((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1719 "minisql_yacc.c"
    break;

  case 54: /* order_by_items: order_by_item  */
#line 275 "minisql.y"
                  {
    (yyval.syntax_node) = (yyvsp[0].syntax_node);
  }
#line 1727 "minisql_yacc.c"
    break;

  case 55: /* order_by_item: IDENTIFIER  */
#line 281 "minisql.y"
             {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeOrderByItem, "asc");
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1736 "minisql_yacc.c"
    break;

  case 56: /* order_by_item: IDENTIFIER ASC  */
#line 285 "minisql.y"
                   {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeOrderByItem, "asc");
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-1].syntax_node));
  }
#line 1745 "minisql_yacc.c"
    break;

  case 57: /* order_by_item: IDENTIFIER DESC  */
#line 289 "minisql.y"
                    {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeOrderByItem, "desc");
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-1].syntax_node));
  }
#line 1754 "minisql_yacc.c"
    break;

  case 58: /* select_columns: '*'  */
#line 296 "minisql.y"
      {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeAllColumns, NULL);
  }
#line 1762 "minisql_yacc.c"
    break;

  case 59: /* select_columns: column_list  */
#line 299 "minisql.y"
                {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeColumnList, "select columns");
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1771 "minisql_yacc.c"
    break;

  case 60: /* where_conditions: where_conditions connector where_condition  */
#line 306 "minisql.y"
                                              {
    (yyval.syntax_node) = (yyvsp[-1].syntax_node);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-2].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1781 "minisql_yacc.c"
    break;

  case 61: /* where_conditions: where_condition  */
#line 311 "minisql.y"
                    {
    (yyval.syntax_node) = (yyvsp[0].syntax_node);
  }
#line 1789 "minisql_yacc.c"
    break;

  case 62: /* connector: AND  */
#line 317 "minisql.y"
      {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeConnector, "and");
  }
#line 1797 "minisql_yacc.c"
    break;

  case 63: /* connector: OR  */
#line 320 "minisql.y"
       {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeConnector, "or");
  }
#line 1805 "minisql_yacc.c"
    break;

  case 64: /* where_condition: IDENTIFIER operator column_value  */
#line 326 "minisql.y"
                                   {
    (yyval.syntax_node) = (yyvsp[-1].syntax_node);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-2].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1815 "minisql_yacc.c"
    break;

  case 65: /* column_value: STRING  */
#line 334 "minisql.y"
         {
    (yyval.syntax_node) = (yyvsp[0].syntax_node);
  }
#line 1823 "minisql_yacc.c"
    break;

  case 66: /* column_value: NUMBER  */
#line 337 "minisql.y"
           {
    (yyval.syntax_node) = (yyvsp[0].syntax_node);
  }
#line 1831 "minisql_yacc.c"
    break;

  case 67: /* column_value: FLAGNULL  */
#line 340 "minisql.y"
             {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeNull, NULL);
  }
#line 1839 "minisql_yacc.c"
    break;

  case 68: /* operator: EQ  */
#line 346 "minisql.y"
     {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeCompareOperator, "=");
  }
#line 1847 "minisql_yacc.c"
    break;

  case 69: /* operator: NE  */
#line 349 "minisql.y"
       {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeCompareOperator, "<>");
  }
#line 1855 "minisql_yacc.c"
    break;

  case 70: /* operator: LE  */
#line 352 "minisql.y"
       {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeCompareOperator, "<=");
  }
#line 1863 "minisql_yacc.c"
    break;

  case 71: /* operator: GE  */
#line 355 "minisql.y"
       {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeCompareOperator, ">=");
  }
#line 1871 "minisql_yacc.c"
    break;

  case 72: /* operator: '<'  */
#line 358 "minisql.y"
        {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeCompareOperator, "<");
  }
#line 1879 "minisql_yacc.c"
    break;

  case 73: /* operator: '>'  */
#line 361 "minisql.y"
        {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeCompareOperator, ">");
  }
#line 1887 "minisql_yacc.c"
    break;

  case 74: /* operator: IS  */
#line 364 "minisql.y"
       {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeCompareOperator, "is");
  }
#line 1895 "minisql_yacc.c"
    break;

  case 75: /* operator: NOT  */
#line 367 "minisql.y"
        {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeCompareOperator, "not");
  }
#line 1903 "minisql_yacc.c"
    break;

  case 76: /* sql_insert: INSERT INTO IDENTIFIER VALUES '(' column_values ')'  */
#line 373 "minisql.y"
                                                      {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeInsert, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-4].syntax_node));
    pSyntaxNode col_val_node = CreateSyntaxNode(kNodeColumnValues, NULL);
    SyntaxNodeAddChildren(col_val_node, (yyvsp[-1].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), col_val_node);
  }
#line 1915 "minisql_yacc.c"
    break;

  case 77: /* column_values: column_value ',' column_values  */
#line 383 "minisql.y"
                                 {
    (yyval.syntax_node) = (yyvsp[-2].syntax_node);
    SyntaxNodeAddSibling((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1924 "minisql_yacc.c"
    break;

  case 78: /* column_values: column_value  */
#line 387 "minisql.y"
                 {
    (yyval.syntax_node) = (yyvsp[0].syntax_node);
  }
#line 1932 "minisql_yacc.c"
    break;

  case 79: /* sql_delete: DELETE FROM IDENTIFIER  */
#line 393 "minisql.y"
                         {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeDelete, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1941 "minisql_yacc.c"
    break;

  case 80: /* sql_delete: DELETE FROM IDENTIFIER WHERE where_conditions  */
#line 397 "minisql.y"
                                                  {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeDelete, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-2].syntax_node));
    pSyntaxNode condition_node = CreateSyntaxNode(kNodeConditions, NULL);
    SyntaxNodeAddChildren(condition_node, (yyvsp[0].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), condition_node);
  }
#line 1953 "minisql_yacc.c"
    break;

  case 81: /* sql_update: UPDATE IDENTIFIER SET update_values  */
#line 407 "minisql.y"
                                      {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeUpdate, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-2].syntax_node));
    pSyntaxNode upd_values_node = CreateSyntaxNode(kNodeUpdateValues, NULL);
    SyntaxNodeAddChildren(upd_values_node, (yyvsp[0].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), upd_values_node);
  }
#line 1965 "minisql_yacc.c"
    break;

  case 82: /* sql_update: UPDATE IDENTIFIER SET update_values WHERE where_conditions  */
#line 414 "minisql.y"
                                                               {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeUpdate, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-4].syntax_node));
    // update values
    pSyntaxNode upd_values_node = CreateSyntaxNode(kNodeUpdateValues, NULL);
    SyntaxNodeAddChildren(upd_values_node, (yyvsp[-2].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), upd_values_node);
    // where conditions
    pSyntaxNode condition_node = CreateSyntaxNode(kNodeConditions, NULL);
    SyntaxNodeAddChildren(condition_node, (yyvsp[0].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), condition_node);
  }
#line 1982 "minisql_yacc.c"
    break;

  case 83: /* update_values: update_value ',' update_values  */
#line 429 "minisql.y"
                                 {
    (yyval.syntax_node) = (yyvsp[-2].syntax_node);
    SyntaxNodeAddSibling((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 1991 "minisql_yacc.c"
    break;

  case 84: /* update_values: update_value  */
#line 433 "minisql.y"
                 {
    (yyval.syntax_node) = (yyvsp[0].syntax_node);
  }
#line 1999 "minisql_yacc.c"
    break;

  case 85: /* update_value: IDENTIFIER EQ column_value  */
#line 439 "minisql.y"
                             {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeUpdateValue, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[-2].syntax_node));
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 2009 "minisql_yacc.c"
    break;

  case 86: /* sql_trx_begin: TRXBEGIN  */
#line 447 "minisql.y"
           {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeTrxBegin, NULL);
  }
#line 2017 "minisql_yacc.c"
    break;

  case 87: /* sql_trx_commit: TRXCOMMIT  */
#line 453 "minisql.y"
            {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeTrxCommit, NULL);
  }
#line 2025 "minisql_yacc.c"
    break;

  case 88: /* sql_trx_rollback: TRXROLLBACK  */
#line 459 "minisql.y"
              {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeTrxRollback, NULL);
  }
#line 2033 "minisql_yacc.c"
    break;

  case 89: /* sql_quit: QUIT  */
#line 465 "minisql.y"
       {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeQuit, NULL);
  }
#line 2041 "minisql_yacc.c"
    break;

  case 90: /* sql_exec_file: EXECFILE STRING  */
#line 471 "minisql.y"
                  {
    (yyval.syntax_node) = CreateSyntaxNode(kNodeExecFile, NULL);
    SyntaxNodeAddChildren((yyval.syntax_node), (yyvsp[0].syntax_node));
  }
#line 2050 "minisql_yacc.c"
    break;


#line 2054 "minisql_yacc.c"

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
      yyerror (YY_("syntax error"));
    }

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
                      yytoken, &yylval);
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


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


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
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 477 "minisql.y"

int yyerror(char* error) {
	MinisqlParserSetError(error);
	return 0;
}
