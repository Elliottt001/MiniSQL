#!/bin/sh
set -e

flex --header-file=./minisql_lex.h --outfile=../../parser/minisql_lex.c minisql.l
bison -d -o ./minisql_yacc.c minisql.y
mv minisql_yacc.c ../../parser/minisql_yacc.c

# Bison emits `#include "minisql_yacc.h"` but our build only adds src/include
# to the include search path, so rewrite it to use the parser/ subpath.
sed -i 's|#include "minisql_yacc.h"|#include "parser/minisql_yacc.h"|' \
    ../../parser/minisql_yacc.c
