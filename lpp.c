/*
 * lpp.c - LavaX Preprocessor Main Entry
 * 
 * A standalone C preprocessor based on Tiny C Compiler
 * Copyright (c) 2001-2004 Fabrice Bellard
 * Modified for LavaX
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 */

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lpp.h"

#define LPP_VERSION "1.0.0"

/* Default include paths */
#ifndef CONFIG_SYSROOT
#define CONFIG_SYSROOT ""
#endif

#ifndef CONFIG_USR_INCLUDE
#define CONFIG_USR_INCLUDE "/usr/include"
#endif

static void print_usage(const char *prog)
{
    printf("LavaX Preprocessor (lpp) version %s\n", LPP_VERSION);
    printf("Based on Tiny C Compiler preprocessor\n\n");
    printf("Usage: %s [options] <input-file>\n\n", prog);
    printf("Options:\n");
    printf("  -E                  Preprocess only (default)\n");
    printf("  -o <file>           Output to <file>\n");
    printf("  -I <path>           Add include search path\n");
    printf("  -isystem <path>     Add system include search path\n");
    printf("  -D <sym[=val]>      Define symbol <sym> with optional value\n");
    printf("  -U <sym>            Undefine symbol <sym>\n");
    printf("  -P                  No line markers\n");
    printf("  -dM                 Output only macro definitions\n");
    printf("  -dD                 Output macro definitions and result\n");
    printf("  -M                  Output dependencies\n");
    printf("  -MD                 Output dependencies to .d file\n");
    printf("  -MF <file>          Write dependency output to <file>\n");
    printf("  -MT <target>        Set dependency target name\n");
    printf("  -MG                 Treat missing headers as generated\n");
    printf("  -MP                 Add phony targets for dependencies\n");
    printf("  -v                  Verbose output\n");
    printf("  -h, --help          Show this help\n");
    printf("  --version           Show version\n");
    printf("\n");
}

static void print_version(void)
{
    printf("lpp (LavaX Preprocessor) %s\n", LPP_VERSION);
    printf("Based on Tiny C Compiler preprocessor\n");
    printf("Copyright (c) 2001-2004 Fabrice Bellard\n");
    printf("Modified for LavaX\n");
}

/* Parse a -D option */
static void parse_define(LPPState *s, const char *optarg)
{
    char *eq = strchr(optarg, '=');
    if (eq) {
        char *sym = strdup(optarg);
        sym[eq - optarg] = '\0';
        lpp_define_symbol(s, sym, eq + 1);
        free(sym);
    } else {
        lpp_define_symbol(s, optarg, "1");
    }
}

int main(int argc, char **argv)
{
    LPPState *s;
    int opt;
    int preprocess_only = 1;
    int verbose = 0;
    char *output_file = NULL;
    char *input_file = NULL;
    char *dep_file = NULL;
    char *dep_target = NULL;
    int ret;
    
    /* Command line options */
    enum {
        OPT_VERSION = 1000,
    };
    
    static struct option long_options[] = {
        {"help",    no_argument,       0, 'h'},
        {"version", no_argument,       0, OPT_VERSION},
        {0, 0, 0, 0}
    };
    
    /* Create state */
    s = lpp_new();
    if (!s) {
        fprintf(stderr, "lpp: failed to initialize\n");
        return 1;
    }
    
    /* Parse command line options */
    while ((opt = getopt_long(argc, argv, "Eo:I:D:U:Pd:MvVh?", 
                              long_options, NULL)) != -1) {
        switch (opt) {
        case 'E':
            preprocess_only = 1;
            break;
            
        case 'o':
            output_file = optarg;
            break;
            
        case 'I':
            lpp_add_include_path(s, optarg);
            break;
            
        case 'D':
            parse_define(s, optarg);
            break;
            
        case 'U':
            lpp_undefine_symbol(s, optarg);
            break;
            
        case 'P':
            s->Pflag = 1;
            break;
            
        case 'd':
            s->dflag = optarg[0];
            break;
            
        case 'M':
            if (optind < argc && argv[optind][0] != '-') {
                if (strcmp(argv[optind], "D") == 0) {
                    s->gen_deps = 1;
                    optind++;
                } else if (strcmp(argv[optind], "G") == 0) {
                    s->gen_deps = 1;
                    /* MG flag - missing headers */
                    optind++;
                } else if (strcmp(argv[optind], "P") == 0) {
                    s->gen_deps = 1;
                    s->gen_phony_deps = 1;
                    optind++;
                } else if (strcmp(argv[optind], "F") == 0) {
                    optind++;
                    if (optind < argc) {
                        dep_file = argv[optind++];
                    }
                } else if (strcmp(argv[optind], "T") == 0) {
                    optind++;
                    if (optind < argc) {
                        dep_target = argv[optind++];
                    }
                } else {
                    s->just_deps = 1;  /* -M only */
                }
            } else {
                s->just_deps = 1;  /* -M only */
            }
            break;
            
        case 'v':
            verbose = 1;
            s->verbose = 1;
            break;
            
        case 'V':
            print_version();
            lpp_delete(s);
            return 0;
            
        case 'h':
        case '?':
            print_usage(argv[0]);
            lpp_delete(s);
            return (opt == 'h') ? 0 : 1;
            
        case OPT_VERSION:
            print_version();
            lpp_delete(s);
            return 0;
            
        default:
            fprintf(stderr, "lpp: unknown option: %c\n", opt);
            print_usage(argv[0]);
            lpp_delete(s);
            return 1;
        }
    }
    
    /* Check for input file */
    if (optind >= argc) {
        fprintf(stderr, "lpp: no input file\n");
        print_usage(argv[0]);
        lpp_delete(s);
        return 1;
    }
    
    input_file = argv[optind];
    
    /* Add default include paths */
    if (!s->nostdinc) {
        lpp_add_sysinclude_path(s, CONFIG_USR_INCLUDE);
        /* Add local directory */
        lpp_add_include_path(s, ".");
    }
    
    /* Open output file */
    if (output_file) {
        s->ppfp = fopen(output_file, "w");
        if (!s->ppfp) {
            fprintf(stderr, "lpp: cannot open output file: %s\n", output_file);
            lpp_delete(s);
            return 1;
        }
    } else {
        s->ppfp = stdout;
    }
    
    if (verbose) {
        fprintf(stderr, "lpp: preprocessing %s\n", input_file);
    }
    
    /* Run preprocessor */
    ret = lpp_preprocess(s, input_file);
    
    /* Close output file */
    if (s->ppfp && s->ppfp != stdout) {
        fclose(s->ppfp);
    }
    
    /* Cleanup */
    lpp_delete(s);
    
    if (verbose) {
        fprintf(stderr, "lpp: done (errors: %d)\n", ret);
    }
    
    return (ret != 0) ? 1 : 0;
}
