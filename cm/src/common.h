#ifndef CM_SRC_COMMON_H
#define CM_SRC_COMMON_H

#include <stddef.h>


#define xmalloc(s) __cm_xmalloc_inner(s)
#define xcalloc(a, b) __cm_xcalloc_inner(a, b)

void *__cm_xmalloc_inner(size_t);
void *__cm_xcalloc_inner(size_t, size_t);


#endif
