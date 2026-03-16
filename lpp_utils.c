/*
 * lpp_utils.c - LavaX Preprocessor Utility Functions
 * 
 * Based on Tiny C Compiler
 * Copyright (c) 2001-2004 Fabrice Bellard
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 */

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lpp.h"
#include "lpp_tok.h"

/* Global state */
LPPState *lpp_state = NULL;
BufferedFile *file = NULL;
int tok = 0;
CValue tokc;
const int *macro_ptr = NULL;
int parse_flags = 0;
int tok_flags = TOK_FLAG_BOL | TOK_FLAG_BOF;
CString tokcstr;
int tok_ident = 0;
TokenSym **table_ident = NULL;
int pp_expr = 0;

/* Static hash table for tokens */
TokenSym *hash_ident[TOK_HASH_SIZE];

/* Keyword string for token allocation (used during initialization) */
const char *lpp_keyword_strings[] = {
    /* Preprocessor directives */
    "define", "include", "include_next", "ifdef", "ifndef",
    "elif", "endif", "defined", "undef", "error", "warning",
    "line", "pragma", "__LINE__", "__FILE__", "__DATE__", "__TIME__",
    "__FUNCTION__", "__VA_ARGS__", "__COUNTER__", "__has_include",
    "__has_include_next", "__func__",
    /* Keywords */
    "if", "else", "while", "for", "do", "continue", "break",
    "return", "goto", "switch", "case", "default",
    "extern", "static", "unsigned", "const", "__const", "__const__",
    "volatile", "__volatile", "__volatile__", "register",
    "signed", "__signed", "__signed__", "auto",
    "inline", "__inline", "__inline__", "restrict", "__restrict",
    "__restrict__", "void", "char", "int", "float", "double",
    "short", "long", "struct", "union", "typedef", "enum", "sizeof",
    NULL
};

/*------------------------------------------------------------
 * Memory Management
 *------------------------------------------------------------*/

void *lpp_malloc(unsigned long size)
{
    void *ptr = malloc(size);
    if (!ptr) {
        fprintf(stderr, "lpp: memory full (malloc failed)\n");
        exit(1);
    }
    return ptr;
}

void lpp_free(void *ptr)
{
    if (ptr)
        free(ptr);
}

void *lpp_realloc(void *ptr, unsigned long size)
{
    void *new_ptr = realloc(ptr, size);
    if (!new_ptr && size > 0) {
        fprintf(stderr, "lpp: memory full (realloc failed)\n");
        exit(1);
    }
    return new_ptr;
}

/*------------------------------------------------------------
 * String Utilities
 *------------------------------------------------------------*/

/* Copy string with length limit */
void pstrcpy(char *buf, int buf_size, const char *s)
{
    int c;
    char *q = buf;

    if (buf_size <= 0)
        return;

    for (;;) {
        c = *s++;
        if (c == 0 || q >= buf + buf_size - 1)
            break;
        *q++ = c;
    }
    *q = '\0';
}

/* Concatenate string with length limit */
char *pstrcat(char *buf, int buf_size, const char *s)
{
    int len = strlen(buf);
    if (len < buf_size)
        pstrcpy(buf + len, buf_size - len, s);
    return buf;
}

/* Copy string with explicit length */
char *pstrncpy(char *out, const char *in, size_t num)
{
    memcpy(out, in, num);
    out[num] = '\0';
    return out;
}

/*------------------------------------------------------------
 * CString Operations
 *------------------------------------------------------------*/

static void cstr_realloc(CString *cstr, int new_size)
{
    int size = cstr->size_allocated;
    if (size < 8)
        size = 8;
    while (size < new_size)
        size = size * 2;
    cstr->data = lpp_realloc(cstr->data, size);
    cstr->size_allocated = size;
}

void cstr_new(CString *cstr)
{
    memset(cstr, 0, sizeof(CString));
}

void cstr_free(CString *cstr)
{
    lpp_free(cstr->data);
}

void cstr_reset(CString *cstr)
{
    cstr->size = 0;
}

void cstr_ccat(CString *cstr, int ch)
{
    int size = cstr->size + 1;
    if (size > cstr->size_allocated)
        cstr_realloc(cstr, size);
    cstr->data[size - 1] = ch;
    cstr->size = size;
}

void cstr_cat(CString *cstr, const char *str, int len)
{
    int size;
    if (len <= 0)
        len = strlen(str) + 1 + len;
    size = cstr->size + len;
    if (size > cstr->size_allocated)
        cstr_realloc(cstr, size);
    memmove(cstr->data + cstr->size, str, len);
    cstr->size = size;
}

