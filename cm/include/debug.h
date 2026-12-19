#ifndef CM_DEBUG_H
#define CM_DEBUG_H

#include <stdio.h>


struct stmt;  /* ast.h */


void fprint_ast(FILE *out, const struct stmt *stmt);


#endif
