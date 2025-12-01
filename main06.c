int atoi();
void* calloc();
void exit();
int getchar();
int isalnum();
int isalpha();
int isdigit();
int isspace();
void* malloc();
void* memcpy();
void* memset();
int printf();
int putchar();
int sprintf();
int strcmp();
char* strstr();
long strtol();

int fatal_error(char* msg) {
    printf("%s\n", msg);
    exit(1);
    return 0;
}

int read_all(char* buf) {
    int c;
    int n = 0;
    while ((c = getchar()) != -1) {
        buf[n] = c;
        n += 1;
    }
    return n;
}

#define TK_EOF        0

#define TK_ASSIGN     1
#define TK_BRACE_L    2
#define TK_BRACE_R    3
#define TK_BRACKET_L  4
#define TK_BRACKET_R  5
#define TK_EQ         6
#define TK_GE         7
#define TK_GT         8
#define TK_IDENT      9
#define TK_K_BREAK    10
#define TK_K_CHAR     11
#define TK_K_CONTINUE 12
#define TK_K_ELSE     13
#define TK_K_FOR      14
#define TK_K_IF       15
#define TK_K_INT      16
#define TK_K_LONG     17
#define TK_K_RETURN   18
#define TK_K_SIZEOF   19
#define TK_K_STRUCT   20
#define TK_K_VOID     21
#define TK_LE         22
#define TK_LT         23
#define TK_L_INT      24
#define TK_L_STR      25
#define TK_MINUS      26
#define TK_NE         27
#define TK_NOT        28
#define TK_PAREN_L    29
#define TK_PAREN_R    30
#define TK_PERCENT    31
#define TK_PLUS       32
#define TK_SEMICOLON  33
#define TK_SLASH      34
#define TK_STAR       35

struct Token {
    int kind;
    char* value;
    int len;
};