int cstr_vprintf(CString *cstr, const char *fmt, va_list ap)
{
    va_list v;
    int len, size = 80;
    for (;;) {
        size += cstr->size;
        if (size > cstr->size_allocated)
            cstr_realloc(cstr, size);
        size = cstr->size_allocated - cstr->size;
        va_copy(v, ap);
        len = vsnprintf(cstr->data + cstr->size, size, fmt, v);
        va_end(v);
        if (len >= 0 && len < size)
            break;
        size *= 2;
    }
    cstr->size += len;
    return len;
}

int cstr_printf(CString *cstr, const char *fmt, ...)
{
    va_list ap;
    int len;
    va_start(ap, fmt);
    len = cstr_vprintf(cstr, fmt, ap);
    va_end(ap);
    return len;
}

/*------------------------------------------------------------
 * Dynamic Array
 *------------------------------------------------------------*/

void dynarray_add(void *ptab, int *nb_ptr, void *data)
{
    int nb, nb_alloc;
    void **pp;

    nb = *nb_ptr;
    pp = *(void ***)ptab;
    if ((nb & (nb - 1)) == 0) {
        if (!nb)
            nb_alloc = 1;
        else
            nb_alloc = nb * 2;
        pp = lpp_realloc(pp, nb_alloc * sizeof(void *));
        *(void ***)ptab = pp;
    }
    pp[nb++] = data;
    *nb_ptr = nb;
}

void dynarray_reset(void *pp, int *n)
{
    void **p;
    p = *(void ***)pp;
    lpp_free(p);
    *(void **)pp = NULL;
    *n = 0;
}

/*------------------------------------------------------------
 * Error Handling
 *------------------------------------------------------------*/

static void lpp_error_internal(LPPState *s1, const char *fmt, va_list ap)
{
    if (s1->error_func) {
        char buf[2048];
        vsnprintf(buf, sizeof(buf), fmt, ap);
        s1->error_func(s1->error_opaque, buf);
    } else {
        if (file)
            fprintf(stderr, "%s:%d: ", file->filename, file->line_num);
        fprintf(stderr, "error: ");
        vfprintf(stderr, fmt, ap);
        fprintf(stderr, "\n");
    }
    s1->nb_errors++;
    
    if (s1->error_set_jmp_enabled)
        longjmp(s1->error_jmp_buf, 1);
}

void lpp_error(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    lpp_error_internal(lpp_state, fmt, ap);
    va_end(ap);
}

void lpp_warning(const char *fmt, ...)
{
    va_list ap;
    if (file)
        fprintf(stderr, "%s:%d: ", file->filename, file->line_num);
    fprintf(stderr, "warning: ");
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fprintf(stderr, "\n");
}

/*------------------------------------------------------------
 * Token Management
 *------------------------------------------------------------*/

#define TOK_HASH_INIT 1
#define TOK_HASH_FUNC(h, c) ((h) + ((h) << 5) + ((h) >> 27) + (c))

static TokenSym *tok_alloc_new(TokenSym **pts, const char *str, int len)
{
    TokenSym *ts, **ptable;
    int i;

    /* Expand token table if needed (only for keywords) */
    if (tok_ident < SYM_FIRST_ANOM) {
        i = tok_ident - TOK_IDENT;
        if (!table_ident || (i % TOK_ALLOC_INCR) == 0) {
            ptable = lpp_realloc(table_ident,
                                 (i + TOK_ALLOC_INCR) * sizeof(TokenSym *));
            table_ident = ptable;
        }

        ts = lpp_malloc(sizeof(TokenSym) + len);
        table_ident[i] = ts;
        ts->tok = tok_ident++;
        ts->sym_define = NULL;
        ts->sym_label = NULL;
        ts->sym_struct = NULL;
        ts->sym_identifier = NULL;
        ts->len = len;
        ts->hash_next = NULL;
        memcpy(ts->str, str, len);
        ts->str[len] = '\0';
        *pts = ts;
        return ts;
    } else {
        /* Ordinary identifier - don't use table_ident */
        if (tok_ident >= 0x7FFFFFFF)
            lpp_error("memory full (symbols)");
        
        ts = lpp_malloc(sizeof(TokenSym) + len);
        ts->tok = tok_ident++;
        ts->sym_define = NULL;
        ts->sym_label = NULL;
        ts->sym_struct = NULL;
        ts->sym_identifier = NULL;
        ts->len = len;
        /* Calculate hash from token value for get_tok_str lookup */
        ts->hash_next = NULL;  /* Will be set by caller */
        memcpy(ts->str, str, len);
        ts->str[len] = '\0';
        *pts = ts;
        return ts;
    }
}

