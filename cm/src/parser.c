#include "../include/ast.h"
#include "../include/scanner.h"
#include "../include/parser.h"

#include "common.h"

#include <assert.h>
#include <stdlib.h>


#define ERR ((void *) -1)

#define remove_paren(...) __VA_ARGS__

#define unwrap_res(res, unwind) do { \
	if (!(res)) { remove_paren unwind; return ERR; }; \
} while (0)
#define unwrap_parse(parse_res, unwind) unwrap_res(parse_res != ERR, unwind)

#define new_stmt xmalloc(sizeof(struct stmt))
#define new_expr xmalloc(sizeof(struct expr))


enum op_precedence {
	OP_COMPARISON,
	OP_ADD,
	OP_MULT,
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
			unwrap_parse(next, (stmt_free(current)));

			if (next != NULL) {
				if (current == NULL) {
					current = next;
				} else {
					struct stmt *seq = new_stmt;

					seq->ty = STMT_SEQ;
					seq->seq.left = current;
					seq->seq.right = next;

					current = seq;
				}
			}
		}

		return current;
	}

	if (consume_keyword(s, "inspect")) {
		struct stmt *inspect = new_stmt;
		inspect->inspect.opt_stmt = NULL;

		inspect->ty = STMT_INSPECT;
		inspect->inspect.opt_stmt = parse_stmt(s);
		unwrap_parse(inspect->inspect.opt_stmt, (stmt_free(inspect)));

		return inspect;
	}

	if (consume_keyword(s, "if")) {
		struct stmt *if_ = new_stmt;
		if_->if_.cond = NULL;
		if_->if_.opt_body = NULL;

		if_->ty = STMT_IF;

		unwrap_res(consume_punct(s, "("), (stmt_free(if_)));
		if_->if_.cond = parse_expr(s);
		unwrap_parse(if_->if_.cond, (stmt_free(if_)));
		unwrap_res(consume_punct(s, ")"), (stmt_free(if_)));

		if_->if_.opt_body = parse_stmt(s);
		unwrap_parse(if_->if_.opt_body, (stmt_free(if_)));

		return if_;
	}

	if (consume_keyword(s, "print")) {
		struct stmt *print = new_stmt;
		print->print.value = NULL;

		print->ty = STMT_PRINT;

		print->print.value = parse_expr(s);
		unwrap_parse(print->print.value, (stmt_free(print)));
		unwrap_res(consume_punct(s, ";"), (stmt_free(print)));

		return print;
	}

	if (consume_keyword(s, "while")) {
		struct stmt *while_ = new_stmt;
		while_->while_.cond = NULL;
		while_->while_.opt_body = NULL;

		while_->ty = STMT_WHILE;

		unwrap_res(consume_punct(s, "("), (stmt_free(while_)));
		while_->while_.cond = parse_expr(s);
		unwrap_parse(while_->while_.cond, (stmt_free(while_)));
		unwrap_res(consume_punct(s, ")"), (stmt_free(while_)));

		while_->while_.opt_body = parse_stmt(s);
		unwrap_parse(while_->while_.opt_body, (stmt_free(while_)));

		return while_;
	}

	const char *asgn_var_name = *s;
	size_t asgn_var_name_len;
	if (consume_ident(s, &asgn_var_name_len)) {
		if (consume_punct(s, "=")) {
			struct expr *value = parse_expr(s);
			unwrap_parse(value, ());
			unwrap_res(consume_punct(s, ";"), (expr_free(value)));

			struct stmt *asgn = new_stmt;

			asgn->ty = STMT_ASGN;
			asgn->asgn.value = value;
			asgn->asgn.var_name = asgn_var_name;
			asgn->asgn.var_name_len = asgn_var_name_len;

			return asgn;
		} else {
			*s = asgn_var_name;
		}
	}

	struct expr *value = parse_expr(s);
	if (value != ERR && value != NULL) {
		unwrap_res(consume_punct(s, ";"), (expr_free(value)));

		struct stmt *expr_stmt = new_stmt;

		expr_stmt->ty = STMT_EXPR;
		expr_stmt->expr.value = value;

		return expr_stmt;
	}

	if (consume_punct(s, ";"))
		return NULL;

	return ERR;
}

static struct expr *parse_expr(const char **s)
{
	return parse_expr_binary_op(s, OP_COMPARISON);
}

static struct expr *parse_expr_binary_op(const char **s, enum op_precedence prec)
{
	const static char *op_str[3][7] = {
		[OP_COMPARISON] = { "==", "!=", "<", "<=", ">", ">=", NULL },
		[OP_ADD] = { "+", "-", NULL },
		[OP_MULT] = { "*", "/", "%", NULL },
	};

	const static int op_ty[3][6] = {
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
	};

	if (prec == OP_MULT + 1)
		return parse_expr_unary_op(s);

	struct expr *current = NULL;

	size_t op;
	do {
		struct expr *next = parse_expr_binary_op(s, prec + 1);
		unwrap_parse(next, (expr_free(current)));

		if (next != NULL) {
			if (current == NULL) {
				current = next;
			} else {
				struct expr *expr = new_expr;

				expr->ty = EXPR_BINARY_OP;
				expr->binary_op.ty = op_ty[prec][op];
				expr->binary_op.lhs = current;
				expr->binary_op.rhs = next;

				current = expr;
			}
		} else {
			break;
		}

		for (op = 0; op_str[prec][op] != NULL; op++)
			if (consume_punct(s, op_str[prec][op]))
				break;
	} while (op_str[prec][op] != 0);

	if (current != NULL)
		return current;

	return ERR;
}

static struct expr *parse_expr_unary_op(const char **s)
{
	if (consume_punct(s, "+"))
		return parse_expr_atom(s);

	if (consume_punct(s, "-")) {
		struct expr *value = parse_expr_unary_op(s);
		unwrap_parse(value, ());

		struct expr *expr = new_expr;

		expr->ty = EXPR_UNARY_OP;
		expr->unary_op.ty = EXPR_UNARY_OP_NEG;
		expr->unary_op.value = value;

		return expr;
	}

	if (consume_punct(s, "!")) {
		struct expr *value = parse_expr_unary_op(s);
		unwrap_parse(value, ());

		struct expr *expr = new_expr;

		expr->ty = EXPR_UNARY_OP;
		expr->unary_op.ty = EXPR_UNARY_OP_NOT;
		expr->unary_op.value = value;

		return expr;
	}

	return parse_expr_atom(s);
}

static struct expr *parse_expr_atom(const char **s)
{
	double num;
	size_t var_name_len;

	if (consume_punct(s, "(")) {
		struct expr *expr = parse_expr(s);

		unwrap_parse(expr, ());
		unwrap_res(consume_punct(s, ")"), (expr_free(expr)));

		return expr;
	}

	if (consume_num(s, &num)) {
		struct expr *expr = new_expr;

		expr->ty = EXPR_NUM;
		expr->num = num;

		return expr;
	}

	const char *var_name = *s;
	if (consume_ident(s, &var_name_len)) {
		struct expr *expr = new_expr;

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

