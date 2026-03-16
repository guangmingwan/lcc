/*
 * lpp_preproc.c - LavaX Preprocessor Core Implementation
 * 
 * Based on Tiny C Compiler (tccpp.c)
 * Copyright (c) 2001-2004 Fabrice Bellard
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 */

#include <ctype.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "lpp.h"
#include "lpp_tok.h"

/* O_BINARY is not needed on POSIX systems */
#ifndef O_BINARY
#define O_BINARY 0
#endif

/* Character classification macros */
#define IS_ID_CHAR(c)  (isidnum_table[(c) - CH_EOF] & IS_ID)
#define IS_NUM_CHAR(c) (isidnum_table[(c) - CH_EOF] & IS_NUM)
#define IS_SPC_CHAR(c) (isidnum_table[(c) - CH_EOF] & IS_SPC)

#define IS_IDENT_CHAR(c) ((c) == '_' || isalnum((unsigned char)(c)))

/* Keyword string for token allocation (used during initialization) */
extern const char *lpp_keyword_strings[];

/* Two-character token table */
static const unsigned char tok_two_chars[] = {
    '<', '=', TOK_LE,
    '>', '=', TOK_GE,
    '!', '=', TOK_NE,
    '&', '&', TOK_LAND,
    '|', '|', TOK_LOR,
    '+', '+', TOK_INC,
    '-', '-', TOK_DEC,
    '=', '=', TOK_EQ,
    '<', '<', TOK_SHL,
    '>', '>', TOK_SAR,
    '+', '=', TOK_A_ADD,
    '-', '=', TOK_A_SUB,
    '*', '=', TOK_A_MUL,
    '/', '=', TOK_A_DIV,
    '%', '=', TOK_A_MOD,
    '&', '=', TOK_A_AND,
    '^', '=', TOK_A_XOR,
    '|', '=', TOK_A_OR,
    '-', '>', TOK_ARROW,
    '.', '.', TOK_TWODOTS,
    '#', '#', TOK_TWOSHARPS,
    0
};

/* Macro stack */
static TokenString *macro_stack = NULL;

/* Preprocessor counter for __COUNTER__ */
static int pp_counter = 0;

/* Token buffer */
static char token_buf[STRING_MAX_SIZE + 1];

/*------------------------------------------------------------
 * Macro Expansion
 *------------------------------------------------------------*/

/* Forward declarations */
static Sym *define_find(int v);

/* Push macro tokens onto the macro stack */
static void push_macro_tokens(int *macro_tokens)
{
    TokenString *s;
    int i;

    if (!macro_tokens)
        return;

    if (!macro_stack) {
        s = tok_str_alloc();
        s->prev = NULL;
    } else {
        s = tok_str_alloc();
        s->prev = macro_stack;
    }
    macro_stack = s;

    /* Copy characters from macro definition */
    for (i = 0; macro_tokens[i]; i++) {
        tok_str_add(s, macro_tokens[i]);
    }
}

/* Push macro body onto stack WITHOUT nested macro expansion */
/* Nested macros will be expanded when popping from the stack */
static void push_macro_body_expanded(int *body)
{
    TokenString *stack;
    int i;

    if (!body || !*body)
        return;

    stack = tok_str_alloc();
    stack->prev = macro_stack;
    macro_stack = stack;


    /* Copy body characters directly */
    i = 0;
    while (body[i]) {
        tok_str_add(macro_stack, body[i]);
        i++;
    }
}

/* Expand function-like macro with argument substitution */
static void expand_function_macro(Sym *s)
{
    int *body = s->d;
    Sym *params = s->next;  /* Parameter list */
    int arg_count = 0;
    int paren_depth;
    int i;
    
    /* Skip whitespace to find opening parenthesis */
    while (*file->buf_ptr == ' ' || *file->buf_ptr == '\t')
        file->buf_ptr++;
    
    if (*file->buf_ptr != '(') {
        /* Not a macro call, just push the body as-is */
        push_macro_body_expanded(body);
        return;
    }
    
    file->buf_ptr++;  /* Skip '(' */
    
    /* For now, skip arguments - simplified implementation */
    paren_depth = 1;
    while (paren_depth > 0 && *file->buf_ptr != CH_EOF) {
        if (*file->buf_ptr == '(') {
            paren_depth++;
        } else if (*file->buf_ptr == ')') {
            paren_depth--;
        }
        file->buf_ptr++;
    }
    
    /* Push macro body */
    push_macro_body_expanded(body);
}