struct Token* tokenize(char* src, int len) {
    struct Token* tokens = calloc(1024*1024, sizeof(struct Token));
    struct Token* tok = tokens;
    int pos = 0;
    while (pos < len) {
        char c = src[pos];
        if (c == '(') {
            pos += 1;
            tok->kind = TK_PAREN_L;
            tok->value = src + pos - 1;
            tok->len = 1;
            tok += 1;
        } else if (c == ')') {
            pos += 1;
            tok->kind = TK_PAREN_R;
            tok->value = src + pos - 1;
            tok->len = 1;
            tok += 1;
        } else if (c == '{') {
            pos += 1;
            tok->kind = TK_BRACE_L;
            tok->value = src + pos - 1;
            tok->len = 1;
            tok += 1;
        } else if (c == '}') {
            pos += 1;
            tok->kind = TK_BRACE_R;
            tok->value = src + pos - 1;
            tok->len = 1;
            tok += 1;
        } else if (c == '[') {
            pos += 1;
            tok->kind = TK_BRACKET_L;
            tok->value = src + pos - 1;
            tok->len = 1;
            tok += 1;
        } else if (c == ']') {
            pos += 1;
            tok->kind = TK_BRACKET_R;
            tok->value = src + pos - 1;
            tok->len = 1;
            tok += 1;
        } else if (c == ';') {
            pos += 1;
            tok->kind = TK_SEMICOLON;
            tok->value = src + pos - 1;
            tok->len = 1;
            tok += 1;
        } else if (c == '+') {
            pos += 1;
            tok->kind = TK_PLUS;
            tok->value = src + pos - 1;
            tok->len = 1;
            tok += 1;
        } else if (c == '-') {
            pos += 1;
            tok->kind = TK_MINUS;
            tok->value = src + pos - 1;
            tok->len = 1;
            tok += 1;
        } else if (c == '*') {
            pos += 1;
            tok->kind = TK_STAR;
            tok->value = src + pos - 1;
            tok->len = 1;
            tok += 1;
        } else if (c == '/') {
            pos += 1;
            tok->kind = TK_SLASH;
            tok->value = src + pos - 1;
            tok->len = 1;
            tok += 1;
        } else if (c == '%') {
            pos += 1;
            tok->kind = TK_PERCENT;
            tok->value = src + pos - 1;
            tok->len = 1;
            tok += 1;
        } else if (c == '!') {
            pos += 1;
            if (src[pos] == '=') {
                pos += 1;
                tok->kind = TK_NE;
                tok->value = src + pos - 2;
                tok->len = 2;
                tok += 1;
            } else {
                tok->kind = TK_NOT;
                tok->value = src + pos - 1;
                tok->len = 1;
                tok += 1;
            }
        } else if (c == '=') {
            pos += 1;
            if (src[pos] == '=') {
                pos += 1;
                tok->kind = TK_EQ;
                tok->value = src + pos - 2;
                tok->len = 2;
                tok += 1;
            } else {
                tok->kind = TK_ASSIGN;
                tok->value = src + pos - 1;
                tok->len = 1;
                tok += 1;
            }
        } else if (c == '<') {
            pos += 1;
            if (src[pos] == '=') {
                pos += 1;
                tok->kind = TK_LE;
                tok->value = src + pos - 2;
                tok->len = 2;
                tok += 1;
            } else {
                tok->kind = TK_LT;
                tok->value = src + pos - 1;
                tok->len = 1;
                tok += 1;
            }
        } else if (c == '>') {
            pos += 1;
            if (src[pos] == '=') {
                pos += 1;
                tok->kind = TK_GE;
                tok->value = src + pos - 2;
                tok->len = 2;
                tok += 1;
            } else {
                tok->kind = TK_GT;
                tok->value = src + pos - 1;
                tok->len = 1;
                tok += 1;
            }
        } else if (isdigit(c)) {
            int start = pos;
            while (isdigit(src[pos])) {
                pos += 1;
            }
            tok->kind = TK_L_INT;
            tok->value = src + start;
            tok->len = pos - start;
            tok += 1;
        } else if (isalpha(c) || c == '_') {
            int start = pos;
            while (isalnum(src[pos]) || src[pos] == '_') {
                pos += 1;
            }
            int kind;
            if (strstr(src + start, "break") == src + start) {
                kind = TK_K_BREAK;
            } else if (strstr(src + start, "char") == src + start) {
                kind = TK_K_CHAR;
            } else if (strstr(src + start, "continue") == src + start) {
                kind = TK_K_CONTINUE;
            } else if (strstr(src + start, "else") == src + start) {
                kind = TK_K_ELSE;
            } else if (strstr(src + start, "for") == src + start) {
                kind = TK_K_FOR;
            } else if (strstr(src + start, "if") == src + start) {
                kind = TK_K_IF;
            } else if (strstr(src + start, "int") == src + start) {
                kind = TK_K_INT;
            } else if (strstr(src + start, "long") == src + start) {
                kind = TK_K_LONG;
            } else if (strstr(src + start, "return") == src + start) {
                kind = TK_K_RETURN;
            } else if (strstr(src + start, "sizeof") == src + start) {
                kind = TK_K_SIZEOF;
            } else if (strstr(src + start, "struct") == src + start) {
                kind = TK_K_STRUCT;
            } else {
                kind = TK_IDENT;
            }
            tok->kind = kind;
            tok->value = src + start;
            tok->len = pos - start;
            tok += 1;
        } else if (isspace(c)) {
            pos += 1;
        } else {
            char* buf = calloc(1024, sizeof(char));
            sprintf(buf, "unknown token char(%d)", c);
            fatal_error(buf);
        }
    }
    return tokens;
}

#define AST_UNKNOWN      0

#define AST_BLOCK        1
#define AST_BINARY_EXPR  2
#define AST_UNARY_EXPR   3
#define AST_FUNC_DECL    4
#define AST_FUNC_DEF     5
#define AST_INT_EXPR     6
#define AST_PROGRAM      7
#define AST_RETURN_STMT  8
#define AST_TYPE         9

#define node_next      next
#define node_last      last
#define node_expr      __n1
#define node_lhs       __n1
#define node_rhs       __n2
#define node_operand   __n1
#define node_body      __n3
#define node_int_value __i
#define node_op        __i

