#include "../include/parser.h"


int main(void)
{
	struct stmt *stmt = parse(&(const char *) { "{ disasm; disasm; disasm;; }" });
}
