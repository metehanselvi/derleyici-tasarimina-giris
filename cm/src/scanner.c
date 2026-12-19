#include "../include/scanner.h"

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>


#define isalnumend(c) (isspace(c) || (ispunct(c) && c != '_') || c == '\0')


static void skip_space(const char **s)
{
	while (isspace((*s)[0]))
		(*s)++;
}

static const char *keywords[] = {
	"else", "if", "inspect", "print", "while"
};

bool peek_keyword(const char **s, const char *keyword)
{
	skip_space(s);

	size_t len = 0;
	for (; len < strlen(keyword); len++)
		if (keyword[len] != (*s)[len])
			return false;

	if (isalnumend((*s)[len])) {
		return true;
	}

	return false;
}

bool consume_keyword(const char **s, const char *keyword)
{
	if (peek_keyword(s, keyword)) {
		*s += strlen(keyword);
		return true;
	}

	return false;
}

bool peek_punct(const char **s, const char *punct)
{
	skip_space(s);

	size_t len = 0;
	for (; len < strlen(punct); len++)
		if (punct[len] != (*s)[len])
			return false;

	return true;
}

bool consume_punct(const char **s, const char *punct)
{
	if (peek_punct(s, punct)) {
		*s += strlen(punct);
		return true;
	}

	return false;
}

bool peek_num(const char **s, double *out_num)
{
	skip_space(s);

	char *end;
	double result = strtod(*s, &end);
	if (out_num != NULL)
		*out_num = result;

	if (end != *s && isalnumend(*end)) {
		return true;
	}

	return false;
}

bool consume_num(const char **s, double *out_num)
{
	skip_space(s);

	char *end;
	double result = strtod(*s, &end);
	if (out_num != NULL)
		*out_num = result;

	if (end != *s && isalnumend(*end)) {
		*s = end;
		return true;
	}

	return false;
}

bool peek_ident(const char **s, size_t *out_len)
{
	skip_space(s);

	for (size_t i = 0; i < sizeof(keywords) / sizeof(char *); i++) {
		const char *keyword = keywords[i];

		size_t len;
		for (len = 0; len < strlen(keyword); len++)
			if (keyword[len] != (*s)[len])
				break;

		if (len == strlen(keyword) && isalnumend((*s)[len]))
			return false;
	}

	if (isdigit((*s)[0]))
		return false;

	size_t len = 0;
	for (; (*s)[len] && (isalnum((*s)[len]) || (*s)[len] == '_'); len++)
		;

	if (len > 0) {
		if (out_len != NULL)
			*out_len = len;
		return true;
	}

	return false;
}

bool consume_ident(const char **s, size_t *out_len)
{
	size_t len;
	if (peek_ident(s, &len)) {
		*s += len;
		if (out_len != NULL)
			*out_len = len;
		return true;
	}

	return false;
}