struct AstNode {
    int kind;
    int __i;
    struct AstNode* next;
    struct AstNode* last;
    char* name;
    struct AstNode* __n1;
    struct AstNode* __n2;
    struct AstNode* __n3;
};

struct Program {
    struct AstNode* funcs;
};

struct AstNode* ast_new(int kind) {
    struct AstNode* ast = calloc(1, sizeof(struct AstNode));
    ast->kind = kind;
    return ast;
}

struct AstNode* ast_new_list(int kind) {
    if (kind != AST_PROGRAM && kind != AST_BLOCK) {
        fatal_error("ast_new_list: non-list ast");
    }
    struct AstNode* ast = ast_new(kind);
    ast->node_last = ast;
    return ast;
}

struct AstNode* ast_new_unary_expr(int op, struct AstNode* operand) {
    struct AstNode* e = ast_new(AST_UNARY_EXPR);
    e->node_op = op;
    e->node_operand = operand;
    return e;
}

struct AstNode* ast_new_binary_expr(int op, struct AstNode* lhs, struct AstNode* rhs) {
    struct AstNode* e = ast_new(AST_BINARY_EXPR);
    e->node_op = op;
    e->node_lhs = lhs;
    e->node_rhs = rhs;
    return e;
}

struct AstNode* ast_new_int(int v) {
    struct AstNode* e = ast_new(AST_INT_EXPR);
    e->node_int_value = v;
    return e;
}

struct Parser {
    struct Token* tokens;
    int pos;
};

struct Parser* parser_new(struct Token* tokens) {
    struct Parser* p = calloc(1, sizeof(struct Parser));
    p->tokens = tokens;
    return p;
}

struct Token* peek_token(struct Parser* p) {
    return p->tokens + p->pos;
}

struct Token* next_token(struct Parser* p) {
    p->pos += 1;
    return p->tokens + p->pos - 1;
}

int eof(struct Parser* p) {
    return peek_token(p)->kind != TK_EOF;
}

struct Token* expect(struct Parser*p, int expected) {
    struct Token* t = next_token(p);
    if (t->kind == expected) {
        return t;
    }

    char buf[1024];
    sprintf(buf, "expected %d, but got %d", expected, t->kind);
    fatal_error(buf);
}

struct AstNode* parse_expr(struct Parser* p);

struct AstNode* parse_primary_expr(struct Parser* p) {
    struct Token* t = next_token(p);
    if (t->kind == TK_L_INT) {
        char buf[1024];
        memcpy(buf, t->value, t->len);
        buf[t->len] = 0;
        return ast_new_int(atoi(buf));
    } else if (t->kind == TK_PAREN_L) {
        struct AstNode* e = parse_expr(p);
        expect(p, TK_PAREN_R);
        return e;
    } else {
        fatal_error("parse_expr");
    }
}

struct AstNode* parse_prefix_expr(struct Parser* p) {
    int op = peek_token(p)->kind;
    if (op == TK_MINUS) {
        next_token(p);
        struct AstNode* operand = parse_prefix_expr(p);
        return ast_new_binary_expr(op, ast_new_int(0), operand);
    }
    return parse_primary_expr(p);
}

struct AstNode* parse_multiplicative_expr(struct Parser* p) {
    struct AstNode* lhs = parse_prefix_expr(p);
    while (1) {
        int op = peek_token(p)->kind;
        if (op == TK_STAR || op == TK_SLASH || op == TK_PERCENT) {
            next_token(p);
            struct AstNode* rhs = parse_prefix_expr(p);
            lhs = ast_new_binary_expr(op, lhs, rhs);
        } else {
            break;
        }
    }
    return lhs;
}

struct AstNode* parse_additive_expr(struct Parser* p) {
    struct AstNode* lhs = parse_multiplicative_expr(p);
    while (1) {
        int op = peek_token(p)->kind;
        if (op == TK_PLUS || op == TK_MINUS) {
            next_token(p);
            struct AstNode* rhs = parse_multiplicative_expr(p);
            lhs = ast_new_binary_expr(op, lhs, rhs);
        } else {
            break;
        }
    }
    return lhs;
}

