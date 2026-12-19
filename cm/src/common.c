#include <assert.h>
#include <stdlib.h>


void *__cm_xmalloc_inner(size_t s)
{
	void *ptr = malloc(s);

	assert(ptr && "out of memory");

	return ptr;
}