/* Check if current token is a macro and expand it */
static int macro_expand(void)
{
    Sym *s;
    int *p;

    if (tok < TOK_IDENT)
        return 0;

    s = define_find(tok);
    if (!s)
        return 0;

    /* Found macro definition - expand it */
    if (s->d && s->d[0]) {
        p = s->d;
        if (*p) {
            /* Check if this is a function-like macro */
            if (s->var_type == MACRO_FUNC) {
                /* Function-like macro - expand with argument substitution */
                expand_function_macro(s);
            } else {
                /* Object-like macro - push entire macro body onto stack */
                push_macro_body_expanded(p);
            }
            /* Clear current token - it will be replaced by macro body */
            tok = 0;
            return 1;
        }
    }

    return 0;
}

/*------------------------------------------------------------
 * File Buffer Operations
 *------------------------------------------------------------*/

static long total_bytes = 0;

/* Handle end of buffer */
static int handle_eob(void)
{
    BufferedFile *bf = file;
    int len;


    if (bf->buf_ptr >= bf->buf_end) {
        if (bf->fd >= 0) {
            len = read(bf->fd, bf->buffer, IO_BUF_SIZE);
            if (len < 0)
                len = 0;
        } else {
            len = 0;
        }
        total_bytes += len;
        bf->buf_ptr = bf->buffer;
        bf->buf_end = bf->buffer + len;
        *bf->buf_end = CH_EOB;
    }
    if (bf->buf_ptr < bf->buf_end) {
        return bf->buf_ptr[0];
    } else {
        bf->buf_ptr = bf->buf_end;
        return CH_EOF;
    }
}

/* Read next character */
static int next_c(void)
{
    int ch = *++file->buf_ptr;
    if (ch == CH_EOB && file->buf_ptr >= file->buf_end)
        ch = handle_eob();
    return ch;
}

/* Handle stray backslash */
static int handle_stray_noerror(int err)
{
    int ch;
    while ((ch = next_c()) == '\\') {
        ch = next_c();
        if (ch == '\n') {
            file->line_num++;
        } else {
            if (ch == '\r') {
                ch = next_c();
                if (ch != '\n') {
                    *--file->buf_ptr = '\r';
                    return '\\';
                }
                file->line_num++;
            } else {
                if (err)
                    lpp_error("stray '\\' in program");
                return *--file->buf_ptr = '\\';
            }
        }
    }
    return ch;
}

#define ninp() handle_stray_noerror(0)

/* Handle stray with position pointer */
static int handle_stray(uint8_t **p)
{
    int c;
    file->buf_ptr = *p - 1;
    c = handle_stray_noerror(!(parse_flags & PARSE_FLAG_ACCEPT_STRAYS));
    *p = file->buf_ptr;
    return c;
}

#define PEEKC(c, p) do { \
    p++; \
    if (p >= file->buf_end) { \
        c = handle_eob(); \
        p = file->buf_ptr; \
    } else { \
        c = *p; \
    } \
    if (c == '\\') \
        c = handle_stray(&p); \
} while(0)

/* Skip spaces */
static int skip_spaces(void)
{
    int ch;
    --file->buf_ptr;
    do {
        ch = ninp();
    } while (IS_SPC_CHAR(ch));
    return ch;
}

/*------------------------------------------------------------
 * Comment Parsing
 *------------------------------------------------------------*/

static int handle_bs(uint8_t **p)
{
    int c;
    file->buf_ptr = *p - 1;
    c = ninp();
    *p = file->buf_ptr;
    return c;
}
static uint8_t *parse_line_comment(uint8_t *p)
{
    int c;
    for (;;) {
        for (;;) {
            c = *++p;
            if (c == '\n' || c == '\\')
                break;
            c = *++p;
            if (c == '\n' || c == '\\')
                break;
        }
        if (c == '\n')
            break;
        c = handle_bs(&p);
        if (c == CH_EOF)
            break;
        if (c != '\\') {
            p--;  /* reprocess */
            continue;
        }
    }
    return p;
}

