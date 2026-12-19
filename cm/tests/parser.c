#include "../include/debug.h"
#include "../include/parser.h"


int main(void)
{
	struct stmt *stmt = parse(&(const char *) {
		"print 1 + 2 * 3 + 4;"
	});

	fprint_ast(stdout, stmt);
}
