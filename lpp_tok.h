/*
 * lpp_tok.h - LavaX Preprocessor Token Definitions
 * 
 * Based on Tiny C Compiler (tcctok.h)
 * Copyright (c) 2001-2004 Fabrice Bellard
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 */

#ifndef _LPP_TOK_H
#define _LPP_TOK_H

/*********************************************************************/
/* Token constants */

/* Two-character operators (values from tinycc) */
#define TOK_LE        0x9e    /* <= */
#define TOK_GE        0x9d    /* >= */
#define TOK_NE        0x95    /* != */
#define TOK_LAND      0xf0    /* && */
#define TOK_LOR       0xf1    /* || */
#define TOK_INC       0xf4    /* ++ */
#define TOK_DEC       0xf2    /* -- */
#define TOK_EQ        0x94    /* == */
#define TOK_SHL       0x01    /* << */
#define TOK_SAR       0x02    /* >> */
#define TOK_A_ADD     0xab    /* += */
#define TOK_A_SUB     0xad    /* -= */
#define TOK_A_MUL     0xaa    /* *= */
#define TOK_A_DIV     0xaf    /* /= */
#define TOK_A_MOD     0xa5    /* %= */
#define TOK_A_AND     0xa6    /* &= */
#define TOK_A_XOR     0xde    /* ^= */
#define TOK_A_OR      0xfc    /* |= */
#define TOK_ARROW     0xcb    /* -> */
#define TOK_TWODOTS   0xf8    /* .. */
#define TOK_TWOSHARPS 0xb6    /* ## */

/* Token enumeration */
enum {
    /* Starting token numbers (must be > 255) */
    TOK_FIRST = 256,

    /* Three-character operators */
    TOK_DOTS,           /* ... */
    TOK_A_SHL,          /* <<= */
    TOK_A_SAR,          /* >>= */

    /* Identifier tokens start here - keywords start from this value */
    TOK_IDENT = 351,  /* Last non-keyword identifier */

    /*********************************************************************/
    /* Preprocessor specific tokens - must match lpp_keyword_strings order */
    TOK_DEFINE = 352, /* 352 - "define" */
    TOK_INCLUDE,        /* 353 - "include" */
    TOK_INCLUDE_NEXT,   /* 354 - "include_next" */
    TOK_IFDEF,          /* 355 - "ifdef" */
    TOK_IFNDEF,         /* 356 - "ifndef" */
    TOK_ELIF,           /* 357 - "elif" */
    TOK_ENDIF,          /* 358 - "endif" */
    TOK_DEFINED,        /* 359 - "defined" */
    TOK_UNDEF,          /* 360 - "undef" */
    TOK_ERROR,          /* 361 - "error" */
    TOK_WARNING,        /* 362 - "warning" */
    TOK_LINE,           /* 363 - "line" */
    TOK_PRAGMA,         /* 364 - "pragma" */
    TOK___LINE__,       /* 365 - "__LINE__" */
    TOK___FILE__,       /* 366 - "__FILE__" */
    TOK___DATE__,       /* 367 - "__DATE__" */
    TOK___TIME__,       /* 368 - "__TIME__" */
    TOK___FUNCTION__,   /* 369 - "__FUNCTION__" */
    TOK___VA_ARGS__,    /* 370 - "__VA_ARGS__" */
    TOK___COUNTER__,    /* 371 - "__COUNTER__" */
    TOK___HAS_INCLUDE,  /* 372 - "__has_include" */
    TOK___HAS_INCLUDE_NEXT, /* 373 - "__has_include_next" */
    TOK___FUNC__,       /* 374 - "__func__" */