/* Parse block comment */
static uint8_t *parse_comment(uint8_t *p)
{
    int c;
    for (;;) {
        for (;;) {
            c = *++p;
            if (c == '\n' || c == '*' || c == '\\')
                break;
            c = *++p;
            if (c == '\n' || c == '*' || c == '\\')
                break;
        }
        if (c == '\n') {
            file->line_num++;
        } else if (c == '*') {
            do {
                c = *++p;
            } while (c == '*');
            if (c == '\\')
                c = handle_bs(&p);
            if (c == '/')
                break;
            if (c == CH_EOF)
                lpp_error("unexpected end of file in comment");
        } else {
            c = handle_bs(&p);
            if (c == CH_EOF)
                lpp_error("unexpected end of file in comment");
        }
    }
    return p + 1;
}

/*------------------------------------------------------------
 * String Parsing
 *------------------------------------------------------------*/

static uint8_t *parse_pp_string(uint8_t *p, int sep, CString *str)
{
    int c;
    for (;;) {
        c = *++p;
        if (c == sep) {
            break;
        } else if (c == '\\') {
            c = handle_bs(&p);
            if (c == CH_EOF) {
                lpp_error("missing terminating %c character", sep);
            } else if (c == '\\') {
                if (str)
                    cstr_ccat(str, c);
                c = *++p;
                if (c == '\\') {
                    c = handle_bs(&p);
                    if (c == CH_EOF)
                        lpp_error("missing terminating %c character", sep);
                }
                if (str)
                    cstr_ccat(str, c);
            } else {
                p--;  /* reprocess */
            }
        } else if (c == '\n') {
            lpp_error("missing terminating %c character", sep);
        } else {
            if (str)
                cstr_ccat(str, c);
        }
    }
    return p + 1;
}

/*------------------------------------------------------------
 * Number Parsing
 *------------------------------------------------------------*/

static void parse_number(const char *p)
{
    /* TODO: Implement full number parsing */
    int b = 10, c;
    
    cstr_reset(&tokcstr);
    
    if (*p == '0') {
        p++;
        if (*p == 'x' || *p == 'X') {
            b = 16;
            p++;
        } else if (*p == 'b' || *p == 'B') {
            b = 2;
            p++;
        } else {
            b = 8;
        }
    }
    
    while (*p) {
        cstr_ccat(&tokcstr, *p++);
    }
    cstr_ccat(&tokcstr, '\0');
    
    tok = TOK_PPNUM;
    tokc.str.size = tokcstr.size;
    tokc.str.data = tokcstr.data;
}

/*------------------------------------------------------------
 * Token Next (without macro expansion)
 *------------------------------------------------------------*/

