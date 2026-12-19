#include "../include/ast.h"
#include "../include/scanner.h"
#include "../include/parser.h"

#include "common.h"

#include <assert.h>
#include <stdlib.h>


#define ERR ((void *) -1)

#define remove_paren(...) __VA_ARGS__

#define expect(result, free_list) do { \
	void *arr[] = remove_paren free_list; \
	if (result) { \
		for (size_t i = 0; i < sizeof(arr) / sizeof(void *); i++) \
			if (arr[i]) \
				free(arr[i]); \
	} \
} while (0)
#define unwrap_parse(result, free_list) expect(result != ERR, free_list)


static struct expr *parse_expr(const char **str);
static struct stmt *parse_stmt(const char **str);

static struct stmt *parse_stmt(const char **str)
{
	if (consume_punct(str, "{")) {
		struct stmt *current = NULL;

		 while (!consume_punct(str, "}")) {
			struct stmt *next = parse_stmt(str);
			assert(next != ERR);

			if (next != NULL) {
				if (current == NULL) {
					current = next;
				} else {
					struct stmt *seq =
						xmalloc(sizeof(struct stmt));
					seq->ty = STMT_SEQ;
					seq->seq.left = current;
					seq->seq.right = next;

					current = seq;
				}
			}
		}

		return current;
	}

	if (consume_keyword(str, "disasm")) {
		struct stmt *disasm = xmalloc(sizeof(struct stmt));
		disasm->ty = STMT_DISASM;
		disasm->disasm.opt_stmt = parse_stmt(str);
		assert(disasm->disasm.opt_stmt != ERR);

		return disasm;
	}

	if (consume_keyword(str, "graph")) {
		struct stmt *graph = xmalloc(sizeof(struct stmt));
		graph->ty = STMT_GRAPH;
		graph->graph.opt_stmt = parse_stmt(str);
		assert(graph->graph.opt_stmt != ERR);

		return graph;
	}

	if (consume_keyword(str, "if")) {
		struct stmt *if_ = xmalloc(sizeof(struct stmt));
		if_->ty = STMT_IF;
		if_->if_.cond = parse_expr(str);
		assert(if_->if_.cond != ERR);
		if_->if_.opt_body = parse_stmt(str);
		assert(if_->if_.opt_body != ERR);

		return if_;
	}

	if (consume_keyword(str, "print")) {
		struct stmt *print = xmalloc(sizeof(struct stmt));
		print->ty = STMT_PRINT;
		print->print.value = parse_expr(str);
		assert(print->if_.opt_body != ERR);

		return print;
	}

	if (consume_keyword(str, "while")) {
		struct stmt *while_ = xmalloc(sizeof(struct stmt));
		while_->ty = STMT_WHILE;
		while_->while_.cond = parse_expr(str);
		assert(while_->while_.cond != ERR);
		while_->while_.opt_body = parse_stmt(str);
		assert(while_->while_.opt_body != ERR);

		return while_;
	}

	if (consume_punct(str, ";")) {
		return NULL;
	}

	// if (consume_punct(str, "=")) {}
	// struct expr *expr = parse_expr(str);

	return ERR;
}

static struct expr *parse_expr(const char **str)
{
	return ERR;
}


struct stmt *parse(const char **str)
{
	return parse_stmt(str);
}

