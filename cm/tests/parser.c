#include "../include/parser.h"


int main(void)
{
	struct stmt *stmt = parse(&(const char *) {
		"if (1 > 2 + 3 + 4 - 2 * 3 / 3 ** 3) { disasm; disasm; disasm;; }"
	});
}