static void next_nomacro(void)
{
    int t, c;
    uint8_t *p, *p1;
    const unsigned char *q;

    p = file->buf_ptr;

    /* Check if buffer needs to be filled */
    if (p >= file->buf_end) {
        c = handle_eob();
        if (c == CH_EOF) {
            tok = TOK_EOF;
            return;
        }
        p = file->buf_ptr;
    }
    
redo_no_start:
    /* Check buffer boundary */
    if (p >= file->buf_end) {
        c = handle_eob();
        if (c == CH_EOF) {
            tok = TOK_EOF;
            file->buf_ptr = p;
            return;
        }
        p = file->buf_ptr;
    }
    c = *p;

    /* Return all whitespace characters as tokens */
    switch (c) {
    case ' ':
    case '\t':
    case '\f':
    case '\v':
    case '\r':
        tok = c;
        p++;
        file->buf_ptr = p;
        return;

    case '\n':
        file->line_num++;
        tok_flags |= TOK_FLAG_BOL;
        tok = c;
        p++;
        file->buf_ptr = p;
        return;
        
    case '\\':
        c = handle_stray(&p);
        if (c == '\\') {
            file->buf_ptr = p;  /* Update buf_ptr */
            goto redo_no_start;
        }
        /* fall through to handle the character */
        break;
    }
    
    /* Check for comments */
    if (c == '/') {
        PEEKC(c, p);
        if (c == '*') {
            p = parse_comment(p);
            file->buf_ptr = p;
            tok = ' ';
            return;
        } else if (c == '/') {
            p = parse_line_comment(p);
            file->buf_ptr = p;
            tok = ' ';
            return;
        } else {
            tok = '/';
            file->buf_ptr = p;
            return;
        }
    }
    
    /* Handle strings */
    if (c == '\"' || c == '\'') {
        int sep = c;
        cstr_reset(&tokcstr);
        p = parse_pp_string(p, sep, &tokcstr);
        tok = (sep == '\"') ? TOK_STR : TOK_CCHAR;
        tokc.str.size = tokcstr.size;
        tokc.str.data = tokcstr.data;
        file->buf_ptr = p;
        return;
    }
    
    /* Check for identifiers and keywords */
    if (IS_ID_CHAR(c) || c == 'L') {
        /* Check for L'x' or L"..." */
        if (c == 'L') {
            uint8_t *p1 = p + 1;
            if (*p1 == '\'' || *p1 == '\"') {
                p++;
                c = *p1;
                cstr_reset(&tokcstr);
                p = parse_pp_string(p1, c, &tokcstr);
                tok = (c == '\"') ? TOK_LSTR : TOK_LCHAR;
                tokc.str.size = tokcstr.size;
                tokc.str.data = tokcstr.data;
                file->buf_ptr = p;
                return;
            }
        }

        /* Identifier - scan identifier characters (IS_ID | IS_NUM) */
        p1 = p;
        while (1) {
            p++;
            c = *p;
            if (c == '\\') {
                /* Handle stray backslash in identifier */
                c = handle_stray(&p);
                if (c == '\\')
                    break;
            }
            if (!(isidnum_table[c - CH_EOF] & (IS_ID | IS_NUM)))
                break;
        }

        t = tok_alloc((const char *)p1, p - p1)->tok;
        file->buf_ptr = p;
        tok = t;
        return;
    }

    /* Check for numbers */
    if (IS_NUM_CHAR(c)) {
        int t = c;
        p++;
        c = *p;
        /* after the first digit, accept digits, alpha, '.' or sign if
           prefixed by 'eEpP' */
        cstr_reset(&tokcstr);
        for(;;) {
            cstr_ccat(&tokcstr, t);
            if (!((isidnum_table[c - CH_EOF] & (IS_ID|IS_NUM))
                  || c == '.'
                  || ((c == '+' || c == '-')
                      && ((t == 'e' || t == 'E') || t == 'p' || t == 'P'))))
                break;
            t = c;
            p++;
            c = *p;
        }
        /* We add a trailing '\0' to ease parsing */
        cstr_ccat(&tokcstr, '\0');
        tokc.str.size = tokcstr.size;
        tokc.str.data = tokcstr.data;
        tok = TOK_PPNUM;
        file->buf_ptr = p;
        return;
    }
    
    /* Check for two-character tokens */
    q = tok_two_chars;
    while (*q) {
        if (q[0] == c && q[1] == p[1]) {
            tok = q[2];
            file->buf_ptr = p + 2;
            return;
        }
        q += 3;
    }
    
    /* Single character token */
    tok = c;
    file->buf_ptr = p + 1;
}

/*------------------------------------------------------------
 * Macro Operations
 *------------------------------------------------------------*/

/* Find a macro definition */
static Sym *define_find(int v)
{
    TokenSym *ts;

    if (v >= SYM_FIRST_ANOM) {
        /* Ordinary identifier - find TokenSym from hash table */
        int j;
        for (ts = NULL, j = 0; j < TOK_HASH_SIZE; j++) {
            TokenSym *t;
            for (t = hash_ident[j]; t != NULL; t = t->hash_next) {
                if (t->tok == v) {
                    ts = t;
                    break;
                }
            }
            if (ts) break;
        }
        if (!ts) return NULL;
    } else if (v > TOK_IDENT && v <= TOK_SIZEOF) {
        /* Keyword */
        ts = table_ident[v - TOK_IDENT];
    } else {
        return NULL;
    }

    return ts ? ts->sym_define : NULL;
}

/* Free a macro definition */
static void define_free(Sym *sym)
{
    if (!sym)
        return;
    tok_str_free_str(sym->d);
    lpp_free(sym);
}

