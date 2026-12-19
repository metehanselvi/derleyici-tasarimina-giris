#include "../include/ast.h"
#include "../include/scanner.h"
#include "../include/parser.h"

#include "common.h"

#include <assert.h>
#include <stdlib.h>


#define ERR ((void *) -1)

/* todo: error handling */
#if 0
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
#endif


enum op_precedence {
	OP_COMPARISON,
	OP_ADD,
	OP_MULT,
	OP_POW,
};


static struct expr *parse_expr_binary_op(const char **s, enum op_precedence);
static struct expr *parse_expr_unary_op(const char **s);
static struct expr *parse_expr_atom(const char **s);
static struct expr *parse_expr(const char **s);
static struct stmt *parse_stmt(const char **s);


static struct stmt *parse_stmt(const char **s)
{
	if (consume_punct(s, "{")) {
		struct stmt *current = NULL;

		 while (!consume_punct(s, "}")) {
			struct stmt *next = parse_stmt(s);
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

	if (consume_keyword(s, "disasm")) {
		struct stmt *disasm = xmalloc(sizeof(struct stmt));
		disasm->ty = STMT_DISASM;
		disasm->disasm.opt_stmt = parse_stmt(s);
		assert(disasm->disasm.opt_stmt != ERR);

		return disasm;
	}

	if (consume_keyword(s, "graph")) {
		struct stmt *graph = xmalloc(sizeof(struct stmt));
		graph->ty = STMT_GRAPH;
		graph->graph.opt_stmt = parse_stmt(s);
		assert(graph->graph.opt_stmt != ERR);

		return graph;
	}

	if (consume_keyword(s, "if")) {
		struct stmt *if_ = xmalloc(sizeof(struct stmt));
		if_->ty = STMT_IF;

		assert(consume_punct(s, "("));
		if_->if_.cond = parse_expr(s);
		assert(if_->if_.cond != ERR);
		assert(consume_punct(s, ")"));

		if_->if_.opt_body = parse_stmt(s);
		assert(if_->if_.opt_body != ERR);

		return if_;
	}

	if (consume_keyword(s, "print")) {
		struct stmt *print = xmalloc(sizeof(struct stmt));
		print->ty = STMT_PRINT;
		print->print.value = parse_expr(s);
		assert(print->if_.opt_body != ERR);

		return print;
	}

	if (consume_keyword(s, "while")) {
		struct stmt *while_ = xmalloc(sizeof(struct stmt));
		while_->ty = STMT_WHILE;

		assert(consume_punct(s, "("));
		while_->while_.cond = parse_expr(s);
		assert(while_->if_.cond != ERR);
		assert(consume_punct(s, ")"));

		assert(while_->while_.cond != ERR);
		while_->while_.opt_body = parse_stmt(s);
		assert(while_->while_.opt_body != ERR);

		return while_;
	}

	/* TODO: expr statement */
	/* TODO: asgn statement */

	if (consume_punct(s, ";")) {
		return NULL;
	}

	return ERR;
}

static struct expr *parse_expr(const char **s)
{
	return parse_expr_binary_op(s, OP_COMPARISON);
}

static struct expr *parse_expr_binary_op(const char **s, enum op_precedence prec)
{
	const static char *op_str[4][6] = {
		[OP_COMPARISON] = { "==", "!=", "<", "<=", ">", ">=" },
		[OP_ADD] = { "+", "-" },
		[OP_MULT] = { "*", "/", "%" },
		[OP_POW] = { "**" }
	};

	const static int op_ty[4][6] = {
		[OP_COMPARISON] = {
			EXPR_BINARY_OP_EQ, EXPR_BINARY_OP_NOTEQ,
			EXPR_BINARY_OP_LT, EXPR_BINARY_OP_LTEQ,
			EXPR_BINARY_OP_GT, EXPR_BINARY_OP_GTEQ,
		},
		[OP_ADD] = {
			EXPR_BINARY_OP_ADD, EXPR_BINARY_OP_SUB,
		},
		[OP_MULT] = {
			EXPR_BINARY_OP_MUL, EXPR_BINARY_OP_DIV,
			EXPR_BINARY_OP_MOD,
		},
		[OP_POW] = {
			EXPR_BINARY_OP_POW,
		}
	};

	if (prec == OP_POW + 1)
		return parse_expr_unary_op(s);

	struct expr *rhs = NULL, *lhs = parse_expr_binary_op(s, prec + 1);
	assert(lhs != ERR);

	size_t op;
	for (op = 0; op_str[prec][op] != NULL; op++) {
		if (consume_punct(s, op_str[prec][op])) {
			rhs = parse_expr_binary_op(s, prec);
			assert(rhs != ERR);

			break;
		}
	}

	if (rhs == NULL) {
		return lhs;
	} else {
		struct expr *expr = xmalloc(sizeof(struct expr));
		expr->ty = EXPR_BINARY_OP;
		expr->binary_op.ty = op_ty[prec][op];
		expr->binary_op.lhs = lhs;
		expr->binary_op.rhs = rhs;

		return expr;
	}

	return ERR;
}

static struct expr *parse_expr_unary_op(const char **s)
{
	if (consume_punct(s, "+"))
		return parse_expr_atom(s);

	if (peek_punct(s, "-") || peek_punct(s, "!")) {
		struct expr *expr = xmalloc(sizeof(struct expr));
		expr->ty = EXPR_UNARY_OP;

		if (consume_punct(s, "-"))
			expr->unary_op.ty = EXPR_UNARY_OP_NEG;
		else if (consume_punct(s, "!"))
			expr->unary_op.ty = EXPR_UNARY_OP_NOT;

		expr->unary_op.value = parse_expr_unary_op(s);
		assert(expr->unary_op.value != NULL);

		return expr;
	}

	return parse_expr_atom(s);
}

static struct expr *parse_expr_atom(const char **s)
{
	double num;
	size_t var_name_len;

	if (consume_num(s, &num)) {
		struct expr *expr = xmalloc(sizeof(struct expr));
		expr->ty = EXPR_NUM;
		expr->num = num;
		return expr;
	}

	const char *var_name = *s;
	if (consume_ident(s, &var_name_len)) {
		struct expr *expr = xmalloc(sizeof(struct expr));
		expr->ty = EXPR_VAR;
		expr->var.var_name = var_name;
		expr->var.var_name_len = var_name_len;
		return expr;
	}

	return ERR;
}

struct stmt *parse(const char **s)
{
	return parse_stmt(s);
}

