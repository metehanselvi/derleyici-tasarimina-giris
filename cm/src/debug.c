/* fprintf_ast algorithması buradan alındı:
 * https://github.com/metwse/rdesc/blob/39a6b6708a42346559199ea20ac04481f88d6614/src/dump_cst.c */

#include "../include/ast.h"
#include "../include/debug.h"

#include <assert.h>
#include <stddef.h>
#include <stdio.h>


#define prologue \
	size_t this; \
	if (!parent_id) { \
		this = 1; \
	} else { \
		this = ++(*id_counter); \
		fprintf(out, "%zu--%zu;", parent_id, this); \
	} \
	fprintf(out, "%zu", this)

#define params FILE *out, size_t parent_id, size_t *id_counter
#define args out, this, id_counter

#define printf_node(fmt, ...) fprintf(out, "[label=\"" fmt "\"];", __VA_ARGS__)
#define print_node(label) fprintf(out, "[label=\"" label "\"];")


static void print_expr(const struct expr *expr, params)
{
	prologue;

	const char *binary_op_names[] = {
		"<add>", "<sub>", "<mul>", "<div>", "<pow>", "<mod>",
		"<eq>", "<noteq>", "<lt>", "<lteq>", "<gt>", "<gteq>",
	};

	const char *unary_op_names[] = {
		"<neg>", "<not>",
	};

	switch (expr->ty) {
	case EXPR_BINARY_OP:
		printf_node("%s", binary_op_names[expr->binary_op.ty]);
		print_expr(expr->binary_op.lhs, args);
		print_expr(expr->binary_op.rhs, args);
		break;

	case EXPR_UNARY_OP:
		printf_node("%s", unary_op_names[expr->unary_op.ty]);
		print_expr(expr->unary_op.value, args);
		break;

	case EXPR_NUM:
		printf_node("%g", expr->num);
		break;

	case EXPR_VAR:
		printf_node("%.*s",
			    (int) expr->var.var_name_len,
			    expr->var.var_name);
		break;
	}
}

static void print_stmt(const struct stmt *stmt, params)
{
	prologue;

	if (stmt == NULL) {
		print_node("[nop]");
		return;
	}

	switch (stmt->ty) {
	case STMT_ASGN:
		print_node("[asgn]");
		{
			parent_id = this;
			prologue;

			printf_node("%.*s",
					(int) stmt->asgn.var_name_len,
					stmt->asgn.var_name);
		}
		print_expr(stmt->asgn.value, args);
		break;

	case STMT_EXPR:
		print_node("[expr]");
		print_expr(stmt->expr.value, args);
		break;

	case STMT_IF:
		print_node("[if]");
		print_expr(stmt->if_.cond, args);
		print_stmt(stmt->if_.opt_body, args);
		break;

	case STMT_INSPECT:
		print_node("[inspect]");
		print_stmt(stmt->inspect.opt_stmt, args);
		break;

	case STMT_PRINT:
		print_node("[print]");
		print_expr(stmt->print.value, args);
		break;

	case STMT_SEQ:
		print_node("[seq]");
		print_stmt(stmt->seq.left, args);
		print_stmt(stmt->seq.right, args);
		break;

	case STMT_WHILE:
		print_node("[while]");
		print_expr(stmt->while_.cond, args);
		print_stmt(stmt->while_.opt_body, args);
		break;
	}
}

void fprint_ast(FILE *out, const struct stmt *stmt)
{
	size_t counter = 1;
	fprintf(out, "graph G{ranksep=0.5;node[shape=plaintext];");

	print_stmt(stmt, out, 0, &counter);
	fprintf(out, "}\n");
}
