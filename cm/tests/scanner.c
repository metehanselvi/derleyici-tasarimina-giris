#include "../include/scanner.h"

#include <assert.h>
#include <stdint.h>


#define pass_ident(len) assert(consume_ident(&source, &out_len) && out_len == len)
#define pass_punct(punct) assert(consume_punct(&source, punct))
#define pass_keyword(keyword) assert(consume_keyword(&source, keyword))
#define pass_num(num) assert(consume_num(&source, &out_num) && out_num == num)

#define fail_ident assert(!consume_ident(&source, &out_len))
#define fail_punct(punct) assert(!consume_punct(&source, punct))
#define fail_keyword(keyword) assert(!consume_keyword(&source, keyword))
#define fail_num assert(!consume_num(&source, &out_num))


int main(void)
{
	uint64_t out_len;
	double out_num;

	const char *source = "  input(string )   if+=  else 123.123  elsea";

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

	source = "123"; pass_num(123); fail_num;
	source = "i123"; pass_ident(4); fail_ident;
	source = "123x"; fail_ident; fail_num;
	source = "if"; pass_keyword("if"); fail_keyword("if");
	source = "ifx"; fail_keyword("if");
	source = "+="; pass_punct("+"); pass_punct("="); fail_punct("=");

	source = "321"; assert(peek_num(&source, NULL)); assert(source[0] == '3');
	source = "321"; assert(consume_num(&source, NULL)); assert(source[0] == '\0');

	source = "abc  "; assert(peek_ident(&source, NULL)); assert(source[0] == 'a');
	source = "abc  "; assert(consume_ident(&source, NULL)); assert(source[0] == ' ');
}
