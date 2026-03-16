/*
 * lpp.h - LavaX Preprocessor Header
 * 
 * Based on Tiny C Compiler (tcc.h, tccpp.c)
 * Copyright (c) 2001-2004 Fabrice Bellard
 * Modified for LavaX preprocessor
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 */

#ifndef _LPP_H
#define _LPP_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>

/* Configuration */
#define LPP_VERSION "1.0.0"

/* Limits */
#define INCLUDE_STACK_SIZE  32
#define IFDEF_STACK_SIZE    64
#define TOK_HASH_SIZE       16384  /* must be a power of two */
#define TOK_ALLOC_INCR      512    /* must be a power of two */
#define TOK_MAX_SIZE        4      /* token max size in int unit */
#define STRING_MAX_SIZE     1024
#define IO_BUF_SIZE         8192

/* Character codes */
#define CH_EOB   '\\'       /* end of buffer or '\0' char in file */
#define CH_EOF   (-1)       /* end of file */

/* Macro types */
#define MACRO_OBJ      0    /* object like macro */
#define MACRO_FUNC     1    /* function like macro */
#define MACRO_JOIN     2    /* macro uses ## */

/* Parse flags */
#define PARSE_FLAG_PREPROCESS    0x0001  /* activate preprocessing */
#define PARSE_FLAG_TOK_NUM       0x0002  /* return numbers instead of TOK_PPNUM */
#define PARSE_FLAG_LINEFEED      0x0004  /* return line feed as token */
#define PARSE_FLAG_ASM_FILE      0x0008  /* process asm file */
#define PARSE_FLAG_SPACES        0x0010  /* return space tokens */
#define PARSE_FLAG_ACCEPT_STRAYS 0x0020  /* return '\\' token */
#define PARSE_FLAG_TOK_STR       0x0040  /* return parsed strings */

/* Token flags */
#define TOK_FLAG_BOL         0x0001  /* beginning of line */
#define TOK_FLAG_BOF         0x0002  /* beginning of file */
#define TOK_FLAG_ENDIF       0x0004  /* #endif was found */

/* Character classification flags for isidnum_table */
#define IS_ID    0x01  /* identifier character */
#define IS_NUM   0x02  /* numeric character */
#define IS_SPC   0x04  /* space character */

/* Global character classification table (defined in lpp_utils.c) */
extern unsigned char isidnum_table[256 - CH_EOF];

/* Symbol flags */
#define SYM_STRUCT     0x40000000  /* struct/union/enum symbol space */
#define SYM_FIELD      0x20000000  /* struct/union field symbol space */
#define SYM_FIRST_ANOM 0x10000000  /* first anonymous sym */

/* Function types */
#define FUNC_NEW       1  /* ansi function prototype */
#define FUNC_OLD       2  /* old function prototype */
#define FUNC_ELLIPSIS  3  /* ansi function prototype with ... */

/* Calling conventions */
#define FUNC_CDECL     0  /* standard c call */
#define FUNC_STDCALL   1  /* pascal c call */

/* Wide character type */
typedef int nwchar_t;

/* Dynamic string structure */
typedef struct CString {
    int size;           /* size in bytes */
    int size_allocated;
    char *data;         /* nwchar_t* in cases */
} CString;

/* Constant value union */
typedef union CValue {
    long double ld;
    double d;
    float f;
    uint64_t i;
    struct {
        char *data;
        int size;
    } str;
    int tab[16/4];      /* LDOUBLE_SIZE/4 */
} CValue;

/* Token symbol structure */
typedef struct TokenSym {
    struct TokenSym *hash_next;
    struct Sym *sym_define;     /* direct pointer to define */
    struct Sym *sym_label;      /* direct pointer to label */
    struct Sym *sym_struct;     /* direct pointer to structure */
    struct Sym *sym_identifier; /* direct pointer to identifier */
    int tok;                    /* token number */
    int len;
    char str[1];                /* symbol string */
} TokenSym;

/* Symbol structure */
typedef struct Sym {
    int v;                      /* symbol token */
    unsigned short r;           /* associated register or VT_CONST/VT_LOCAL */
    unsigned short var_type;    /* variable type (for macros: MACRO_OBJ/FUNC/JOIN) */
    union {
        struct {
            int c;              /* associated number or index */
            union {
                int sym_scope;  /* scope level for locals */
                int jnext;      /* next jump label */
                int func_args;  /* function args count */
            };
        };
        int *d;                 /* define token stream */
    };
    struct Sym *type;           /* associated type (simplified) */
    union {
        struct Sym *next;       /* next related symbol */
        int *e;                 /* expanded token stream */
    };
    struct Sym *prev;           /* prev symbol in stack */
    struct Sym *prev_tok;       /* previous symbol for this token */
} Sym;

