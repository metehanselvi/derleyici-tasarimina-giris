#include "../include/ast.h"
#include "../include/debug.h"
#include "../include/parser.h"

#include <stdio.h>


int main(void)
{
	char buf[8192];

	while (1) {
		if (fgets(buf, sizeof(buf), stdin) == NULL)
			break;
		const char *source = buf;

		struct stmt *stmt = parse(&source);

		if (stmt != (void *) -1) {
			fprint_ast(stdout, stmt);

			stmt_free(stmt);
		}
	}
}