/* Push a new macro definition */
static Sym *define_push(int v, int macro_type, int *str, Sym *first_arg)
{
    Sym *s, *o;
    TokenSym *ts;

    if (v >= SYM_FIRST_ANOM) {
        /* Ordinary identifier - find TokenSym from hash table */
        int j;
        for (ts = NULL, j = 0; j < TOK_HASH_SIZE; j++) {
            TokenSym *t;
            for (t = hash_ident[j]; t != NULL; t = t->hash_next) {
                if (t->tok == v) {
                    ts = t;
                    break;
                }
            }
            if (ts) break;
        }
        if (!ts) {
            lpp_error("define_push: identifier not found");
            return NULL;
        }
    } else {
        /* Keyword */
        ts = table_ident[v - TOK_IDENT];
    }
    
    o = ts->sym_define;

    /* Check for redefinition */
    if (o) {
        /* TODO: Check if definitions are identical */
        define_free(o);
    }

    s = lpp_malloc(sizeof(Sym));
    s->v = v;
    s->var_type = macro_type;
    s->d = str;
    s->next = first_arg;
    s->prev = NULL;
    ts->sym_define = s;

    return s;
}

/* Parse a macro definition */
static void parse_define(void)
{
    Sym *s, *first_arg;
    int v, t, macro_type;
    TokenString *str;
    int spc = 0;


    /* Get macro name - skip spaces first */
    do {
        next_nomacro();
    } while (tok == ' ' || tok == '\t');

    if (tok < TOK_IDENT) {
        lpp_error("macro name expected");
        return;
    }
    v = tok;

    /* Skip whitespace after macro name */
    while (*file->buf_ptr == ' ' || *file->buf_ptr == '\t')
        file->buf_ptr++;

    /* Check if we're at end of line (empty macro definition) */
    if (*file->buf_ptr == '\n' || *file->buf_ptr == CH_EOF) {
        /* Empty macro definition */
        str = tok_str_alloc();
        tok_str_add(str, 0);
        define_push(v, macro_type, str->str, first_arg);
        lpp_free(str);
        tok = TOK_LINEFEED;
        tok_flags |= TOK_FLAG_BOL;
        return;
    }

    /* Check for function-like macro */
    macro_type = MACRO_OBJ;
    first_arg = NULL;

    if (*file->buf_ptr == '(') {
        /* Function-like macro */
        macro_type = MACRO_FUNC;
        file->buf_ptr++;  /* skip '(' */

        /* Parse parameter list */
        first_arg = NULL;
        s = NULL;
        for (;;) {
            /* Skip whitespace */
            while (*file->buf_ptr == ' ' || *file->buf_ptr == '\t')
                file->buf_ptr++;
            
            /* Check for end of parameter list */
            if (*file->buf_ptr == ')') {
                file->buf_ptr++;
                break;
            }
            
            /* Get parameter name */
            if ((*file->buf_ptr >= 'a' && *file->buf_ptr <= 'z') ||
                (*file->buf_ptr >= 'A' && *file->buf_ptr <= 'Z') ||
                *file->buf_ptr == '_') {
                /* Read identifier */
                uint8_t *p = file->buf_ptr;
                while ((*p >= 'a' && *p <= 'z') ||
                       (*p >= 'A' && *p <= 'Z') ||
                       (*p >= '0' && *p <= '9') ||
                       *p == '_') {
                    p++;
                }
                
                /* Create parameter symbol */
                TokenSym *ts = tok_alloc((char*)file->buf_ptr, p - file->buf_ptr);
                Sym *param = lpp_malloc(sizeof(Sym));
                param->v = ts->tok;
                param->next = NULL;
                
                if (s) {
                    s->next = param;
                } else {
                    first_arg = param;
                }
                s = param;
                
                file->buf_ptr = p;
            }
            
            /* Skip whitespace */
            while (*file->buf_ptr == ' ' || *file->buf_ptr == '\t')
                file->buf_ptr++;
            
            /* Check for comma or end */
            if (*file->buf_ptr == ',') {
                file->buf_ptr++;
            } else if (*file->buf_ptr == ')') {
                file->buf_ptr++;
                break;
            }
        }
    }
    
    /* Parse macro body - save as raw text */
    str = tok_str_alloc();
    spc = 0;

    /* First, get the first token of the macro body - skip leading whitespace */
    do {
        next_nomacro();
    } while (tok == ' ' || tok == '\t');
    
    /* Check if macro body is empty or just a newline */
    if (tok == '\n' || tok == TOK_EOF) {
        tok_str_add(str, 0);
        define_push(v, macro_type, str->str, first_arg);
        lpp_free(str);
        tok = TOK_LINEFEED;
        tok_flags |= TOK_FLAG_BOL;
        return;
    }

    /* Parse tokens until we hit end of line or EOF */
    while (tok != TOK_EOF && tok != '\n') {
        /* Save token string representation */
        const char *s = get_tok_str(tok, &tokc);
        if (s) {
            int i;
            for (i = 0; s[i]; i++)
                tok_str_add(str, s[i]);
        }

        /* Get next token */
        next_nomacro();
    }

    /* Add terminator */
    tok_str_add(str, 0);

    /* Add the macro */
    define_push(v, macro_type, str->str, first_arg);
    /* Don't free str->str - it's used by the macro definition */
    lpp_free(str);  /* Only free the TokenString structure */

    /* Set tok to LINEFEED so preprocess function knows we're at end of line */
    tok = TOK_LINEFEED;

    /* Set BOL flag so next() recognizes the next # as a directive */
    tok_flags |= TOK_FLAG_BOL;

    /* Don't execute the while loop in preprocess - we're already at end of line */
    return;
}