    /*********************************************************************/
    /* Keywords - must match lpp_keyword_strings order */
    TOK_IF,             /* 375 - "if" */
    TOK_ELSE,           /* 376 - "else" */
    TOK_WHILE,          /* 377 - "while" */
    TOK_FOR,            /* 378 - "for" */
    TOK_DO,             /* 379 - "do" */
    TOK_CONTINUE,       /* 380 - "continue" */
    TOK_BREAK,          /* 381 - "break" */
    TOK_RETURN,         /* 382 - "return" */
    TOK_GOTO,           /* 383 - "goto" */
    TOK_SWITCH,         /* 384 - "switch" */
    TOK_CASE,           /* 385 - "case" */
    TOK_DEFAULT,        /* 386 - "default" */
    TOK_EXTERN,         /* 387 - "extern" */
    TOK_STATIC,         /* 388 - "static" */
    TOK_UNSIGNED,       /* 389 - "unsigned" */
    TOK_CONST1,         /* 390 - "const" */
    TOK_CONST2,         /* 391 - "__const" */
    TOK_CONST3,         /* 392 - "__const__" */
    TOK_VOLATILE1,      /* 393 - "volatile" */
    TOK_VOLATILE2,      /* 394 - "__volatile" */
    TOK_VOLATILE3,      /* 395 - "__volatile__" */
    TOK_REGISTER,       /* 396 - "register" */
    TOK_SIGNED1,        /* 397 - "signed" */
    TOK_SIGNED2,        /* 398 - "__signed" */
    TOK_SIGNED3,        /* 399 - "__signed__" */
    TOK_AUTO,           /* 400 - "auto" */
    TOK_INLINE1,        /* 401 - "inline" */
    TOK_INLINE2,        /* 402 - "__inline" */
    TOK_INLINE3,        /* 403 - "__inline__" */
    TOK_RESTRICT1,      /* 404 - "restrict" */
    TOK_RESTRICT2,      /* 405 - "__restrict" */
    TOK_RESTRICT3,      /* 406 - "__restrict__" */
    TOK_VOID,           /* 407 - "void" */
    TOK_CHAR,           /* 408 - "char" */
    TOK_INT,            /* 409 - "int" */
    TOK_FLOAT,          /* 410 - "float" */
    TOK_DOUBLE,         /* 411 - "double" */
    TOK_SHORT,          /* 412 - "short" */
    TOK_LONG,           /* 413 - "long" */
    TOK_STRUCT,         /* 414 - "struct" */
    TOK_UNION,          /* 415 - "union" */
    TOK_TYPEDEF,        /* 416 - "typedef" */
    TOK_ENUM,           /* 417 - "enum" */
    TOK_SIZEOF,         /* 418 - "sizeof" */

    /* Reserve space for future keywords (SYM_FIRST_ANOM - 67 keywords) */
    /* Identifiers will be allocated starting from SYM_FIRST_ANOM */
    _RESERVED_END = 0x10000,  /* 65536 - reserve space */

    /*********************************************************************/
    /* Literal tokens */
    TOK_CINT = 0x10000,   /* int constant */
    TOK_CUINT,          /* unsigned int constant */
    TOK_CLONG,          /* long constant */
    TOK_CULONG,         /* unsigned long constant */
    TOK_CLLONG,         /* long long constant */
    TOK_CULLONG,        /* unsigned long long constant */
    TOK_CFLOAT,         /* float constant */
    TOK_CDOUBLE,        /* double constant */
    TOK_CLDOUBLE,       /* long double constant */
    TOK_CCHAR,          /* char constant */
    TOK_LCHAR,          /* wide char constant */
    TOK_STR,            /* string literal */
    TOK_LSTR,           /* wide string literal */

    /* Preprocessor specific */
    TOK_PPNUM,          /* preprocessor number */
    TOK_PPSTR,          /* preprocessor string */
    TOK_LINENUM,        /* line number info */
    TOK_LINEFEED,       /* line feed token */

    /* Special */
    TOK_EOF,            /* end of file */
    
    /*********************************************************************/
    /* Attribute identifiers */
    TOK_SECTION1,
    TOK_SECTION2,
    TOK_ALIGNED1,
    TOK_ALIGNED2,
    TOK_PACKED1,
    TOK_PACKED2,
    TOK_WEAK1,
    TOK_WEAK2,
    
    /*********************************************************************/
    /* Pragma tokens */
    TOK_pack,
    TOK_push_macro,
    TOK_pop_macro,
    TOK_once,
};

#endif /* _LPP_TOK_H */