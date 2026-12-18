#include "parse.h"

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>


static void skip_space(const char **str)
{
	while (isspace((*str)[0]))
		(*str)++;
}

static const char *keywords[] = {
	"dissasm", "else", "for", "if", "int", "graph", "print"
};

#define isalnumend(c) (isspace(c) || ispunct(c) || c == '\0')

bool match_keyword(const char **str, const char *keyword)
{
	skip_space(str);

	size_t len = 0;
	for (; len < strlen(keyword); len++)
		if (keyword[len] != (*str)[len])
			return false;

	if (isalnumend((*str)[len])) {
		*str += len;
		return true;
	}

	return false;
}

bool match_punct(const char **str, const char *punct)
{
	skip_space(str);

	size_t len = 0;
	for (; len < strlen(punct); len++)
		if (punct[len] != (*str)[len])
			return false;

	*str += len;

	return true;
}

bool match_num(const char **str, double *out_num)
{
	skip_space(str);

	char *end;
	*out_num = strtod(*str, &end);

	if (end != *str && isalnumend(*end)) {
		*str = end;
		return true;
	}

	return false;
}

bool match_ident(const char **str, uint64_t *out_len)
{
	skip_space(str);

	for (size_t i = 0; i < sizeof(keywords) / sizeof(char *); i++) {
		const char *keyword = keywords[i];

		size_t len;
		for (len = 0; len < strlen(keyword); len++)
			if (keyword[len] != (*str)[len])
				break;

		if (len == strlen(keyword) && isalnumend((*str)[len]))
			return false;
	}

	if (isdigit((*str)[0]))
		return false;

	size_t len = 0;
	for (; (*str)[len] && (isalnum((*str)[len]) || (*str)[len] == '_'); len++)
		;

	if (len > 0) {
		*str += len;
		*out_len = len;
		return true;
	}

	return false;
}
