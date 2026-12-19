#include "../include/ast.h"

#include <stdlib.h>


void stmt_free(struct stmt *stmt)
{
	if (stmt == NULL || stmt == (void *) -1)
		return;

	switch (stmt->ty) {
	case STMT_ASGN:
		expr_free(stmt->asgn.value);
		break;

	case STMT_EXPR:
		expr_free(stmt->expr.value);
		break;

	case STMT_IF:
		expr_free(stmt->if_.cond);
		stmt_free(stmt->if_.opt_body);
		break;

	case STMT_INSPECT:
		stmt_free(stmt->inspect.opt_stmt);
		break;

	case STMT_PRINT:
		expr_free(stmt->print.value);
		break;

	case STMT_SEQ:
		stmt_free(stmt->seq.left);
		stmt_free(stmt->seq.right);
		break;

	case STMT_WHILE:
		expr_free(stmt->while_.cond);
		stmt_free(stmt->while_.opt_body);
		break;
	}

	free(stmt);
}

void expr_free(struct expr *expr)
{
	if (expr == NULL || expr == (void *) -1)
		return;

	switch (expr->ty) {
	case EXPR_BINARY_OP:
		expr_free(expr->binary_op.lhs);
		expr_free(expr->binary_op.rhs);
		break;

	case EXPR_UNARY_OP:
		expr_free(expr->unary_op.value);
		break;

	case EXPR_NUM:
		break;

	case EXPR_VAR:
		break;
	}

	free(expr);
}