/* Buffered file structure */
typedef struct BufferedFile {
    uint8_t *buf_ptr;
    uint8_t *buf_end;
    int fd;
    struct BufferedFile *prev;
    int line_num;               /* current line number */
    int line_ref;               /* last printed line (for -E) */
    int ifndef_macro;           /* #ifndef macro / #endif search */
    int ifndef_macro_saved;
    int *ifdef_stack_ptr;       /* ifdef_stack value at file start */
    int include_next_index;     /* next search path */
    int prev_tok_flags;
    char filename[1024];        /* filename */
    char *true_filename;        /* filename not modified by #line */
    unsigned char unget[4];
    unsigned char buffer[1];    /* extra size for CH_EOB char */
} BufferedFile;

/* Token string structure */
typedef struct TokenString {
    int *str;
    int len;
    int pos;            /* current position for macro expansion */
    int need_spc;
    int allocated_len;
    int last_line_num;
    int save_line_num;
    struct TokenString *prev;   /* macro stack chain */
    const int *prev_ptr;
    char alloc;
} TokenString;

/* Cached include structure */
typedef struct CachedInclude {
    int ifndef_macro;
    int once;
    int hash_next;
    char filename[1];
} CachedInclude;

/* LPP state structure */
typedef struct LPPState {
    /* Include paths */
    char **include_paths;
    int nb_include_paths;
    char **sysinclude_paths;
    int nb_sysinclude_paths;
    
    /* Include stack */
    BufferedFile *include_stack[INCLUDE_STACK_SIZE];
    BufferedFile **include_stack_ptr;
    
    /* Ifdef stack */
    int ifdef_stack[IFDEF_STACK_SIZE];
    int *ifdef_stack_ptr;
    
    /* Cached includes */
    int cached_includes_hash[32];
    CachedInclude **cached_includes;
    int nb_cached_includes;
    
    /* Command line defines */
    CString cmdline_defs;
    CString cmdline_incl;
    
    /* Output file for preprocessing */
    FILE *ppfp;
    
    /* Error handling */
    void *error_opaque;
    void (*error_func)(void *opaque, const char *msg);
    int error_set_jmp_enabled;
    jmp_buf error_jmp_buf;
    int nb_errors;
    
    /* Flags */
    unsigned char verbose;
    unsigned char nostdinc;
    unsigned char dflag;        /* -dX value */
    unsigned char Pflag;        /* -P switch */
    
        /* Dependencies */
    
        char **target_deps;
    
        int nb_target_deps;
    
        unsigned char just_deps;     /* -M only */
    
        unsigned char gen_deps;      /* -MD */
    unsigned char include_sys_deps;
    unsigned char gen_phony_deps; /* -MP */
    
} LPPState;

/* Global state access (for compatibility with tinycc code) */
extern LPPState *lpp_state;
extern BufferedFile *file;
extern int tok;
extern CValue tokc;
extern const int *macro_ptr;
extern int parse_flags;
extern int tok_flags;
extern CString tokcstr;
extern int tok_ident;
extern TokenSym **table_ident;
extern int pp_expr;

/* Function declarations */

/* Initialization and cleanup */
LPPState *lpp_new(void);
void lpp_delete(LPPState *s1);
int lpp_preprocess(LPPState *s1, const char *filename);
int lpp_add_include_path(LPPState *s1, const char *pathname);
int lpp_add_sysinclude_path(LPPState *s1, const char *pathname);
void lpp_define_symbol(LPPState *s1, const char *sym, const char *value);
void lpp_undefine_symbol(LPPState *s1, const char *sym);

/* Token operations */
extern TokenSym *hash_ident[];
TokenSym *tok_alloc(const char *str, int len);
const char *get_tok_str(int v, CValue *cv);
int tok_alloc_const(const char *str);

/* CString operations */
void cstr_new(CString *cstr);
void cstr_free(CString *cstr);
void cstr_reset(CString *cstr);
void cstr_ccat(CString *cstr, int ch);
void cstr_cat(CString *cstr, const char *str, int len);
int cstr_vprintf(CString *cstr, const char *fmt, va_list ap);
int cstr_printf(CString *cstr, const char *fmt, ...);

/* Token String operations */
void tok_str_new(TokenString *s);
TokenString *tok_str_alloc(void);
void tok_str_free_str(int *str);
void tok_str_free(TokenString *str);
int *tok_str_realloc(TokenString *s, int new_size);
void tok_str_add(TokenString *s, int t);
void tok_str_add2(TokenString *s, int t, CValue *cv);

/* Error handling */
void lpp_error(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
void lpp_warning(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

/* Memory management */
void *lpp_malloc(unsigned long size);
void lpp_free(void *ptr);
void *lpp_realloc(void *ptr, unsigned long size);

/* String utilities */
void pstrcpy(char *buf, int buf_size, const char *s);
char *pstrcat(char *buf, int buf_size, const char *s);
char *pstrncpy(char *out, const char *in, size_t num);

#endif /* _LPP_H */
