#ifndef CM_AST_H
#define CM_AST_H

#include <stddef.h>


struct stmt {
	enum stmt_ty {
		STMT_ASGN,
		STMT_DISASM,
		STMT_EXPR,
		STMT_GRAPH,
		STMT_IF,
		STMT_PRINT,
		STMT_SEQ,
		STMT_WHILE,
	} ty;

	union {
		struct {
			const char *var_name;
			size_t var_name_len;
			struct expr *value;
		} asgn;

		struct {
			struct stmt *opt_stmt;
		} disasm;

		struct {
			struct expr *value;
		} expr;

		struct {
			struct stmt *opt_stmt;
		} graph;

		struct {
			struct expr *cond;
			struct stmt *opt_body;
		} if_;

		struct {
			struct expr *value;
		} print;

		struct {
			struct stmt *left;
			struct stmt *right;
		} seq;

		struct {
			struct expr *cond;
			struct stmt *opt_body;
		} while_;
	};
};

struct expr {
	enum expr_ty {
		EXPR_BINARY_OP,
		EXPR_UNARY_OP,
		EXPR_NUM,
		EXPR_VAR,
	} ty;

	union {
		struct {
			enum {
				EXPR_BINARY_OP_ADD, EXPR_BINARY_OP_SUB,
				EXPR_BINARY_OP_MUL, EXPR_BINARY_OP_DIV,
				EXPR_BINARY_OP_POW,
				EXPR_BINARY_OP_MOD,

				EXPR_BINARY_OP_EQ, EXPR_BINARY_OP_NOTEQ,
				EXPR_BINARY_OP_LT, EXPR_BINARY_OP_LTEQ,
				EXPR_BINARY_OP_GT, EXPR_BINARY_OP_GTEQ,
			} ty;

			struct expr *lhs;
			struct expr *rhs;
		} binary_op;

		struct {
			enum {
				EXPR_UNARY_OP_NEG,
				EXPR_UNARY_OP_NOT,
			} ty;

			struct expr *value;
		} unary_op;

		double num;

		struct {
			const char *var_name;
			size_t var_name_len;
		} var;
	};
};


#endif