TokenSym *tok_alloc(const char *str, int len)
{
    TokenSym *ts, **pts;
    int i;
    unsigned int h;

    h = TOK_HASH_INIT;
    for (i = 0; i < len; i++)
        h = TOK_HASH_FUNC(h, ((unsigned char *)str)[i]);
    h &= (TOK_HASH_SIZE - 1);

    pts = &hash_ident[h];
    for (;;) {
        ts = *pts;
        if (!ts)
            break;
        if (ts->len == len && !memcmp(ts->str, str, len))
            return ts;
        pts = &(ts->hash_next);
    }
    ts = tok_alloc_new(pts, str, len);
    return ts;
}

int tok_alloc_const(const char *str)
{
    return tok_alloc(str, strlen(str))->tok;
}

/*------------------------------------------------------------
 * Token String Conversion
 *------------------------------------------------------------*/

/* Character classification table - global for lpp_preproc.c */
unsigned char isidnum_table[256 - CH_EOF];

static void init_isidnum_table(void)
{
    int c;
    memset(isidnum_table, 0, sizeof(isidnum_table));
    for (c = 'a'; c <= 'z'; c++)
        isidnum_table[c - CH_EOF] = IS_ID | IS_NUM;
    for (c = 'A'; c <= 'Z'; c++)
        isidnum_table[c - CH_EOF] = IS_ID | IS_NUM;
    for (c = '0'; c <= '9'; c++)
        isidnum_table[c - CH_EOF] = IS_NUM;
    isidnum_table['_' - CH_EOF] = IS_ID | IS_NUM;
    isidnum_table[' ' - CH_EOF] = IS_SPC;
    isidnum_table['\t' - CH_EOF] = IS_SPC;
    isidnum_table['\f' - CH_EOF] = IS_SPC;
    isidnum_table['\v' - CH_EOF] = IS_SPC;
    isidnum_table['\r' - CH_EOF] = IS_SPC;
    isidnum_table['\n' - CH_EOF] = IS_SPC;
}

static CString cstr_buf;

/* 初始化 cstr_buf */
static void ensure_cstr_buf(void)
{
    if (cstr_buf.data == NULL) {
        cstr_new(&cstr_buf);
        /* 分配初始缓冲区 */
        cstr_realloc(&cstr_buf, 64);
    }
}

static void add_char(CString *cstr, int c)
{
    if (c == '\'' || c == '\"' || c == '\\') {
        cstr_ccat(cstr, '\\');
    }
    if (c >= 32 && c <= 126) {
        cstr_ccat(cstr, c);
    } else {
        cstr_ccat(cstr, '\\');
        if (c == '\n') {
            cstr_ccat(cstr, 'n');
        } else {
            cstr_ccat(cstr, '0' + ((c >> 6) & 7));
            cstr_ccat(cstr, '0' + ((c >> 3) & 7));
            cstr_ccat(cstr, '0' + (c & 7));
        }
    }
}