struct AstNode* parse_comparative_expr(struct Parser* p) {
    struct AstNode* lhs = parse_additive_expr(p);
    while (1) {
        int op = peek_token(p)->kind;
        if (op == TK_LT || op == TK_LE) {
            next_token(p);
            struct AstNode* rhs = parse_additive_expr(p);
            lhs = ast_new_binary_expr(op, lhs, rhs);
        } else if (op == TK_GT) {
            next_token(p);
            struct AstNode* rhs = parse_additive_expr(p);
            lhs = ast_new_binary_expr(TK_LT, rhs, lhs);
        } else if (op == TK_GE) {
            next_token(p);
            struct AstNode* rhs = parse_additive_expr(p);
            lhs = ast_new_binary_expr(TK_GE, rhs, lhs);
        } else {
            break;
        }
    }
    return lhs;
}

struct AstNode* parse_equality_expr(struct Parser* p) {
    struct AstNode* lhs = parse_comparative_expr(p);
    while (1) {
        int op = peek_token(p)->kind;
        if (op == TK_EQ || op == TK_NE) {
            next_token(p);
            struct AstNode* rhs = parse_comparative_expr(p);
            lhs = ast_new_binary_expr(op, lhs, rhs);
        } else {
            break;
        }
    }
    return lhs;
}

struct AstNode* parse_expr(struct Parser* p) {
    return parse_equality_expr(p);
}

struct AstNode* parse_return_stmt(struct Parser* p) {
    expect(p, TK_K_RETURN);
    struct AstNode* expr = parse_expr(p);
    expect(p, TK_SEMICOLON);

    struct AstNode* ret = ast_new(AST_RETURN_STMT);
    ret->node_expr = expr;
    return ret;
}

struct AstNode* parse_stmt(struct Parser* p) {
    struct Token* t = peek_token(p);
    if (t->kind == TK_K_RETURN) {
        return parse_return_stmt(p);
    } else {
        fatal_error("parse_stmt");
    }
}

struct AstNode* parse_block_stmt(struct Parser* p) {
    struct AstNode* list = ast_new_list(AST_BLOCK);
    expect(p, TK_BRACE_L);
    while (peek_token(p)->kind != TK_BRACE_R) {
        struct AstNode* n = parse_stmt(p);
        list->node_last->node_next = n;
        list->node_last = n;
    }
    expect(p, TK_BRACE_R);
    return list;
}

struct AstNode* parse_func_decl_or_def(struct Parser* p) {
    struct Token* t = peek_token(p);
    if (t->kind == TK_K_INT) {
        next_token(p);
        struct Token* name = expect(p, TK_IDENT);
        expect(p, TK_PAREN_L);
        expect(p, TK_PAREN_R);
        struct AstNode* body = parse_block_stmt(p);
        struct AstNode* func = ast_new(AST_FUNC_DEF);
        func->name = name->value;
        func->node_body = body;
        return func;
    } else {
        fatal_error("parse_func_decl_or_def: expect type");
    }
}

struct AstNode* parse_toplevel(struct Parser* p) {
    return parse_func_decl_or_def(p);
}

struct Program* parse(struct Parser* p) {
    struct AstNode* list = ast_new_list(AST_PROGRAM);
    while (eof(p)) {
        struct AstNode* n = parse_toplevel(p);
        if (n->kind != AST_FUNC_DEF) {
            continue;
        }
        list->node_last->node_next = n;
        list->node_last = n;
    }
    struct Program* prog = calloc(1, sizeof(struct Program));
    prog->funcs = list;
    return prog;
}

struct CodeGen {
};

struct CodeGen* codegen_new() {
    struct CodeGen* g = calloc(1, sizeof(struct CodeGen));
    return g;
}

void assert_ast_kind(struct AstNode* ast, int kind) {
    if (ast->kind != kind) {
        char buf[1024];
        sprintf(buf, "invalid ast kind: expected %d, but got %d", kind, ast->kind);
        fatal_error(buf);
    }
}

void gen_expr(struct CodeGen* g, struct AstNode* ast);