/* Process #include directive */
static void parse_include(void)
{
    /* TODO: Implement #include processing */
    next_nomacro();
    lpp_warning("#include not yet implemented");
}

/* Process #if expression */
static int expr_preprocess(void)
{
    /* TODO: Implement expression evaluation */
    return 1;
}

/* Skip to #else, #elif, or #endif */
static void preprocess_skip(void)
{
    /* TODO: Implement conditional skip */
}

/*------------------------------------------------------------
 * Main Preprocessor
 *------------------------------------------------------------*/

/* Process a preprocessor directive */
static void preprocess(int is_bof)
{
    int c;


    /* Skip whitespace */
    next_nomacro();


    if (tok == TOK_LINEFEED)
        return;

    switch (tok) {
    case TOK_DEFINE:
        parse_define();
        break;
        
    case TOK_UNDEF:
        next_nomacro();
        if (tok < TOK_IDENT)
            lpp_error("macro name expected");
        /* TODO: Undefine macro */
        break;
        
    case TOK_INCLUDE:
        parse_include();
        break;
        
    case TOK_IFDEF:
        next_nomacro();
        if (tok < TOK_IDENT)
            lpp_error("macro name expected");
        c = (define_find(tok) != NULL);
        /* TODO: Handle ifdef stack */
        break;
        
    case TOK_IFNDEF:
        next_nomacro();
        if (tok < TOK_IDENT)
            lpp_error("macro name expected");
        c = (define_find(tok) == NULL);
        /* TODO: Handle ifdef stack */
        break;
        
    case TOK_IF:
        c = expr_preprocess();
        /* TODO: Handle if stack */
        break;
        
    case TOK_ELIF:
        /* TODO: Handle elif */
        break;
        
    case TOK_ELSE:
        /* TODO: Handle else */
        break;
        
    case TOK_ENDIF:
        /* TODO: Handle endif */
        break;
        
    case TOK_LINE:
        /* TODO: Handle #line */
        break;
        
    case TOK_ERROR:
        /* Read the rest of the line */
        cstr_reset(&tokcstr);
        while (*file->buf_ptr != '\n' && *file->buf_ptr != CH_EOF) {
            cstr_ccat(&tokcstr, *file->buf_ptr++);
        }
        cstr_ccat(&tokcstr, '\0');
        lpp_error("#error %s", tokcstr.data);
        break;
        
    case TOK_WARNING:
        cstr_reset(&tokcstr);
        while (*file->buf_ptr != '\n' && *file->buf_ptr != CH_EOF) {
            cstr_ccat(&tokcstr, *file->buf_ptr++);
        }
        cstr_ccat(&tokcstr, '\0');
        lpp_warning("#warning %s", tokcstr.data);
        break;
        
    case TOK_PRAGMA:
        /* Skip pragma */
        while (*file->buf_ptr != '\n' && *file->buf_ptr != CH_EOF)
            file->buf_ptr++;
        break;
        
    default:
        lpp_error("invalid preprocessing directive #%s",
                  get_tok_str(tok, &tokc));
        break;
    }

    /* Skip to end of line - but only if we're not already at end of line */
    if (tok != TOK_LINEFEED && tok != TOK_EOF) {
        while (tok != TOK_LINEFEED && tok != TOK_EOF) {
            next_nomacro();
        }
    }
}

