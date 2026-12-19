#ifndef CM_SCANNER_H
#define CM_SCANNER_H

#include <stdbool.h>
#include <stddef.h>


bool peek_keyword(const char **source, const char *keyword);
bool consume_keyword(const char **source, const char *keyword);

bool peek_punct(const char **source, const char *punct);
bool consume_punct(const char **source, const char *punct);

bool peek_num(const char **source, double *out_num);
bool consume_num(const char **source, double *out_num);

bool peek_ident(const char **source, size_t *out_len);
bool consume_ident(const char **source, size_t *out_len);


#endif
