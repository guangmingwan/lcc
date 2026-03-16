/*
 * lpp - Lightweight C PreProcessor
 * 基于 TCC 精简版，只保留预处理功能
 */

#include "lpp.h"
#if ONE_SOURCE
# include "libtcc.c"
#endif
#include "tcctools.c"

static const char help[] =
    "lpp - Lightweight C PreProcessor\n"
    "Usage: lpp [options...] [-o outfile] infile(s)...\n"
    "Options:\n"
    "  -o outfile   set output filename\n"
    "  -Idir        add include path 'dir'\n"
    "  -Dsym[=val]  define 'sym' with value 'val'\n"
    "  -Usym        undefine 'sym'\n"
    "  -nostdinc    do not use standard system include paths\n"
    "  -P           no #line output\n"
    "  -dD -dM      output #define directives\n"
    "  -v           show version\n"
    "  -h           show this help\n"
    "  -vv          show search paths\n"
    ;

static const char version[] =
    "lpp version 1.0 (based on TCC " TCC_VERSION ")\n"
    ;

static void print_dirs(const char *msg, char **paths, int nb_paths)
{
    int i;
    printf("%s:\n%s", msg, nb_paths ? "" : "  -\n");
    for(i = 0; i < nb_paths; i++)
        printf("  %s\n", paths[i]);
}

static void print_search_dirs(TCCState *s)
{
    printf("install: %s\n", s->tcc_lib_path);
    print_dirs("include", s->sysinclude_paths, s->nb_sysinclude_paths);
    print_dirs("libraries", s->library_paths, s->nb_library_paths);
    printf("libtcc1:\n  %s/%s\n", s->library_paths[0], CONFIG_TCC_CROSSPREFIX TCC_LIBTCC1);
}

static void set_environment(TCCState *s)
{
    char * path;

    path = getenv("C_INCLUDE_PATH");
    if(path != NULL) {
        tcc_add_sysinclude_path(s, path);
    }
    path = getenv("CPATH");
    if(path != NULL) {
        tcc_add_include_path(s, path);
    }
    path = getenv("LIBRARY_PATH");
    if(path != NULL) {
        tcc_add_library_path(s, path);
    }
}

static char *default_outputfile(TCCState *s, const char *first_file)
{
    char buf[1024];
    char *ext;
    const char *name = "a";

    if (first_file && strcmp(first_file, "-"))
        name = tcc_basename(first_file);
    if (strlen(name) + 4 >= sizeof buf)
        name = "a";
    strcpy(buf, name);
    ext = tcc_fileextension(buf);
    if ((s->just_deps || s->output_type == TCC_OUTPUT_OBJ) && !s->option_r && *ext)
        strcpy(ext, ".o");
    else
        strcpy(buf, "a.out");
    return tcc_strdup(buf);
}

int main(int argc, char **argv)
{
    TCCState *s;
    int ret, opt;
    const char *first_file;
    FILE *ppfp = stdout;

    s = tcc_new();
    opt = tcc_parse_args(s, &argc, &argv);

    if (opt == OPT_HELP) {
        fputs(help, stdout);
        tcc_delete(s);
        return 0;
    }
    if (opt == OPT_HELP2) {
        fputs(help, stdout);
        tcc_delete(s);
        return 0;
    }
    if (opt == OPT_V) {
        fputs(version, stdout);
        tcc_delete(s);
        return 0;
    }
    if (opt == OPT_PRINT_DIRS) {
        set_environment(s);
        tcc_set_output_type(s, TCC_OUTPUT_MEMORY);
        print_search_dirs(s);
        tcc_delete(s);
        return 0;
    }
    if (opt < 0) {
        tcc_delete(s);
        return 1;
    }

    /* 默认设置为预处理模式 */
    s->output_type = TCC_OUTPUT_PREPROCESS;

    if (s->nb_files == 0) {
        fprintf(stderr, "lpp: no input files\n");
        tcc_delete(s);
        return 1;
    }
    if (s->outfile && 0!=strcmp("-",s->outfile)) {
        ppfp = fopen(s->outfile, "wb");
        if (!ppfp) {
            fprintf(stderr, "lpp: could not write '%s'\n", s->outfile);
            tcc_delete(s);
            return 1;
        }
    }
    if (s->nb_errors) {
        tcc_delete(s);
        return 1;
    }

    set_environment(s);
    tcc_set_output_type(s, s->output_type);
    s->ppfp = ppfp;

    /* 预处理每个文件 */
    first_file = NULL;
    ret = 0;
    do {
        struct filespec *f = s->files[0];
        s->filetype = f->type;
        if (f->type & AFF_TYPE_LIB) {
            ret = tcc_add_library(s, f->name);
        } else {
            if (1 == s->verbose)
                printf("-> %s\n", f->name);
            if (!first_file)
                first_file = f->name;
            ret = tcc_add_file(s, f->name);
        }
    } while (0);

    if (s->output_type == TCC_OUTPUT_PREPROCESS) {
        ;
    } else if (0 == ret) {
        if (!s->outfile)
            s->outfile = default_outputfile(s, first_file);
        if (!s->just_deps)
            ret = tcc_output_file(s, s->outfile);
    }

    tcc_delete(s);
    if (ppfp && ppfp != stdout)
        fclose(ppfp);
    return ret;
}