/* Get next token with preprocessing */
void next(void)
{
    int t;
    int called_preprocess = 0;

redo:
    /* Check if current stack frame is empty, switch to previous if needed */
    while (macro_stack && macro_stack->len <= 0) {
        TokenString *prev = macro_stack->prev;
        tok_str_free(macro_stack);
        macro_stack = prev;
    }

    /* Check macro stack first */
    if (macro_stack && macro_stack->len > 0) {
        /* Pop character from macro stack */
        int ch = macro_stack->str[macro_stack->pos++];
        macro_stack->len--;

        /* Set token to character */
        tok = ch;
        tokc.i = ch;

        tok_flags &= ~TOK_FLAG_BOL;
        return;
    }

    next_nomacro();

    /* Try macro expansion for identifiers FIRST */
    if (tok >= TOK_IDENT) {
        if (macro_expand()) {
            /* macro_expand pushed tokens onto stack, re-process from stack */
            goto redo;
        }
    }

    /* Check for preprocessor directive at beginning of line */
    if (tok == '#' && (tok_flags & TOK_FLAG_BOL)) {
        preprocess(tok_flags & TOK_FLAG_BOF);
        /* parse_define sets BOL flag, don't clear it here */
        return;
    }

    /* Clear BOL flag after processing */
    tok_flags &= ~TOK_FLAG_BOL;
}

/*------------------------------------------------------------
 * File Operations
 *------------------------------------------------------------*/

/* Open a file for preprocessing */
static BufferedFile *lpp_open_file(LPPState *s1, const char *filename)
{
    int fd;
    BufferedFile *bf;
    
    fd = open(filename, O_RDONLY | O_BINARY);
    if (fd < 0)
        return NULL;
    
    bf = lpp_malloc(sizeof(BufferedFile) + IO_BUF_SIZE);
    memset(bf, 0, sizeof(BufferedFile));
    bf->fd = fd;
    bf->line_num = 1;
    bf->buf_ptr = bf->buffer;
    bf->buf_end = bf->buffer;
    pstrcpy(bf->filename, sizeof(bf->filename), filename);
    
    return bf;
}

/* Close a file buffer */
static void lpp_close_file(BufferedFile *bf)
{
    if (bf->fd >= 0)
        close(bf->fd);
    lpp_free(bf);
}

/*------------------------------------------------------------
 * Main Preprocessing Entry Point
 *------------------------------------------------------------*/

int lpp_preprocess(LPPState *s1, const char *filename)
{
    BufferedFile *bf;
    int err;
    
    /* Open input file */
    bf = lpp_open_file(s1, filename);
    if (!bf) {
        lpp_error("file not found: %s", filename);
        return -1;
    }
    
    /* Push file onto include stack */
    *s1->include_stack_ptr++ = bf;
    file = bf;
    
    /* Initialize tokenizer */
    tok_flags = TOK_FLAG_BOL | TOK_FLAG_BOF;
    parse_flags = PARSE_FLAG_PREPROCESS;
    
    /* Set error handling */
    if (setjmp(s1->error_jmp_buf) != 0) {
        err = s1->nb_errors;
        goto the_end;
    }
    s1->error_set_jmp_enabled = 1;
    
    /* Main preprocessing loop */
    for (;;) {
        next();
        if (tok == TOK_EOF) {
            break;
        }


        /* Output token */
        if (s1->ppfp) {
            if (tok == '\n' || tok == ' ' || tok == '\t' || tok == '\r' || tok == '\f' || tok == '\v') {
                fputc(tok, s1->ppfp);
            } else if (tok >= 32 && tok < 127) {
                /* Printable ASCII character */
                fputc(tok, s1->ppfp);
            } else {
                const char *s = get_tok_str(tok, &tokc);
                if (s)
                    fprintf(s1->ppfp, "%s", s);
            }
        }
    }
    
    err = 0;
    
the_end:
    s1->error_set_jmp_enabled = 0;
    
    /* Pop file from include stack */
    while (s1->include_stack_ptr > s1->include_stack) {
        bf = *--s1->include_stack_ptr;
        lpp_close_file(bf);
    }
    file = NULL;
    
    return err;
}
