#ifndef CM_SRC_COMMON_H
#define CM_SRC_COMMON_H

#include <stddef.h>


#define xmalloc(s) __cm_xmalloc_inner(s)

void *__cm_xmalloc_inner(size_t);


#endif