void gen_int_lit_expr(struct CodeGen* g, struct AstNode* ast) {
    assert_ast_kind(ast, AST_INT_EXPR);
    printf("  push %d\n", ast->node_int_value);
}

void gen_unary_expr(struct CodeGen* g, struct AstNode* ast) {
    fatal_error("gen_unary_expr: unimplemented");
}

void gen_binary_expr(struct CodeGen* g, struct AstNode* ast) {
    gen_expr(g, ast->node_lhs);
    gen_expr(g, ast->node_rhs);
    printf("  pop rdi\n");
    printf("  pop rax\n");
    if (ast->node_op == TK_PLUS) {
        printf("  add rax, rdi\n");
    } else if (ast->node_op == TK_MINUS) {
        printf("  sub rax, rdi\n");
    } else if (ast->node_op == TK_STAR) {
        printf("  imul rax, rdi\n");
    } else if (ast->node_op == TK_SLASH) {
        printf("  cqo\n");
        printf("  idiv rdi\n");
    } else if (ast->node_op == TK_PERCENT) {
        printf("  cqo\n");
        printf("  idiv rdi\n");
        printf("  mov rax, rdx\n");
    } else if (ast->node_op == TK_EQ) {
        printf("  cmp rax, rdi\n");
        printf("  sete al\n");
        printf("  movzb rax, al\n");
    } else if (ast->node_op == TK_NE) {
        printf("  cmp rax, rdi\n");
        printf("  setne al\n");
        printf("  movzb rax, al\n");
    } else if (ast->node_op == TK_LT) {
        printf("  cmp rax, rdi\n");
        printf("  setl al\n");
        printf("  movzb rax, al\n");
    } else if (ast->node_op == TK_LE) {
        printf("  cmp rax, rdi\n");
        printf("  setle al\n");
        printf("  movzb rax, al\n");
    } else {
        fatal_error("gen_binary_expr: unknown op");
    }
    printf("  push rax\n");
}

void gen_expr(struct CodeGen* g, struct AstNode* ast) {
    if (ast->kind == AST_INT_EXPR) {
        gen_int_lit_expr(g, ast);
    } else if (ast->kind == AST_UNARY_EXPR) {
        gen_unary_expr(g, ast);
    } else if (ast->kind == AST_BINARY_EXPR) {
        gen_binary_expr(g, ast);
    } else {
        fatal_error("gen_expr: unknown expr");
    }
}

void gen_return_stmt(struct CodeGen* g, struct AstNode* ast) {
    assert_ast_kind(ast, AST_RETURN_STMT);
    gen_expr(g, ast->node_expr);
    printf("  pop rax\n");
    printf("  ret\n");
}

void gen_block_stmt(struct CodeGen* g, struct AstNode* ast) {
    assert_ast_kind(ast, AST_BLOCK);
    gen_return_stmt(g, ast->node_next);
}

void gen_stmt(struct CodeGen* g, struct AstNode* ast) {
    gen_block_stmt(g, ast);
}

void gen_func(struct CodeGen* g, struct AstNode* ast) {
    assert_ast_kind(ast, AST_FUNC_DEF);
    gen_stmt(g, ast->node_body);
    printf("  ret\n");
}

void gen(struct CodeGen* g, struct Program* prog) {
    printf(".intel_syntax noprefix\n\n");
    printf(".globl main\n");
    printf("main:\n");
    assert_ast_kind(prog->funcs, AST_PROGRAM);
    gen_func(g, prog->funcs->node_next);
}

int main() {
    char source[1024*1024];
    memset(source, 0, sizeof(source));
    int source_len = read_all(source);
    struct Token* tokens = tokenize(source, source_len);

    // for (int i = 0; tokens[i].kind != TK_EOF; i++) {
    //     for (int j = 0; j < tokens[i].len; j++) {
    //         putchar(tokens[i].value[j]);
    //     }
    //     printf("\n");
    // }

    struct Parser* parser = parser_new(tokens);
    struct Program* prog = parse(parser);

    struct CodeGen* code_generator = codegen_new();
    gen(code_generator, prog);

    return 0;
}
