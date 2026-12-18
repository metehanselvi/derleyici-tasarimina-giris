#include "../src/parse.h"

#include <assert.h>
#include <stdint.h>


#define pass_ident(len) assert(match_ident(&str, &out_len) && out_len == len)
#define pass_punct(punct) assert(match_punct(&str, punct))
#define pass_keyword(keyword) assert(match_keyword(&str, keyword))
#define pass_num(num) assert(match_num(&str, &out_num) && out_num == num)

#define fail_ident assert(!match_ident(&str, &out_len))
#define fail_punct(punct) assert(!match_punct(&str, punct))
#define fail_keyword(keyword) assert(!match_keyword(&str, keyword))
#define fail_num assert(!match_num(&str, &out_num))

int main(void)
{
	uint64_t out_len;
	double out_num;

	const char *str = "  input(string )   if+=  else 123.123  elsea";

	fail_keyword("if");
	pass_ident(5);
	fail_ident;

	fail_num;
	pass_punct("(");
	fail_num;

	pass_ident(6);
	fail_ident;

	pass_punct(")");

	fail_ident;
	pass_keyword("if");
	fail_ident;

	pass_punct("+=");
	fail_punct("=");

	fail_ident;
	pass_keyword("else");

	fail_ident;
	pass_num(123.123);

	fail_keyword("else");
	pass_ident(5);

	fail_ident;
	fail_keyword("if");
	fail_num;
	fail_punct("+=");

	str = "123"; pass_num(123); fail_num;
	str = "i123"; pass_ident(4); fail_ident;
	str = "if"; pass_keyword("if"); fail_keyword("if");
	str = "+="; pass_punct("+"); pass_punct("="); fail_punct("=");
}