const char *get_tok_str(int v, CValue *cv)
{
    char *p;
    int i, len;

    ensure_cstr_buf();
    cstr_reset(&cstr_buf);
    p = cstr_buf.data;

    switch (v) {
    case TOK_CINT:
    case TOK_CUINT:
    case TOK_CLONG:
    case TOK_CULONG:
    case TOK_CLLONG:
    case TOK_CULLONG:
        sprintf(p, "%llu", (unsigned long long)cv->i);
        break;
    case TOK_LCHAR:
        cstr_ccat(&cstr_buf, 'L');
        /* fall through */
    case TOK_CCHAR:
        cstr_ccat(&cstr_buf, '\'');
        add_char(&cstr_buf, cv->i);
        cstr_ccat(&cstr_buf, '\'');
        cstr_ccat(&cstr_buf, '\0');
        break;
    case TOK_PPNUM:
    case TOK_PPSTR:
        return (char *)cv->str.data;
    case TOK_LSTR:
        cstr_ccat(&cstr_buf, 'L');
        /* fall through */
    case TOK_STR:
        cstr_ccat(&cstr_buf, '\"');
        len = cv->str.size;
        for (i = 0; i < len; i++)
            cstr_ccat(&cstr_buf, ((unsigned char *)cv->str.data)[i]);
        cstr_ccat(&cstr_buf, '\"');
        cstr_ccat(&cstr_buf, '\0');
        break;
    case TOK_CFLOAT:
        return strcpy(p, "<float>");
    case TOK_CDOUBLE:
        return strcpy(p, "<double>");
    case TOK_CLDOUBLE:
        return strcpy(p, "<long double>");
    case TOK_LINENUM:
        return strcpy(p, "<linenumber>");
    case TOK_EOF:
        return strcpy(p, "<eof>");
    case 0:
        return strcpy(p, "<no name>");
    default:
        if (v < TOK_IDENT) {
            /* Handle special tokens (operators, etc.) */
            switch (v) {
            case TOK_INC: strcpy(p, "++"); break;
            case TOK_DEC: strcpy(p, "--"); break;
            case TOK_LE: strcpy(p, "<="); break;
            case TOK_GE: strcpy(p, ">="); break;
            case TOK_NE: strcpy(p, "!="); break;
            case TOK_EQ: strcpy(p, "=="); break;
            case TOK_LAND: strcpy(p, "&&"); break;
            case TOK_LOR: strcpy(p, "||"); break;
            case TOK_SHL: strcpy(p, "<<"); break;
            case TOK_SAR: strcpy(p, ">>"); break;
            case TOK_ARROW: strcpy(p, "->"); break;
            case TOK_TWODOTS: strcpy(p, ".."); break;
            case TOK_TWOSHARPS: strcpy(p, "##"); break;
            case TOK_A_ADD: strcpy(p, "+="); break;
            case TOK_A_SUB: strcpy(p, "-="); break;
            case TOK_A_MUL: strcpy(p, "*="); break;
            case TOK_A_DIV: strcpy(p, "/="); break;
            case TOK_A_MOD: strcpy(p, "%="); break;
            case TOK_A_AND: strcpy(p, "&="); break;
            case TOK_A_XOR: strcpy(p, "^="); break;
            case TOK_A_OR: strcpy(p, "|="); break;
            case TOK_A_SHL: strcpy(p, "<<="); break;
            case TOK_A_SAR: strcpy(p, ">>="); break;
            default:
                /* Single character token */
                *p++ = v;
                *p = '\0';
                break;
            }
        } else if (v <= TOK_SIZEOF) {
            /* Keyword */
            return table_ident[v - TOK_IDENT]->str;
        } else if (v >= SYM_FIRST_ANOM) {
            /* Ordinary identifier - search all hash buckets */
            TokenSym *ts;
            int j;
            for (j = 0; j < TOK_HASH_SIZE; j++) {
                for (ts = hash_ident[j]; ts != NULL; ts = ts->hash_next) {
                    if (ts->tok == v)
                        return ts->str;
                }
            }
            sprintf(p, "ID.%u", v);
        } else {
            return NULL;
        }
        break;
    }
    return cstr_buf.data;
}

/*------------------------------------------------------------
 * Token String Operations
 *------------------------------------------------------------*/

static TokenString tokstr_buf;

void tok_str_new(TokenString *s)
{
    s->str = NULL;
    s->len = s->need_spc = 0;
    s->pos = 0;
    s->allocated_len = 0;
    s->last_line_num = -1;
}

TokenString *tok_str_alloc(void)
{
    TokenString *str = lpp_malloc(sizeof(TokenString));
    tok_str_new(str);
    return str;
}

void tok_str_free_str(int *str)
{
    if (str)
        lpp_free(str);
}

void tok_str_free(TokenString *str)
{
    if (str) {
        tok_str_free_str(str->str);
        lpp_free(str);
    }
}

int *tok_str_realloc(TokenString *s, int new_size)
{
    int *str, size;

    size = s->allocated_len;
    if (size < 16)
        size = 16;
    while (size < new_size)
        size = size * 2;
    if (size > s->allocated_len) {
        str = lpp_realloc(s->str, size * sizeof(int));
        s->allocated_len = size;
        s->str = str;
    }
    return s->str;
}

void tok_str_add(TokenString *s, int t)
{
    int len, *str;

    len = s->len;
    str = s->str;
    if (len >= s->allocated_len)
        str = tok_str_realloc(s, len + 1);
    str[len++] = t;
    s->len = len;
}

