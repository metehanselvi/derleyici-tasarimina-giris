#ifndef CM_SRC_PARSE_H
#define CM_SRC_PARSE_H

#include "../include/parse.h"

#include <stdbool.h>
#include <stdint.h>


bool match_keyword(const char **str, const char *keyword);
bool match_punct(const char **str, const char *punct);
bool match_num(const char **str, double *out_num);
bool match_ident(const char **str, uint64_t *out_len);


#endif