void tok_str_add2(TokenString *s, int t, CValue *cv)
{
    int len, *str;

    len = s->len;
    str = s->str;

    if (len + TOK_MAX_SIZE >= s->allocated_len)
        str = tok_str_realloc(s, len + TOK_MAX_SIZE + 1);
    str[len++] = t;
    switch (t) {
    case TOK_CINT:
    case TOK_CUINT:
    case TOK_CCHAR:
    case TOK_LCHAR:
    case TOK_CFLOAT:
    case TOK_LINENUM:
        str[len++] = cv->tab[0];
        break;
    case TOK_PPNUM:
    case TOK_PPSTR:
    case TOK_STR:
    case TOK_LSTR:
        {
            size_t nb_words = 1 + (cv->str.size + sizeof(int) - 1) / sizeof(int);
            if (len + nb_words >= s->allocated_len)
                str = tok_str_realloc(s, len + nb_words + 1);
            str[len] = cv->str.size;
            memcpy(&str[len + 1], cv->str.data, cv->str.size);
            len += nb_words;
        }
        break;
    case TOK_CDOUBLE:
    case TOK_CLLONG:
    case TOK_CULLONG:
        str[len++] = cv->tab[0];
        str[len++] = cv->tab[1];
        break;
    default:
        break;
    }
    s->len = len;
}

/*------------------------------------------------------------
 * LPPState Management
 *------------------------------------------------------------*/

LPPState *lpp_new(void)
{
    LPPState *s;
    int i;

    s = lpp_malloc(sizeof(LPPState));
    memset(s, 0, sizeof(LPPState));

    s->include_stack_ptr = s->include_stack;
    s->ifdef_stack_ptr = s->ifdef_stack;

    /* Initialize character classification table */
    init_isidnum_table();

    /* Initialize token system */
    tok_ident = TOK_IDENT + 1;  /* Start from 352 for keywords */
    memset(hash_ident, 0, sizeof(hash_ident));
    table_ident = NULL;  /* Will be allocated by tok_alloc_new when needed */

    /* Initialize keywords - map keyword strings to token values */
    for (i = 0; lpp_keyword_strings[i] != NULL; i++) {
        tok_alloc(lpp_keyword_strings[i], strlen(lpp_keyword_strings[i]));
    }
    
    /* After keywords, identifiers start from SYM_FIRST_ANOM */
    tok_ident = SYM_FIRST_ANOM;

    /* Set as current state */
    lpp_state = s;

    return s;
}

void lpp_delete(LPPState *s1)
{
    int i;
    
    if (!s1)
        return;
    
    /* Free include paths */
    for (i = 0; i < s1->nb_include_paths; i++)
        lpp_free(s1->include_paths[i]);
    lpp_free(s1->include_paths);
    
    for (i = 0; i < s1->nb_sysinclude_paths; i++)
        lpp_free(s1->sysinclude_paths[i]);
    lpp_free(s1->sysinclude_paths);
    
    /* Free cached includes */
    for (i = 0; i < s1->nb_cached_includes; i++)
        lpp_free(s1->cached_includes[i]);
    lpp_free(s1->cached_includes);
    
    /* Free target deps */
    for (i = 0; i < s1->nb_target_deps; i++)
        lpp_free(s1->target_deps[i]);
    lpp_free(s1->target_deps);
    
    /* Free command line defines */
    cstr_free(&s1->cmdline_defs);
    cstr_free(&s1->cmdline_incl);

    /* Free token table (only keywords, not ordinary identifiers) */
    /* Keywords are from TOK_IDENT+1 to TOK_SIZEOF (352-418, 67 keywords) */
    if (table_ident) {
        int num_keywords = TOK_SIZEOF - TOK_IDENT;  /* 67 keywords */
        for (i = 0; i < num_keywords; i++) {
            if (table_ident[i])
                lpp_free(table_ident[i]);
        }
        lpp_free(table_ident);
        table_ident = NULL;
    }
    tok_ident = TOK_IDENT;
    
    if (s1 == lpp_state)
        lpp_state = NULL;
    
    lpp_free(s1);
}

int lpp_add_include_path(LPPState *s1, const char *pathname)
{
    char *path = lpp_malloc(strlen(pathname) + 1);
    strcpy(path, pathname);
    dynarray_add(&s1->include_paths, &s1->nb_include_paths, path);
    return 0;
}

int lpp_add_sysinclude_path(LPPState *s1, const char *pathname)
{
    char *path = lpp_malloc(strlen(pathname) + 1);
    strcpy(path, pathname);
    dynarray_add(&s1->sysinclude_paths, &s1->nb_sysinclude_paths, path);
    return 0;
}

void lpp_define_symbol(LPPState *s1, const char *sym, const char *value)
{
    /* TODO: Implement macro definition */
    (void)s1;
    (void)sym;
    (void)value;
}

void lpp_undefine_symbol(LPPState *s1, const char *sym)
{
    /* TODO: Implement macro undefinition */
    (void)s1;
    (void)sym;
}
