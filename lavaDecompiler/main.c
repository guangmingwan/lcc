#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../common/platform.h"
#include "../lavaCC/comm.h"
#include "../lavaCC/code.h"

#define LAV_HEADER_SIZE 16
#define MAX_LABELS 65536

typedef enum {
    ARG_NONE = 0,
    ARG_U8,
    ARG_I16,
    ARG_I32,
    ARG_ADDR,
    ARG_JUMP,
    ARG_ADDR_LEN,
    ARG_STRING,
    ARG_LETX,
    ARG_IDX
} ArgKind;

typedef struct {
    const char *name;
    ArgKind arg;
} OpInfo;

typedef struct {
    unsigned char *data;
    size_t size;
    int ram_bits;
    int debug_enabled;
    uint32_t debug_blob_offset;
    int screen_width;
    int screen_height;
    int graph_mode;
    int have_pen;
    int autoscreen;
} LavFile;

typedef struct {
    VAR *vars;
    int var_count;
    struct sstruct *structs;
    int struct_count;
} DebugInfo;

typedef struct {
    uint32_t targets[MAX_LABELS];
    size_t count;
} LabelTable;

static void collect_labels(const LavFile *lav, LabelTable *labels);
static int is_sequential_only(const LavFile *lav, uint32_t target);

typedef enum {
    MODE_DISASM = 0,
    MODE_PSEUDO_C
} OutputMode;

typedef struct {
    char *text;
    int is_const;
    int32_t const_value;
    int loop_step_suppressed;
} Expr;

typedef struct {
    Expr items[1024];
    int top;
    char result_expr[512];
    char pending_step[512];
    char recent_init[512];
    int recent_init_valid;
} ExprStack;

static const VAR *find_symbol_by_addr(const DebugInfo *dbg, uint32_t addr, int local, int current_funcid);
static int string_len_in_code(const LavFile *lav, size_t pos, unsigned char secret);
static uint32_t read_addr(const LavFile *lav, const unsigned char *p);
static size_t instruction_size(const LavFile *lav, size_t pos, unsigned char opcode, unsigned char secret);
static void emit_statement(FILE *out, int indent, const char *text);
static void stack_clear_pending_step(ExprStack *st);
static void pseudo_output_mark_last(int kind, const char *var);
static int parse_step_var(const char *stmt, char *var, size_t var_size);
static int parse_assignment_var(const char *stmt, char *var, size_t var_size);
static void emit_assignment(FILE *out, int indent, const char *stmt, const char *var);
static void emit_step_stmt(FILE *out, int indent, const char *stmt, const char *var);
static void emit_continue_stmt(FILE *out, int indent);
static void emit_while_header(FILE *out, int indent, const char *stmt, const char *var);

typedef struct {
    size_t pos;
    unsigned char opcode;
    size_t size;
    uint32_t jump_target;
} Instruction;

typedef enum {
    CFK_NONE = 0,
    CFK_WHILE,
    CFK_DO_WHILE,
    CFK_IF,
    CFK_IF_ELSE
} CfKind;

typedef struct {
    CfKind kind;
    size_t head_pos;
    size_t start_label;
    size_t else_pos;
    size_t end_pos;
    size_t suppress_goto_pos;
} CfPattern;

typedef struct {
    CfPattern items[256];
    int count;
} CfPatterns;

typedef struct {
    CfKind kind;
    size_t else_pos;
    size_t end_pos;
    size_t loop_start;
    int indent;
    int header_oneline;
    char init_stmt[512];
    char step_stmt[512];
} OpenBlock;

typedef struct {
    OpenBlock items[256];
    int count;
} OpenBlocks;

typedef struct {
    int active;
    int indent;
    char text[2048];
} PendingOutput;

static PendingOutput g_pending_outputs[4];
static int g_pending_output_count;

typedef struct {
    char (*lines)[2048];
    int *kind;
    char (*var)[128];
    int count;
    int capacity;
} PseudoOutput;

static PseudoOutput g_pseudo_output;

#define PO_INITIAL_CAPACITY 1024
#define PO_MAX_CAPACITY 65536

enum {
    PO_LINE_OTHER = 0,
    PO_LINE_ASSIGN,
    PO_LINE_WHILE,
    PO_LINE_STEP,
    PO_LINE_CONTINUE
};

static void pending_output_reset(void)
{
    memset(g_pending_outputs, 0, sizeof(g_pending_outputs));
    g_pending_output_count = 0;
}

static void pending_output_store(int indent, const char *text)
{
    if (g_pending_output_count >= (int)(sizeof(g_pending_outputs) / sizeof(g_pending_outputs[0]))) {
        int i;
        for (i = 1; i < g_pending_output_count; ++i) {
            g_pending_outputs[i - 1] = g_pending_outputs[i];
        }
        g_pending_output_count--;
    }
    g_pending_outputs[g_pending_output_count].active = 1;
    g_pending_outputs[g_pending_output_count].indent = indent;
    snprintf(g_pending_outputs[g_pending_output_count].text, sizeof(g_pending_outputs[g_pending_output_count].text), "%s", text ? text : "");
    g_pending_output_count++;
}

static void pending_output_flush(FILE *out)
{
    int i;
    for (i = 0; i < g_pending_output_count; ++i) {
        if (g_pending_outputs[i].active) {
            char var[128];
            if (parse_assignment_var(g_pending_outputs[i].text, var, sizeof(var))) {
                emit_assignment(out, g_pending_outputs[i].indent, g_pending_outputs[i].text, var);
            } else {
                emit_statement(out, g_pending_outputs[i].indent, g_pending_outputs[i].text);
            }
        }
    }
    pending_output_reset();
}

static void emit_assignment(FILE *out, int indent, const char *stmt, const char *var)
{
    emit_statement(out, indent, stmt);
    pseudo_output_mark_last(PO_LINE_ASSIGN, var);
}

static void emit_while_header(FILE *out, int indent, const char *stmt, const char *var)
{
    emit_statement(out, indent, stmt);
    pseudo_output_mark_last(PO_LINE_WHILE, var);
}

static void emit_step_stmt(FILE *out, int indent, const char *stmt, const char *var)
{
    emit_statement(out, indent, stmt);
    pseudo_output_mark_last(PO_LINE_STEP, var);
}

static void emit_continue_stmt(FILE *out, int indent)
{
    emit_statement(out, indent, "continue;");
    pseudo_output_mark_last(PO_LINE_CONTINUE, NULL);
}

static int pseudo_output_init(void)
{
    memset(&g_pseudo_output, 0, sizeof(g_pseudo_output));
    g_pseudo_output.capacity = PO_INITIAL_CAPACITY;
    g_pseudo_output.lines = (char (*)[2048])calloc((size_t)g_pseudo_output.capacity, sizeof(*g_pseudo_output.lines));
    g_pseudo_output.kind = (int *)calloc((size_t)g_pseudo_output.capacity, sizeof(*g_pseudo_output.kind));
    g_pseudo_output.var = (char (*)[128])calloc((size_t)g_pseudo_output.capacity, sizeof(*g_pseudo_output.var));
    if (!g_pseudo_output.lines || !g_pseudo_output.kind || !g_pseudo_output.var) {
        free(g_pseudo_output.lines);
        free(g_pseudo_output.kind);
        free(g_pseudo_output.var);
        memset(&g_pseudo_output, 0, sizeof(g_pseudo_output));
        return 0;
    }
    return 1;
}

static void pseudo_output_free(void)
{
    free(g_pseudo_output.lines);
    free(g_pseudo_output.kind);
    free(g_pseudo_output.var);
    memset(&g_pseudo_output, 0, sizeof(g_pseudo_output));
}

static int pseudo_output_ensure_capacity(void)
{
    if (g_pseudo_output.count < g_pseudo_output.capacity) {
        return 1;
    }
    if (g_pseudo_output.capacity >= PO_MAX_CAPACITY) {
        return 0;
    }
    int new_cap = g_pseudo_output.capacity * 2;
    if (new_cap > PO_MAX_CAPACITY) {
        new_cap = PO_MAX_CAPACITY;
    }
    char (*new_lines)[2048] = (char (*)[2048])realloc(g_pseudo_output.lines, (size_t)new_cap * sizeof(*new_lines));
    int *new_kind = (int *)realloc(g_pseudo_output.kind, (size_t)new_cap * sizeof(*new_kind));
    char (*new_var)[128] = (char (*)[128])realloc(g_pseudo_output.var, (size_t)new_cap * sizeof(*new_var));
    if (!new_lines || !new_kind || !new_var) {
        return 0;
    }
    g_pseudo_output.lines = new_lines;
    g_pseudo_output.kind = new_kind;
    g_pseudo_output.var = new_var;
    g_pseudo_output.capacity = new_cap;
    return 1;
}

static void pseudo_output_mark_last(int kind, const char *var)
{
    int idx = g_pseudo_output.count - 1;
    if (idx < 0) {
        return;
    }
    g_pseudo_output.kind[idx] = kind;
    snprintf(g_pseudo_output.var[idx], sizeof(g_pseudo_output.var[idx]), "%s", var ? var : "");
}

static const OpInfo base_ops[0x76] = {
    [0x00] = {"sn_err", ARG_NONE},
    [0x01] = {"push_char", ARG_U8},
    [0x02] = {"push_int", ARG_I16},
    [0x03] = {"push_long", ARG_I32},
    [0x04] = {"push_vchar", ARG_ADDR},
    [0x05] = {"push_vint", ARG_ADDR},
    [0x06] = {"push_vlong", ARG_ADDR},
    [0x07] = {"push_gchar", ARG_ADDR},
    [0x08] = {"push_gint", ARG_ADDR},
    [0x09] = {"push_glong", ARG_ADDR},
    [0x0A] = {"push_achar", ARG_ADDR},
    [0x0B] = {"push_aint", ARG_ADDR},
    [0x0C] = {"push_along", ARG_ADDR},
    [0x0D] = {"push_string", ARG_STRING},
    [0x0E] = {"push_lvchar", ARG_ADDR},
    [0x0F] = {"push_lvint", ARG_ADDR},
    [0x10] = {"push_lvlong", ARG_ADDR},
    [0x11] = {"push_lgchar", ARG_ADDR},
    [0x12] = {"push_lgint", ARG_ADDR},
    [0x13] = {"push_lglong", ARG_ADDR},
    [0x14] = {"push_lachar", ARG_ADDR},
    [0x15] = {"push_laint", ARG_ADDR},
    [0x16] = {"push_lalong", ARG_ADDR},
    [0x17] = {"push_along_alias", ARG_ADDR},
    [0x18] = {"push_lalong_alias", ARG_ADDR},
    [0x19] = {"push_llong", ARG_ADDR},
    [0x1A] = {"push_text", ARG_NONE},
    [0x1B] = {"push_graph", ARG_NONE},
    [0x1C] = {"push_sub0", ARG_NONE},
    [0x1D] = {"cal_inc", ARG_NONE},
    [0x1E] = {"cal_dec", ARG_NONE},
    [0x1F] = {"cal_INC", ARG_NONE},
    [0x20] = {"cal_DEC", ARG_NONE},
    [0x21] = {"cal_add", ARG_NONE},
    [0x22] = {"cal_sub", ARG_NONE},
    [0x23] = {"cal_and", ARG_NONE},
    [0x24] = {"cal_or", ARG_NONE},
    [0x25] = {"push_not", ARG_NONE},
    [0x26] = {"cal_xor", ARG_NONE},
    [0x27] = {"cal_land", ARG_NONE},
    [0x28] = {"cal_lor", ARG_NONE},
    [0x29] = {"cal_lnot", ARG_NONE},
    [0x2A] = {"cal_mul", ARG_NONE},
    [0x2B] = {"cal_div", ARG_NONE},
    [0x2C] = {"cal_mod", ARG_NONE},
    [0x2D] = {"cal_lshift", ARG_NONE},
    [0x2E] = {"cal_rshift", ARG_NONE},
    [0x2F] = {"cal_equ", ARG_NONE},
    [0x30] = {"cal_neq", ARG_NONE},
    [0x31] = {"cal_le", ARG_NONE},
    [0x32] = {"cal_ge", ARG_NONE},
    [0x33] = {"cal_great", ARG_NONE},
    [0x34] = {"cal_less", ARG_NONE},
    [0x35] = {"c_let", ARG_NONE},
    [0x36] = {"c_ptr", ARG_NONE},
    [0x37] = {"c_cptr", ARG_NONE},
    [0x38] = {"pop_val", ARG_NONE},
    [0x39] = {"c_jmpe", ARG_JUMP},
    [0x3A] = {"c_jmpn", ARG_JUMP},
    [0x3B] = {"c_jmp", ARG_JUMP},
    [0x3C] = {"set_sp", ARG_ADDR},
    [0x3D] = {"c_call", ARG_JUMP},
    [0x3E] = {"add_bp", ARG_ADDR_LEN},
    [0x3F] = {"sub_bp", ARG_NONE},
    [0x40] = {"good_exit", ARG_NONE},
    [0x41] = {"c_preset", ARG_ADDR_LEN},
    [0x42] = {"push_gbuf", ARG_NONE},
    [0x43] = {"c_secret", ARG_U8},
    [0x44] = {"c_loadall", ARG_NONE},
    [0x45] = {"cal_qadd", ARG_I16},
    [0x46] = {"cal_qsub", ARG_I16},
    [0x47] = {"cal_qmul", ARG_I16},
    [0x48] = {"cal_qdiv", ARG_I16},
    [0x49] = {"cal_qmod", ARG_I16},
    [0x4A] = {"cal_qlshift", ARG_I16},
    [0x4B] = {"cal_qrshift", ARG_I16},
    [0x4C] = {"cal_qequ", ARG_I16},
    [0x4D] = {"cal_qneq", ARG_I16},
    [0x4E] = {"cal_qgreat", ARG_I16},
    [0x4F] = {"cal_qless", ARG_I16},
    [0x50] = {"cal_qge", ARG_I16},
    [0x51] = {"cal_qle", ARG_I16},
    [0x52] = {"c_iptr", ARG_NONE},
    [0x53] = {"c_lptr", ARG_NONE},
    [0x54] = {"c_icf", ARG_NONE},
    [0x55] = {"c_fci", ARG_NONE},
    [0x56] = {"cal_addff", ARG_NONE},
    [0x57] = {"cal_addf", ARG_NONE},
    [0x58] = {"cal_add0f", ARG_NONE},
    [0x59] = {"cal_subff", ARG_NONE},
    [0x5A] = {"cal_subf", ARG_NONE},
    [0x5B] = {"cal_sub0f", ARG_NONE},
    [0x5C] = {"cal_mulff", ARG_NONE},
    [0x5D] = {"cal_mulf", ARG_NONE},
    [0x5E] = {"cal_mul0f", ARG_NONE},
    [0x5F] = {"cal_divff", ARG_NONE},
    [0x60] = {"cal_divf", ARG_NONE},
    [0x61] = {"cal_div0f", ARG_NONE},
    [0x62] = {"push_sub0f", ARG_NONE},
    [0x63] = {"cal_lessf", ARG_NONE},
    [0x64] = {"cal_greatf", ARG_NONE},
    [0x65] = {"cal_equf", ARG_NONE},
    [0x66] = {"cal_neqf", ARG_NONE},
    [0x67] = {"cal_lef", ARG_NONE},
    [0x68] = {"cal_gef", ARG_NONE},
    [0x69] = {"c_f0", ARG_NONE},
    [0x6A] = {"c_ciptr", ARG_NONE},
    [0x6B] = {"c_clptr", ARG_NONE},
    [0x6C] = {"c_lcc", ARG_NONE},
    [0x6D] = {"c_lci", ARG_NONE},
    [0x6E] = {"c_letx", ARG_LETX},
    [0x6F] = {"push_ax", ARG_ADDR},
    [0x70] = {"cal_idx", ARG_IDX},
    [0x71] = {"c_pass", ARG_U8},
    [0x72] = {"c_void", ARG_NONE},
    [0x73] = {"c_debug", ARG_JUMP},
    [0x74] = {"c_funcid", ARG_JUMP},
    [0x75] = {"c_fcall", ARG_NONE}
};

static const char *const sys_ops[0x58] = {
    [0x00] = "c_putchar",
    [0x01] = "c_getchar",
    [0x02] = "c_printf",
    [0x03] = "c_strcpy",
    [0x04] = "c_strlen",
    [0x05] = "c_setscreen",
    [0x06] = "c_updatelcd",
    [0x07] = "c_delay",
    [0x08] = "c_writeblock",
    [0x09] = "c_refresh",
    [0x0A] = "c_textout",
    [0x0B] = "c_block",
    [0x0C] = "c_rectangle",
    [0x0D] = "c_exit",
    [0x0E] = "c_clearscreen",
    [0x0F] = "c_abs",
    [0x10] = "c_rand",
    [0x11] = "c_srand",
    [0x12] = "c_locate",
    [0x13] = "c_inkey",
    [0x14] = "c_point",
    [0x15] = "c_getpoint",
    [0x16] = "c_line",
    [0x17] = "c_box",
    [0x18] = "c_circle",
    [0x19] = "c_ellipse",
    [0x1A] = "c_beep",
    [0x1B] = "c_isalnum",
    [0x1C] = "c_isalpha",
    [0x1D] = "c_iscntrl",
    [0x1E] = "c_isdigit",
    [0x1F] = "c_isgraph",
    [0x20] = "c_islower",
    [0x21] = "c_isprint",
    [0x22] = "c_ispunct",
    [0x23] = "c_isspace",
    [0x24] = "c_isupper",
    [0x25] = "c_isxdigit",
    [0x26] = "c_strcat",
    [0x27] = "c_strchr",
    [0x28] = "c_strcmp",
    [0x29] = "c_strstr",
    [0x2A] = "c_tolower",
    [0x2B] = "c_toupper",
    [0x2C] = "c_memset",
    [0x2D] = "c_memcpy",
    [0x2E] = "c_fopen",
    [0x2F] = "c_fclose",
    [0x30] = "c_fread",
    [0x31] = "c_fwrite",
    [0x32] = "c_fseek",
    [0x33] = "c_ftell",
    [0x34] = "c_feof",
    [0x35] = "c_rewind",
    [0x36] = "c_getc",
    [0x37] = "c_putc",
    [0x38] = "c_sprintf",
    [0x39] = "c_makedir",
    [0x3A] = "c_deletefile",
    [0x3B] = "c_getms",
    [0x3C] = "c_checkkey",
    [0x3D] = "c_memmove",
    [0x3E] = "c_crc16",
    [0x3F] = "c_jiami",
    [0x40] = "c_chdir",
    [0x41] = "c_filelist",
    [0x42] = "c_gettime",
    [0x43] = "c_settime",
    [0x44] = "c_getword",
    [0x45] = "c_xdraw",
    [0x46] = "c_releasekey",
    [0x47] = "c_getblock",
    [0x48] = "c_sin",
    [0x49] = "c_cos",
    [0x4A] = "c_fill",
    [0x4B] = "c_setgraphmode",
    [0x4C] = "c_setbgcolor",
    [0x4D] = "c_setfgcolor",
    [0x4E] = "c_setlist",
    [0x4F] = "c_fade",
    [0x50] = "c_exec",
    [0x51] = "c_findfile",
    [0x52] = "c_getfilenum",
    [0x53] = "c_system",
    [0x54] = "c_math",
    [0x55] = "c_setpalette",
    [0x56] = "c_getcmdline",
    [0x57] = "c_oem"
};

#define LDC_VERSION "1.0.0"

static void usage(const char *prog)
{
    printf("LavaX Bytecode Decompiler (ldc) v%s\n", LDC_VERSION);
    printf("Usage: %s <input.lav> [options]\n\n", prog);
    printf("Options:\n");
    printf("  -o <file>     Write output to file (default: stdout)\n");
    printf("  --pseudo-c    Output pseudo-C code instead of disassembly\n");
    printf("  -h, --help    Show this help message\n\n");
    printf("Examples:\n");
    printf("  %s program.lav                    # Disassemble to stdout\n", prog);
    printf("  %s program.lav -o disasm.txt      # Disassemble to file\n", prog);
    printf("  %s program.lav --pseudo-c         # Generate pseudo-C code\n", prog);
}

static char *xstrdup(const char *s)
{
    size_t len;
    char *p;
    if (!s) {
        return NULL;
    }
    len = strlen(s) + 1;
    p = (char *)malloc(len);
    if (!p) {
        return NULL;
    }
    memcpy(p, s, len);
    return p;
}

static Expr make_expr_text(const char *text)
{
    Expr e;
    if (text) {
        e.text = xstrdup(text);
        if (!e.text) {
            static char fallback_text[] = "<oom>";
            e.text = fallback_text;
        }
    } else {
        static char fallback_text[] = "<?>";
        e.text = fallback_text;
    }
    e.is_const = 0;
    e.const_value = 0;
    e.loop_step_suppressed = 0;
    return e;
}

static Expr make_expr_const(int32_t value)
{
    static char const_buf[32];
    Expr e;
    snprintf(const_buf, sizeof(const_buf), "%d", (int)value);
    e.text = xstrdup(const_buf);
    if (!e.text) {
        static char fallback_text[] = "<oom>";
        e.text = fallback_text;
    }
    e.is_const = 1;
    e.const_value = value;
    e.loop_step_suppressed = 0;
    return e;
}

static int is_static_expr_text(const char *text)
{
    return (text && (strcmp(text, "<?>" ) == 0 || strcmp(text, "<oom>") == 0 || strcmp(text, "<?> ") == 0));
}

static void free_expr(Expr *e)
{
    if (e->text && !is_static_expr_text(e->text)) {
        free(e->text);
    }
    e->text = NULL;
    e->is_const = 0;
    e->const_value = 0;
    e->loop_step_suppressed = 0;
}

static void stack_init(ExprStack *st)
{
    memset(st, 0, sizeof(*st));
}

static void stack_push(ExprStack *st, Expr e)
{
    if (st->top >= (int)(sizeof(st->items) / sizeof(st->items[0]))) {
        free_expr(&e);
        return;
    }
    st->items[st->top++] = e;
}

static Expr stack_pop(ExprStack *st)
{
    static Expr empty = { .text = (char *)"<?>", .is_const = 0, .const_value = 0, .loop_step_suppressed = 0 };
    if (st->top <= 0) {
        return empty;
    }
    return st->items[--st->top];
}

static const char *expr_cstr(const Expr *e)
{
    return (e && e->text) ? e->text : "<?>";
}

static void stack_push_text(ExprStack *st, const char *text)
{
    stack_push(st, make_expr_text(text));
}

static void stack_push_binary(ExprStack *st, const char *op)
{
    Expr rhs = stack_pop(st);
    Expr lhs = stack_pop(st);
    char buf[1024];
    snprintf(buf, sizeof(buf), "(%s %s %s)", expr_cstr(&lhs), op, expr_cstr(&rhs));
    stack_push_text(st, buf);
    free_expr(&lhs);
    free_expr(&rhs);
}

static void stack_push_cmp_immediate(ExprStack *st, const char *op, int32_t imm)
{
    Expr lhs = stack_pop(st);
    char buf[1024];
    snprintf(buf, sizeof(buf), "(%s %s %d)", expr_cstr(&lhs), op, (int)imm);
    stack_push_text(st, buf);
    free_expr(&lhs);
}

static void maybe_emit_loop_step(FILE *out, ExprStack *st, int indent)
{
    if (st->pending_step[0]) {
        char stmt[1200];
        snprintf(stmt, sizeof(stmt), "%s;", st->pending_step);
        {
            char var[128];
            if (parse_step_var(st->pending_step, var, sizeof(var))) {
                emit_step_stmt(out, indent, stmt, var);
            } else {
                emit_statement(out, indent, stmt);
            }
        }
        stack_clear_pending_step(st);
        return;
    }
    if (st->top > 0) {
        Expr *top = &st->items[st->top - 1];
        if (top->loop_step_suppressed && top->text) {
            char stmt[1200];
            snprintf(stmt, sizeof(stmt), "%s;", top->text);
            {
                char var[128];
                if (parse_step_var(top->text, var, sizeof(var))) {
                    emit_step_stmt(out, indent, stmt, var);
                } else {
                    emit_statement(out, indent, stmt);
                }
            }
            top->loop_step_suppressed = 0;
        }
    }
}

static void stack_push_unary_prefix(ExprStack *st, const char *op)
{
    Expr val = stack_pop(st);
    char buf[1024];
    snprintf(buf, sizeof(buf), "(%s%s)", op, expr_cstr(&val));
    stack_push_text(st, buf);
    free_expr(&val);
}

static const VAR *find_function_symbol(const DebugInfo *dbg, int funcid)
{
    int i;
    if (!dbg || !dbg->vars) {
        return NULL;
    }
    for (i = 0; i < dbg->var_count; ++i) {
        if (dbg->vars[i].func_id == -funcid) {
            return &dbg->vars[i];
        }
    }
    return NULL;
}

static void format_addr_symbol(char *buf, size_t buf_size, const DebugInfo *dbg, uint32_t addr, int local, int current_funcid)
{
    const VAR *v = find_symbol_by_addr(dbg, addr, local, current_funcid);
    if (v) {
        snprintf(buf, buf_size, "%s", v->name);
    } else if (local) {
        snprintf(buf, buf_size, "local_0x%X", (unsigned)addr);
    } else {
        snprintf(buf, buf_size, "global_0x%X", (unsigned)addr);
    }
}

static int decode_typed_pointer(int32_t raw, int ram_bits, uint32_t *addr, int *size, int *is_local)
{
    if (ram_bits > 16) {
        *is_local = (raw & (int32_t)0x80000000u) ? 1 : 0;
        *size = (int)((raw >> 24) & 0x7f);
        *addr = (uint32_t)raw & 0x00ffffffu;
    } else {
        *is_local = (raw & 0x00800000) ? 1 : 0;
        *size = (int)((raw >> 16) & 0x7f);
        *addr = (uint32_t)raw & 0x0000ffffu;
    }
    return (*size == 1 || *size == 2 || *size == 4);
}

static void pointer_target_text(char *buf, size_t buf_size, const LavFile *lav, const DebugInfo *dbg, int32_t raw, int current_funcid)
{
    uint32_t addr;
    int size;
    int is_local;
    char name[128];
    if (decode_typed_pointer(raw, lav->ram_bits, &addr, &size, &is_local)) {
        format_addr_symbol(name, sizeof(name), dbg, addr, is_local, current_funcid);
        snprintf(buf, buf_size, "%s", name);
    } else {
        snprintf(buf, buf_size, "*(0x%X)", (unsigned)raw);
    }
}

/* 外部函数声明：GBK 转 UTF-8 编码（用于 Linux 平台） */
extern int gb_to_utf8(char* gb, char* utf8);

/* 检测是否是 GBK 中文字符的第一个字节 */
static int is_gbk_first_byte(unsigned char ch)
{
    return (ch >= 0x81 && ch <= 0xFE);
}

/* 检测是否是 GBK 中文字符的第二个字节 */
static int is_gbk_second_byte(unsigned char ch)
{
    return ((ch >= 0x40 && ch <= 0x7E) || (ch >= 0x80 && ch <= 0xFE));
}

static char *decode_string_literal(const LavFile *lav, size_t pos, unsigned char secret)
{
    int slen = string_len_in_code(lav, pos, secret);
    int i;
    unsigned char *tmp;
    char *out;
    size_t out_pos = 0;
    if (slen <= 0) {
        return xstrdup("\"\"");
    }
    tmp = (unsigned char *)malloc((size_t)slen);
    if (!tmp) {
        return xstrdup("\"<oom>\"");
    }
    for (i = 0; i < slen; ++i) {
        tmp[i] = lav->data[pos + (size_t)i] ^ secret;
    }
    
#if defined(_WIN32) || defined(__MINGW32__) || defined(__CYGWIN__) || defined(_MSC_VER)
    /* Windows 平台：直接输出 GBK 编码的中文，不转义 */
    out = (char *)malloc((size_t)slen * 4 + 4);
    if (!out) {
        free(tmp);
        return xstrdup("\"<oom>\"");
    }
    out[out_pos++] = '"';
    for (i = 0; i < slen - 1; ++i) {
        unsigned char ch = tmp[i];
        if (ch == '\\' || ch == '"') {
            out[out_pos++] = '\\';
            out[out_pos++] = (char)ch;
        } else if (ch == '\n') {
            out[out_pos++] = '\\';
            out[out_pos++] = 'n';
        } else if (ch == '\r') {
            out[out_pos++] = '\\';
            out[out_pos++] = 'r';
        } else if (ch == '\t') {
            out[out_pos++] = '\\';
            out[out_pos++] = 't';
        } else if (is_gbk_first_byte(ch) && i + 1 < slen - 1 && is_gbk_second_byte(tmp[i + 1])) {
            /* GBK 中文字符：直接输出两个字节，不转义 */
            out[out_pos++] = (char)ch;
            out[out_pos++] = (char)tmp[++i];
        } else if (ch >= 0x20 && ch < 0x7F) {
            /* 可打印 ASCII 字符 */
            out[out_pos++] = (char)ch;
        } else {
            snprintf(out + out_pos, 5, "\\x%02X", ch);
            out_pos += 4;
        }
    }
    out[out_pos++] = '"';
    out[out_pos] = '\0';
#else
    /* Linux/其他平台：将 GBK 转换为 UTF-8 后输出，中文不转义 */
    /* 先创建一个临时缓冲区存储转换后的 UTF-8 字符串 */
    char *utf8_buf = (char *)malloc((size_t)slen * 3 + 1);
    if (!utf8_buf) {
        free(tmp);
        return xstrdup("\"<oom>\"");
    }
    
    /* 逐字符处理，将 GBK 转换为 UTF-8 */
    size_t utf8_pos = 0;
    for (i = 0; i < slen - 1; ++i) {
        unsigned char ch = tmp[i];
        if (is_gbk_first_byte(ch) && i + 1 < slen - 1 && is_gbk_second_byte(tmp[i + 1])) {
            /* GBK 中文字符：转换为 UTF-8 */
            char gbk_char[3] = { (char)ch, (char)tmp[i + 1], '\0' };
            char utf8_char[4] = {0};
            gb_to_utf8(gbk_char, utf8_char);
            size_t utf8_len = strlen(utf8_char);
            memcpy(utf8_buf + utf8_pos, utf8_char, utf8_len);
            utf8_pos += utf8_len;
            ++i; /* 跳过第二个字节 */
        } else {
            utf8_buf[utf8_pos++] = (char)ch;
        }
    }
    utf8_buf[utf8_pos] = '\0';
    
    /* 分配输出缓冲区并处理转义字符 */
    out = (char *)malloc(utf8_pos * 4 + 4);
    if (!out) {
        free(tmp);
        free(utf8_buf);
        return xstrdup("\"<oom>\"");
    }
    out[out_pos++] = '"';
    for (i = 0; i < (int)utf8_pos; ++i) {
        unsigned char ch = (unsigned char)utf8_buf[i];
        if (ch == '\\' || ch == '"') {
            out[out_pos++] = '\\';
            out[out_pos++] = (char)ch;
        } else if (ch == '\n') {
            out[out_pos++] = '\\';
            out[out_pos++] = 'n';
        } else if (ch == '\r') {
            out[out_pos++] = '\\';
            out[out_pos++] = 'r';
        } else if (ch == '\t') {
            out[out_pos++] = '\\';
            out[out_pos++] = 't';
        } else if (ch >= 0x80 || (ch >= 0x20 && ch < 0x7F)) {
            /* UTF-8 多字节字符或可打印 ASCII 字符：直接输出 */
            out[out_pos++] = (char)ch;
        } else {
            snprintf(out + out_pos, 5, "\\x%02X", ch);
            out_pos += 4;
        }
    }
    out[out_pos++] = '"';
    out[out_pos] = '\0';
    free(utf8_buf);
#endif
    
    free(tmp);
    return out;
}

static int syscall_fixed_arity(unsigned idx)
{
    switch (idx) {
    case 0x00: return 1;
    case 0x01: return 0;
    case 0x03: return 2;
    case 0x04: return 1;
    case 0x05: return 1;
    case 0x07: return 1;
    case 0x09: return 0;
    case 0x0D: return 1;
    case 0x0F: return 1;
    case 0x10: return 0;
    case 0x11: return 1;
    case 0x12: return 2;
    case 0x16: return 5;
    case 0x17: return 5;
    case 0x18: return 4;
    case 0x19: return 5;
    case 0x2C: return 3;
    case 0x2D: return 3;
    default: return -1;
    }
}

static int syscall_returns_value(unsigned idx)
{
    switch (idx) {
    case 0x00:
    case 0x09:
    case 0x0D:
        return 0;
    default:
        return 1;
    }
}

static int is_cond_jump(unsigned char opcode)
{
    return opcode == 0x39 || opcode == 0x3A;
}

static int is_uncond_jump(unsigned char opcode)
{
    return opcode == 0x3B;
}

static size_t decode_instruction_stream(const LavFile *lav, Instruction *insts, size_t max_insts)
{
    size_t pos = LAV_HEADER_SIZE;
    size_t count = 0;
    unsigned char secret = 0;

    while (pos < lav->size && count < max_insts) {
        unsigned char opcode = lav->data[pos];
        size_t size = instruction_size(lav, pos, opcode, secret);
        Instruction *ins = &insts[count++];
        ins->pos = pos;
        ins->opcode = opcode;
        ins->size = size;
        ins->jump_target = 0;
        if (!(opcode & 0x80) && opcode < sizeof(base_ops) / sizeof(base_ops[0]) && base_ops[opcode].arg == ARG_JUMP) {
            ins->jump_target = read_addr(lav, lav->data + pos + 1);
        }
        if (!(opcode & 0x80) && opcode == 0x43 && pos + 1 < lav->size) {
            secret = lav->data[pos + 1];
        }
        if (size == 0) {
            break;
        }
        pos += size;
        if (lav->debug_enabled && lav->debug_blob_offset > 0 && pos >= lav->debug_blob_offset) {
            break;
        }
    }
    return count;
}

static CfPattern *add_pattern(CfPatterns *patterns)
{
    if (patterns->count >= (int)(sizeof(patterns->items) / sizeof(patterns->items[0]))) {
        return NULL;
    }
    return &patterns->items[patterns->count++];
}

static const CfPattern *find_pattern_at(const CfPatterns *patterns, size_t pos)
{
    int i;
    for (i = 0; i < patterns->count; ++i) {
        if (patterns->items[i].head_pos == pos) {
            return &patterns->items[i];
        }
    }
    return NULL;
}

static const CfPattern *find_do_while_start(const CfPatterns *patterns, size_t pos)
{
    int i;
    for (i = 0; i < patterns->count; ++i) {
        if (patterns->items[i].kind == CFK_DO_WHILE && patterns->items[i].start_label == pos) {
            return &patterns->items[i];
        }
    }
    return NULL;
}

static int should_suppress_jump(const CfPatterns *patterns, size_t pos)
{
    int i;
    for (i = 0; i < patterns->count; ++i) {
        if (patterns->items[i].kind != CFK_WHILE && patterns->items[i].suppress_goto_pos == pos) {
            return 1;
        }
    }
    return 0;
}

static int is_loop_start_pos(const CfPatterns *patterns, size_t pos)
{
    int i;
    for (i = 0; i < patterns->count; ++i) {
        if ((patterns->items[i].kind == CFK_WHILE || patterns->items[i].kind == CFK_DO_WHILE) && patterns->items[i].start_label == pos) {
            return 1;
        }
    }
    return 0;
}

static void analyze_control_flow(const Instruction *insts, size_t count, CfPatterns *patterns)
{
    size_t i;
    memset(patterns, 0, sizeof(*patterns));

    for (i = 0; i < count; ++i) {
        const Instruction *ins = &insts[i];
        if (!(is_cond_jump(ins->opcode))) {
            continue;
        }

        if (ins->jump_target < ins->pos) {
            CfPattern *p = add_pattern(patterns);
            if (p) {
                p->kind = CFK_DO_WHILE;
                p->head_pos = ins->pos;
                p->start_label = ins->jump_target;
                p->else_pos = 0;
                p->end_pos = ins->pos + ins->size;
                p->suppress_goto_pos = 0;
            }
            continue;
        }

        if (ins->jump_target > ins->pos) {
            size_t j;
            const Instruction *backedge = NULL;
            for (j = i + 1; j < count && insts[j].pos < ins->jump_target; ++j) {
                if (is_uncond_jump(insts[j].opcode) && insts[j].jump_target <= ins->pos) {
                    backedge = &insts[j];
                }
            }
            if (backedge) {
                CfPattern *p = add_pattern(patterns);
                if (p) {
                    p->kind = CFK_WHILE;
                    p->head_pos = ins->pos;
                    p->start_label = backedge->jump_target;
                    p->else_pos = 0;
                    p->end_pos = ins->jump_target;
                    p->suppress_goto_pos = backedge->pos;
                }
                continue;
            }
        }

        if (i > 0) {
            const Instruction *prev = &insts[i - 1];
            if (is_uncond_jump(prev->opcode) && prev->jump_target < ins->pos && ins->jump_target > ins->pos) {
                CfPattern *p = add_pattern(patterns);
                if (p) {
                    p->kind = CFK_WHILE;
                    p->head_pos = ins->pos;
                    p->start_label = prev->jump_target;
                    p->else_pos = 0;
                    p->end_pos = ins->jump_target;
                    p->suppress_goto_pos = prev->pos;
                }
                continue;
            }
        }

        if (i + 1 < count) {
            size_t j;
            for (j = i + 1; j < count; ++j) {
                const Instruction *mid = &insts[j];
                if (!is_uncond_jump(mid->opcode)) {
                    continue;
                }
                if (mid->pos < ins->jump_target && mid->jump_target > ins->jump_target) {
                    CfPattern *p = add_pattern(patterns);
                    if (p) {
                        p->kind = CFK_IF_ELSE;
                        p->head_pos = ins->pos;
                        p->start_label = 0;
                        p->else_pos = ins->jump_target;
                        p->end_pos = mid->jump_target;
                        p->suppress_goto_pos = mid->pos;
                    }
                    break;
                }
            }
            if (j < count) {
                continue;
            }
        }

        {
            CfPattern *p = add_pattern(patterns);
            if (p) {
                p->kind = CFK_IF;
                p->head_pos = ins->pos;
                p->start_label = 0;
                p->else_pos = 0;
                p->end_pos = ins->jump_target;
                p->suppress_goto_pos = 0;
            }
        }
    }
}

static void open_block_push(OpenBlocks *blocks, OpenBlock block)
{
    if (blocks->count < (int)(sizeof(blocks->items) / sizeof(blocks->items[0]))) {
        blocks->items[blocks->count++] = block;
    }
}

static void close_blocks_at(FILE *out, OpenBlocks *blocks, size_t pos, int *indent)
{
    pending_output_flush(out);
    while (blocks->count > 0) {
        OpenBlock *top = &blocks->items[blocks->count - 1];
        if (top->kind == CFK_DO_WHILE && top->end_pos == pos) {
            *indent = top->indent;
            emit_statement(out, *indent, "} while (...);");
            blocks->count--;
            continue;
        }
        if (top->kind == CFK_IF_ELSE && top->else_pos == pos) {
            *indent = top->indent;
            emit_statement(out, *indent, "} else {");
            top->kind = CFK_IF;
            top->else_pos = 0;
            *indent = top->indent + 1;
            break;
        }
        if (top->end_pos == pos) {
            *indent = top->indent;
            emit_statement(out, *indent, "}");
            blocks->count--;
            continue;
        }
        break;
    }
}

static void close_all_blocks(FILE *out, OpenBlocks *blocks, int *indent)
{
    pending_output_flush(out);
    while (blocks->count > 0) {
        OpenBlock *top = &blocks->items[blocks->count - 1];
        *indent = top->indent;
        if (top->kind == CFK_DO_WHILE) {
            emit_statement(out, *indent, "} while (...);");
        } else {
            emit_statement(out, *indent, "}");
        }
        blocks->count--;
    }
}

static const OpenBlock *find_enclosing_loop(const OpenBlocks *blocks, size_t pos)
{
    int i;
    for (i = blocks->count - 1; i >= 0; --i) {
        const OpenBlock *b = &blocks->items[i];
        if ((b->kind == CFK_WHILE || b->kind == CFK_DO_WHILE) && pos < b->end_pos) {
            return b;
        }
    }
    return NULL;
}

static uint16_t read_u16(const unsigned char *p)
{
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

static uint32_t read_u24(const unsigned char *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16);
}

static uint32_t read_u32(const unsigned char *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static int32_t read_i16(const unsigned char *p)
{
    int32_t v = (int32_t)read_u16(p);
    if (v & 0x8000) {
        v |= (int32_t)0xffff0000u;
    }
    return v;
}

static int32_t read_i32(const unsigned char *p)
{
    return (int32_t)read_u32(p);
}

static uint32_t read_addr(const LavFile *lav, const unsigned char *p)
{
    if (lav->ram_bits > 16) {
        return read_u24(p);
    }
    return read_u16(p);
}

static int addr_size(const LavFile *lav)
{
    return lav->ram_bits > 16 ? 3 : 2;
}

static int load_file(const char *path, LavFile *lav)
{
    FILE *fp;
    long size;

    memset(lav, 0, sizeof(*lav));
    fp = fopen(path, "rb");
    if (!fp) {
        eprintf("error: cannot open %s\n", path);
        return 0;
    }
    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        eprintf("error: failed to seek %s\n", path);
        return 0;
    }
    size = ftell(fp);
    if (size < 0 || size < LAV_HEADER_SIZE) {
        fclose(fp);
        eprintf("error: invalid .lav file size\n");
        return 0;
    }
    if (fseek(fp, 0, SEEK_SET) != 0) {
        fclose(fp);
        eprintf("error: failed to rewind %s\n", path);
        return 0;
    }

    lav->data = (unsigned char *)malloc((size_t)size);
    if (!lav->data) {
        fclose(fp);
        eprintf("error: out of memory\n");
        return 0;
    }
    if (fread(lav->data, 1, (size_t)size, fp) != (size_t)size) {
        fclose(fp);
        free(lav->data);
        memset(lav, 0, sizeof(*lav));
        eprintf("error: failed to read %s\n", path);
        return 0;
    }
    fclose(fp);

    lav->size = (size_t)size;
    lav->ram_bits = (lav->data[8] & 0x10) ? 32 : ((lav->data[8] & 0x80) ? 24 : 16);
    lav->screen_width = lav->data[9] ? ((int)lav->data[9] << 4) : 160;
    lav->screen_height = lav->data[10] ? ((int)lav->data[10] << 4) : 80;
    lav->have_pen = (lav->data[8] & 1) ? 1 : 0;
    lav->autoscreen = (lav->data[8] & 2) ? 1 : 0;
    switch (lav->data[8] & 0x60) {
    case 0x40:
        lav->graph_mode = 4;
        break;
    case 0x60:
        lav->graph_mode = 8;
        break;
    default:
        lav->graph_mode = 1;
        break;
    }

    if (lav->size >= 0x16 && lav->data[0] == 'L' && lav->data[1] == 'A' && lav->data[2] == 'V') {
        if (lav->data[0x10] == CONLONG && lav->data[0x15] == TK_pop) {
            lav->debug_enabled = 1;
            lav->debug_blob_offset = read_u32(lav->data + 0x11);
        }
    }

    return 1;
}

static void free_lav(LavFile *lav)
{
    free(lav->data);
    memset(lav, 0, sizeof(*lav));
}

static int parse_debug_info(const LavFile *lav, DebugInfo *dbg)
{
    size_t pos;
    size_t need;

    memset(dbg, 0, sizeof(*dbg));
    if (!lav->debug_enabled) {
        return 1;
    }
    pos = lav->debug_blob_offset;
    if (pos + 8 > lav->size) {
        eprintf("warning: debug blob offset 0x%X is out of range\n", lav->debug_blob_offset);
        return 0;
    }

    dbg->var_count = (int)read_u32(lav->data + pos);
    dbg->struct_count = (int)read_u32(lav->data + pos + 4);
    pos += 8;

    if (dbg->var_count < 0 || dbg->struct_count < 0) {
        eprintf("warning: debug metadata is corrupted\n");
        return 0;
    }

    need = pos + (size_t)dbg->var_count * sizeof(VAR) + (size_t)dbg->struct_count * sizeof(struct sstruct);
    if (need > lav->size) {
        eprintf("warning: debug metadata exceeds file size\n");
        dbg->var_count = 0;
        dbg->struct_count = 0;
        return 0;
    }

    if (dbg->var_count > 0) {
        dbg->vars = (VAR *)malloc((size_t)dbg->var_count * sizeof(VAR));
        if (!dbg->vars) {
            eprintf("warning: out of memory for debug vars\n");
            dbg->var_count = 0;
            dbg->struct_count = 0;
            return 0;
        }
        memcpy(dbg->vars, lav->data + pos, (size_t)dbg->var_count * sizeof(VAR));
        pos += (size_t)dbg->var_count * sizeof(VAR);
    }

    if (dbg->struct_count > 0) {
        dbg->structs = (struct sstruct *)malloc((size_t)dbg->struct_count * sizeof(struct sstruct));
        if (!dbg->structs) {
            eprintf("warning: out of memory for debug structs\n");
            free(dbg->vars);
            memset(dbg, 0, sizeof(*dbg));
            return 0;
        }
        memcpy(dbg->structs, lav->data + pos, (size_t)dbg->struct_count * sizeof(struct sstruct));
    }

    return 1;
}

static void free_debug_info(DebugInfo *dbg)
{
    free(dbg->vars);
    free(dbg->structs);
    memset(dbg, 0, sizeof(*dbg));
}

static const VAR *find_symbol_by_addr(const DebugInfo *dbg, uint32_t addr, int local, int current_funcid)
{
    int i;
    if (!dbg || !dbg->vars) {
        return NULL;
    }
    for (i = 0; i < dbg->var_count; ++i) {
        const VAR *v = &dbg->vars[i];
        int func_id = v->func_id;
        if (!local) {
            if (func_id == 0 && (uint32_t)v->addr == addr) {
                return v;
            }
            continue;
        }
        if (func_id < 0) {
            continue;
        }
        if (func_id == current_funcid && (uint32_t)v->addr == addr) {
            return v;
        }
    }
    return NULL;
}

static void add_label(LabelTable *labels, uint32_t target)
{
    size_t i;
    for (i = 0; i < labels->count; ++i) {
        if (labels->targets[i] == target) {
            return;
        }
    }
    if (labels->count < MAX_LABELS) {
        labels->targets[labels->count++] = target;
    }
}

static int has_label(const LabelTable *labels, uint32_t target)
{
    size_t i;
    for (i = 0; i < labels->count; ++i) {
        if (labels->targets[i] == target) {
            return 1;
        }
    }
    return 0;
}

static int string_len_in_code(const LavFile *lav, size_t pos, unsigned char secret)
{
    int len = 0;
    while (pos + (size_t)len < lav->size) {
        unsigned char ch = lav->data[pos + (size_t)len] ^ secret;
        ++len;
        if (ch == 0) {
            return len;
        }
    }
    return len;
}

static size_t instruction_size(const LavFile *lav, size_t pos, unsigned char opcode, unsigned char secret)
{
    int asz = addr_size(lav);
    if (opcode & 0x80) {
        return 1;
    }
    if (opcode >= sizeof(base_ops) / sizeof(base_ops[0])) {
        return 1;
    }
    switch (base_ops[opcode].arg) {
    case ARG_NONE:
        return 1;
    case ARG_U8:
    case ARG_LETX:
    case ARG_IDX:
        return 2;
    case ARG_I16:
        return 3;
    case ARG_I32:
        return 5;
    case ARG_ADDR:
    case ARG_JUMP:
        return (size_t)(1 + asz);
    case ARG_ADDR_LEN:
        if (opcode == 0x41) {
            if (pos + (size_t)(1 + asz + 2) > lav->size) {
                return 1;
            }
            return (size_t)(1 + asz + 2 + read_u16(lav->data + pos + 1 + asz));
        }
        return (size_t)(1 + asz + 1);
    case ARG_STRING:
        return (size_t)(1 + string_len_in_code(lav, pos + 1, secret));
    }
    return 1;
}

static void print_escaped_string(FILE *out, const unsigned char *s, int len)
{
    int i;
    fputc('"', out);
#if defined(_WIN32) || defined(__MINGW32__) || defined(__CYGWIN__) || defined(_MSC_VER)
    /* Windows 平台：直接输出 GBK 编码的中文，不转义 */
    for (i = 0; i < len; ++i) {
        unsigned char ch = s[i];
        if (ch == '\\' || ch == '"') {
            fprintf(out, "\\%c", ch);
        } else if (ch == '\n') {
            fputs("\\n", out);
        } else if (ch == '\r') {
            fputs("\\r", out);
        } else if (ch == '\t') {
            fputs("\\t", out);
        } else if (is_gbk_first_byte(ch) && i + 1 < len && is_gbk_second_byte(s[i + 1])) {
            /* GBK 中文字符：直接输出两个字节，不转义 */
            fputc((int)ch, out);
            fputc((int)s[++i], out);
        } else if (ch >= 0x20 && ch < 0x7F) {
            fputc((int)ch, out);
        } else {
            fprintf(out, "\\x%02X", ch);
        }
    }
#else
    /* Linux/其他平台：将 GBK 转换为 UTF-8 后输出，中文不转义 */
    for (i = 0; i < len; ++i) {
        unsigned char ch = s[i];
        if (ch == '\\' || ch == '"') {
            fprintf(out, "\\%c", ch);
        } else if (ch == '\n') {
            fputs("\\n", out);
        } else if (ch == '\r') {
            fputs("\\r", out);
        } else if (ch == '\t') {
            fputs("\\t", out);
        } else if (is_gbk_first_byte(ch) && i + 1 < len && is_gbk_second_byte(s[i + 1])) {
            /* GBK 中文字符：转换为 UTF-8 */
            char gbk_char[3] = { (char)ch, (char)s[i + 1], '\0' };
            char utf8_char[4] = {0};
            gb_to_utf8(gbk_char, utf8_char);
            fputs(utf8_char, out);
            ++i; /* 跳过第二个字节 */
        } else if (ch >= 0x20 && ch < 0x7F) {
            fputc((int)ch, out);
        } else {
            fprintf(out, "\\x%02X", ch);
        }
    }
#endif
    fputc('"', out);
}

static void append_symbol_comment(FILE *out, const DebugInfo *dbg, uint32_t addr, int local, int current_funcid)
{
    const VAR *v = find_symbol_by_addr(dbg, addr, local, current_funcid);
    if (v) {
        fprintf(out, " ; %s", v->name);
    }
}

static void decode_operand(FILE *out, const LavFile *lav, const DebugInfo *dbg, size_t pos, unsigned char opcode, unsigned char *secret, int current_funcid)
{
    int asz = addr_size(lav);
    uint32_t value;
    int32_t svalue;

    if (opcode & 0x80) {
        return;
    }
    switch (base_ops[opcode].arg) {
    case ARG_NONE:
        return;
    case ARG_U8:
        fprintf(out, " 0x%02X", lav->data[pos + 1]);
        if (opcode == 0x43) {
            *secret = lav->data[pos + 1];
            fprintf(out, " ; secret=%u", (unsigned)*secret);
        }
        return;
    case ARG_I16:
        svalue = read_i16(lav->data + pos + 1);
        fprintf(out, " %d", (int)svalue);
        return;
    case ARG_I32:
        svalue = read_i32(lav->data + pos + 1);
        /* 检查是否是编码的变量地址 (用于 push_long 指令) */
        if (opcode == 0x03) {
            uint32_t addr;
            int size, is_local;
            if (decode_typed_pointer(svalue, lav->ram_bits, &addr, &size, &is_local)) {
                const char *type_name;
                switch (size) {
                    case 1: type_name = "char"; break;
                    case 2: type_name = "int"; break;
                    case 4: type_name = "long"; break;
                    default: type_name = "?"; break;
                }
                fprintf(out, " 0x%08X  ; %s %s @ 0x%04X",
                        (uint32_t)svalue,
                        is_local ? "local" : "global",
                        type_name,
                        addr);
                return;
            }
        }
        fprintf(out, " %d", (int)svalue);
        return;
    case ARG_ADDR:
        value = read_addr(lav, lav->data + pos + 1);
        fprintf(out, " 0x%0*X", asz * 2, value);
        if (opcode >= 0x04 && opcode <= 0x0C) {
            append_symbol_comment(out, dbg, value, 0, current_funcid);
        } else if ((opcode >= 0x0E && opcode <= 0x19) || opcode == 0x6F || opcode == 0x3C) {
            append_symbol_comment(out, dbg, value, 1, current_funcid);
        }
        return;
    case ARG_JUMP:
        value = read_addr(lav, lav->data + pos + 1);
        fprintf(out, " loc_%06X", value);
        return;
    case ARG_ADDR_LEN:
        value = read_addr(lav, lav->data + pos + 1);
        if (opcode == 0x41) {
            uint32_t len = read_u16(lav->data + pos + 1 + asz);
            fprintf(out, " addr=0x%0*X len=%u", asz * 2, value, (unsigned)len);
            append_symbol_comment(out, dbg, value, 0, current_funcid);
        } else {
            fprintf(out, " frame=0x%0*X argc=%u", asz * 2, value, (unsigned)lav->data[pos + 1 + asz]);
        }
        return;
    case ARG_STRING:
    {
        int slen = string_len_in_code(lav, pos + 1, *secret);
        int i;
        unsigned char *tmp = (unsigned char *)malloc((size_t)slen);
        if (!tmp) {
            fprintf(out, " <oom>");
            return;
        }
        for (i = 0; i < slen; ++i) {
            tmp[i] = lav->data[pos + 1 + (size_t)i] ^ *secret;
        }
        fprintf(out, " ");
        print_escaped_string(out, tmp, slen > 0 ? slen - 1 : 0);
        free(tmp);
        return;
    }
    case ARG_LETX:
    {
        unsigned char t = lav->data[pos + 1];
        fprintf(out, " type=%u%s", (unsigned)(t & 0x7f), (t & 0x80) ? " local" : " global");
        return;
    }
    case ARG_IDX:
    {
        unsigned char t = lav->data[pos + 1];
        static const char *const modes[4] = {"post_inc", "post_dec", "pre_inc", "pre_dec"};
        fprintf(out, " mode=%s size=%u%s", modes[(t >> 5) & 3], (unsigned)(t & 0x1f), (t & 0x80) ? " local" : " global");
        return;
    }
    }
}

static void collect_labels(const LavFile *lav, LabelTable *labels)
{
    size_t pos = LAV_HEADER_SIZE;
    unsigned char secret = 0;

    memset(labels, 0, sizeof(*labels));
    while (pos < lav->size) {
        unsigned char opcode = lav->data[pos];
        size_t size = instruction_size(lav, pos, opcode, secret);
        if (!(opcode & 0x80) && opcode < sizeof(base_ops) / sizeof(base_ops[0])) {
            if (base_ops[opcode].arg == ARG_JUMP && pos + (size_t)(1 + addr_size(lav)) <= lav->size) {
                add_label(labels, read_addr(lav, lav->data + pos + 1));
            }
            if (opcode == 0x43 && pos + 1 < lav->size) {
                secret = lav->data[pos + 1];
            }
        }
        if (size == 0) {
            break;
        }
        pos += size;
        if (lav->debug_enabled && lav->debug_blob_offset > 0 && pos >= lav->debug_blob_offset) {
            break;
        }
    }
}

static int is_sequential_only(const LavFile *lav, uint32_t target)
{
    size_t pos = LAV_HEADER_SIZE;
    unsigned char secret = 0;
    while (pos < lav->size) {
        unsigned char opcode = lav->data[pos];
        size_t size = instruction_size(lav, pos, opcode, secret);
        if (!(opcode & 0x80) && opcode == 0x3B && pos + size == target) {
            return 1;
        }
        if (!(opcode & 0x80) && opcode == 0x43 && pos + 1 < lav->size) {
            secret = lav->data[pos + 1];
        }
        if (size == 0) {
            break;
        }
        pos += size;
        if (lav->debug_enabled && lav->debug_blob_offset > 0 && pos >= lav->debug_blob_offset) {
            break;
        }
    }
    return 0;
}

static void print_header(FILE *out, const LavFile *lav)
{
    fprintf(out, "; LavaX bytecode decompiled by ldc\n");
    fprintf(out, "; magic=%c%c%c version=%u size=%u bytes\n",
        lav->data[0], lav->data[1], lav->data[2], (unsigned)lav->data[3], (unsigned)lav->size);
    fprintf(out, "; ram_bits=%d graph_mode=%d screen=%dx%d pen=%s autoscreen=%s\n",
        lav->ram_bits,
        lav->graph_mode,
        lav->screen_width,
        lav->screen_height,
        lav->have_pen ? "yes" : "no",
        lav->autoscreen ? "yes" : "no");
    if (lav->debug_enabled) {
        fprintf(out, "; embedded_debug=yes debug_blob=0x%06X\n", lav->debug_blob_offset);
    } else {
        fprintf(out, "; embedded_debug=no\n");
    }
    fprintf(out, "\n");
}

static void print_debug_summary(FILE *out, const DebugInfo *dbg)
{
    if (!dbg || (!dbg->var_count && !dbg->struct_count)) {
        return;
    }
    fprintf(out, "; debug vars=%d structs=%d\n\n", dbg->var_count, dbg->struct_count);
}

static void stack_clear(ExprStack *st)
{
    while (st->top > 0) {
        Expr e = st->items[--st->top];
        free_expr(&e);
    }
    st->result_expr[0] = '\0';
    st->pending_step[0] = '\0';
    st->recent_init[0] = '\0';
    st->recent_init_valid = 0;
}

static void print_pseudo_header(FILE *out, const LavFile *lav)
{
    fprintf(out, "/* LavaX pseudo-C generated by ldc */\n");
    fprintf(out, "/* version=%u ram_bits=%d screen=%dx%d graph_mode=%d */\n\n",
        (unsigned)lav->data[3],
        lav->ram_bits,
        lav->screen_width,
        lav->screen_height,
        lav->graph_mode);
}

static void emit_indent(FILE *out, int level)
{
    int i;
    for (i = 0; i < level; ++i) {
        fputs("    ", out);
    }
}

static void emit_statement(FILE *out, int indent, const char *text)
{
    if (!pseudo_output_ensure_capacity()) {
        emit_indent(out, indent);
        fprintf(out, "%s\n", text);
        return;
    }
    int i;
    char *dst = g_pseudo_output.lines[g_pseudo_output.count++];
    size_t off = 0;
    for (i = 0; i < indent && off + 4 < 2048; ++i) {
        memcpy(dst + off, "    ", 4);
        off += 4;
    }
    snprintf(dst + off, 2048 - off, "%s", text);
}

static void stack_set_result(ExprStack *st, Expr *e)
{
    snprintf(st->result_expr, sizeof(st->result_expr), "%s", expr_cstr(e));
}

static void stack_set_pending_step(ExprStack *st, const char *text)
{
    snprintf(st->pending_step, sizeof(st->pending_step), "%s", text ? text : "");
}

static void stack_clear_pending_step(ExprStack *st)
{
    st->pending_step[0] = '\0';
}

static void stack_set_recent_init(ExprStack *st, const char *text)
{
    snprintf(st->recent_init, sizeof(st->recent_init), "%s", text ? text : "");
    st->recent_init_valid = (text && text[0]) ? 1 : 0;
}

static void stack_clear_recent_init(ExprStack *st)
{
    st->recent_init[0] = '\0';
    st->recent_init_valid = 0;
}

static int parse_assignment_var(const char *stmt, char *var, size_t var_size)
{
    const char *eq;
    size_t len;
    if (!stmt || !var || var_size == 0) {
        return 0;
    }
    eq = strstr(stmt, " = ");
    if (!eq) {
        return 0;
    }
    len = (size_t)(eq - stmt);
    if (len == 0 || len >= var_size) {
        return 0;
    }
    memcpy(var, stmt, len);
    var[len] = '\0';
    return 1;
}

static int parse_step_var(const char *stmt, char *var, size_t var_size)
{
    size_t len;
    if (!stmt || !var || var_size == 0) {
        return 0;
    }
    len = strlen(stmt);
    if (len > 2 && strcmp(stmt + len - 2, "++") == 0) {
        len -= 2;
    } else if (len > 2 && strcmp(stmt + len - 2, "--") == 0) {
        len -= 2;
    } else {
        return 0;
    }
    if (len == 0 || len >= var_size) {
        return 0;
    }
    memcpy(var, stmt, len);
    var[len] = '\0';
    return 1;
}

static int parse_while_cond_var(const char *line, char *var, size_t var_size)
{
    const char *p;
    size_t len = 0;
    while (*line == ' ' || *line == '\t') {
        ++line;
    }
    if (strncmp(line, "while (", 7) != 0) {
        return 0;
    }
    p = strchr(line, '(');
    if (!p) {
        return 0;
    }
    ++p;
    while (*p && !isalnum((unsigned char)*p) && *p != '_') {
        ++p;
    }
    while (p[len] && (isalnum((unsigned char)p[len]) || p[len] == '_')) {
        ++len;
    }
    if (len == 0 || len >= var_size) {
        return 0;
    }
    memcpy(var, p, len);
    var[len] = '\0';
    return 1;
}

static void strip_trailing_semicolon(char *s)
{
    size_t len;
    if (!s) {
        return;
    }
    len = strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t')) {
        s[--len] = '\0';
    }
    if (len > 0 && s[len - 1] == ';') {
        s[len - 1] = '\0';
    }
}

static const char *skip_indent(const char *s)
{
    while (*s == ' ' || *s == '\t') {
        ++s;
    }
    return s;
}

static int condition_mentions_var(const char *cond, const char *var)
{
    return cond && var && var[0] && strstr(cond, var) != NULL;
}

static int pending_output_contains(const char *text)
{
    int i;
    if (!text || !text[0]) {
        return 0;
    }
    for (i = 0; i < g_pending_output_count; ++i) {
        if (g_pending_outputs[i].active && strcmp(g_pending_outputs[i].text, text) == 0) {
            return 1;
        }
    }
    return 0;
}

static void pending_output_remove_text(const char *text)
{
    int i;
    if (!text || !text[0]) {
        return;
    }
    for (i = 0; i < g_pending_output_count; ++i) {
        if (g_pending_outputs[i].active && strcmp(g_pending_outputs[i].text, text) == 0) {
            int j;
            for (j = i + 1; j < g_pending_output_count; ++j) {
                g_pending_outputs[j - 1] = g_pending_outputs[j];
            }
            g_pending_output_count--;
            memset(&g_pending_outputs[g_pending_output_count], 0, sizeof(g_pending_outputs[g_pending_output_count]));
            return;
        }
    }
}

static void pseudo_output_postprocess(void)
{
    int i;
    for (i = 0; i < g_pseudo_output.count; ++i) {
        int assign_idx;
        int step_idx = -1;
        int cont_idx = -1;
        char indent_buf[256];
        size_t indent_len = 0;
        char cond[1024];
        char while_var[128];
        int body_nontrivial = 0;

        if (g_pseudo_output.kind[i] != PO_LINE_WHILE) {
            continue;
        }

        if (!parse_while_cond_var(g_pseudo_output.lines[i], while_var, sizeof(while_var))) {
            continue;
        }

        {
            int j;
            for (j = i + 1; j + 1 < g_pseudo_output.count; ++j) {
                if (g_pseudo_output.kind[j] == PO_LINE_STEP && g_pseudo_output.kind[j + 1] == PO_LINE_CONTINUE) {
                    if (strcmp(g_pseudo_output.var[j], while_var) == 0) {
                        step_idx = j;
                        cont_idx = j + 1;
                        break;
                    }
                }
            }
        }
        if (step_idx < 0 || cont_idx < 0) {
            continue;
        }

        assign_idx = -1;
        {
            int j;
            for (j = i - 1; j >= 0 && j >= i - 4; --j) {
                if (g_pseudo_output.kind[j] == PO_LINE_ASSIGN
                    && strcmp(g_pseudo_output.var[j], while_var) == 0) {
                    assign_idx = j;
                    break;
                }
                if (g_pseudo_output.kind[j] == PO_LINE_WHILE) {
                    break;
                }
            }
        }
        if (assign_idx < 0) {
            continue;
        }

        {
            int j;
            for (j = i + 1; j < step_idx; ++j) {
                if (g_pseudo_output.kind[j] == PO_LINE_WHILE) {
                    body_nontrivial = 1;
                    break;
                }
            }
        }
        if (body_nontrivial) {
            continue;
        }

        {
            const char *trim_loop = g_pseudo_output.lines[i];
            while (*trim_loop == ' ' || *trim_loop == '\t') {
                if (indent_len + 1 < sizeof(indent_buf)) {
                    indent_buf[indent_len++] = *trim_loop;
                }
                ++trim_loop;
            }
            indent_buf[indent_len] = '\0';
        }
        {
            char *lparen = strchr(g_pseudo_output.lines[i], '(');
            char *rparen = strrchr(g_pseudo_output.lines[i], ')');
            if (!lparen || !rparen || rparen <= lparen + 1) {
                continue;
            }
            snprintf(cond, sizeof(cond), "%.*s", (int)(rparen - lparen - 1), lparen + 1);
        }
        {
            char *assign_line = g_pseudo_output.lines[assign_idx];
            char *step_line = g_pseudo_output.lines[step_idx];
            char old_assign[2048];
            char old_step[2048];
            snprintf(old_assign, sizeof(old_assign), "%s", skip_indent(assign_line));
            snprintf(old_step, sizeof(old_step), "%s", skip_indent(step_line));
            strip_trailing_semicolon(old_assign);
            strip_trailing_semicolon(old_step);
            snprintf(g_pseudo_output.lines[i], 2048, "%sfor (%s; %s; %s) {", indent_buf, old_assign, cond, old_step);
            assign_line[0] = '\0';
        }
        g_pseudo_output.lines[step_idx][0] = '\0';
        g_pseudo_output.lines[cont_idx][0] = '\0';
        g_pseudo_output.kind[assign_idx] = PO_LINE_OTHER;
        g_pseudo_output.kind[i] = PO_LINE_OTHER;
        g_pseudo_output.kind[step_idx] = PO_LINE_OTHER;
        g_pseudo_output.kind[cont_idx] = PO_LINE_OTHER;
    }
}

static void pseudo_output_clear(void)
{
    if (g_pseudo_output.lines) {
        memset(g_pseudo_output.lines, 0, (size_t)g_pseudo_output.count * sizeof(*g_pseudo_output.lines));
    }
    if (g_pseudo_output.kind) {
        memset(g_pseudo_output.kind, 0, (size_t)g_pseudo_output.count * sizeof(*g_pseudo_output.kind));
    }
    if (g_pseudo_output.var) {
        memset(g_pseudo_output.var, 0, (size_t)g_pseudo_output.count * sizeof(*g_pseudo_output.var));
    }
    g_pseudo_output.count = 0;
}

static void pseudo_output_flush(FILE *out)
{
    int i;
    pseudo_output_postprocess();
    for (i = 0; i < g_pseudo_output.count; ++i) {
        if (g_pseudo_output.lines[i][0]) {
            fprintf(out, "%s\n", g_pseudo_output.lines[i]);
        }
    }
    pseudo_output_clear();
}

static void pseudo_emit_call(FILE *out, ExprStack *st, int indent, const char *name, int argc, int returns_value)
{
    Expr args[16];
    int i;
    int actual_argc = argc;
    char buf[2048];
    size_t off = 0;

    if (actual_argc < 0 || actual_argc > st->top) {
        actual_argc = st->top;
    }
    if (actual_argc > (int)(sizeof(args) / sizeof(args[0]))) {
        actual_argc = (int)(sizeof(args) / sizeof(args[0]));
    }
    for (i = actual_argc - 1; i >= 0; --i) {
        args[i] = stack_pop(st);
    }

    off += (size_t)snprintf(buf + off, sizeof(buf) - off, "%s(", name);
    for (i = 0; i < actual_argc; ++i) {
        off += (size_t)snprintf(buf + off, sizeof(buf) - off, "%s%s", i ? ", " : "", expr_cstr(&args[i]));
    }
    off += (size_t)snprintf(buf + off, sizeof(buf) - off, ")");

    if (returns_value) {
        stack_push_text(st, buf);
    } else {
        char stmt[2100];
        snprintf(stmt, sizeof(stmt), "%s;", buf);
        emit_statement(out, indent, stmt);
    }

    for (i = 0; i < actual_argc; ++i) {
        free_expr(&args[i]);
    }
}

static size_t infer_entry_point(const Instruction *insts, size_t count)
{
    size_t i;
    int saw_set_sp = 0;
    for (i = 0; i < count && i < 8; ++i) {
        if (insts[i].opcode == 0x3C) {
            saw_set_sp = 1;
            continue;
        }
        if (saw_set_sp && insts[i].opcode == 0x3B && insts[i].jump_target > insts[i].pos) {
            return insts[i].jump_target;
        }
        if (!(insts[i].opcode == 0x73 || insts[i].opcode == 0x74)) {
            break;
        }
    }
    return 0;
}

static void decompile_pseudo_c(FILE *out, const LavFile *lav, const DebugInfo *dbg)
{
    size_t pos = LAV_HEADER_SIZE;
    unsigned char secret = 0;
    int current_funcid = 0;
    int current_line = -1;
    int indent = 0;
    int in_function = 0;
    int saw_explicit_func = 0;
    ExprStack st;
    LabelTable labels;
    Instruction insts[8192];
    size_t inst_count;
    size_t inferred_entry_pos;
    CfPatterns patterns;
    OpenBlocks blocks;

    collect_labels(lav, &labels);
    if (!pseudo_output_init()) {
        fprintf(out, "/* error: out of memory for pseudo output */\n");
        return;
    }
    stack_init(&st);
    memset(&blocks, 0, sizeof(blocks));
    inst_count = decode_instruction_stream(lav, insts, sizeof(insts) / sizeof(insts[0]));
    inferred_entry_pos = infer_entry_point(insts, inst_count);
    analyze_control_flow(insts, inst_count, &patterns);
    print_pseudo_header(out, lav);

    while (pos < lav->size) {
        unsigned char opcode = lav->data[pos];
        size_t size = instruction_size(lav, pos, opcode, secret);
        int asz = addr_size(lav);
        const CfPattern *pattern;
        const CfPattern *do_pattern;

        close_blocks_at(out, &blocks, pos, &indent);

        do_pattern = find_do_while_start(&patterns, pos);
        if (do_pattern) {
            pending_output_flush(out);
            emit_statement(out, indent, "do {");
            open_block_push(&blocks, (OpenBlock){CFK_DO_WHILE, 0, do_pattern->end_pos, do_pattern->start_label, indent, 0});
            indent++;
        }

        if (lav->debug_enabled && lav->debug_blob_offset > 0 && pos == lav->debug_blob_offset) {
            if (in_function) {
                close_all_blocks(out, &blocks, &indent);
                emit_statement(out, 0, "}");
            }
            emit_statement(out, 0, "/* debug blob omitted */");
            break;
        }

        if (!in_function && !saw_explicit_func && inferred_entry_pos && pos == inferred_entry_pos) {
            pending_output_flush(out);
            emit_statement(out, 0, "int main(void)");
            emit_statement(out, 0, "{");
            in_function = 1;
            indent = 1;
            stack_clear(&st);
        }

        if (has_label(&labels, (uint32_t)pos)) {
            pending_output_flush(out);
            if (!is_loop_start_pos(&patterns, pos)
                && !(in_function && !saw_explicit_func && inferred_entry_pos == pos)
                && !is_sequential_only(lav, (uint32_t)pos)) {
                if (in_function) {
                    char labelbuf[64];
                    snprintf(labelbuf, sizeof(labelbuf), "loc_%06X:", (unsigned)pos);
                    emit_statement(out, 1, labelbuf);
                } else {
                    char labelbuf[64];
                    snprintf(labelbuf, sizeof(labelbuf), "loc_%06X:", (unsigned)pos);
                    emit_statement(out, 0, labelbuf);
                }
            }
        }

        if (blocks.count > 0) {
            OpenBlock *top = &blocks.items[blocks.count - 1];
            if (top->kind == CFK_WHILE && top->header_oneline && pos != top->loop_start && pos < top->end_pos) {
                top->header_oneline = 0;
            }
        }

        if (has_label(&labels, (uint32_t)pos)) {
            stack_clear_recent_init(&st);
        }

        if (!(opcode & 0x80) && opcode == 0x43 && pos + 1 < lav->size) {
            secret = lav->data[pos + 1];
        }
        if (!(opcode & 0x80) && opcode == 0x73 && pos + 4 <= lav->size) {
            pending_output_flush(out);
            int line = (int)read_u24(lav->data + pos + 1);
            if (line != current_line) {
                char linebuf[64];
                current_line = line;
                snprintf(linebuf, sizeof(linebuf), "/* line %d */", current_line);
                emit_statement(out, in_function ? 1 : 0, linebuf);
            }
            pos += size;
            continue;
        }
        if (!(opcode & 0x80) && opcode == 0x74 && pos + 4 <= lav->size) {
            const VAR *fn;
            char header[256];
            current_funcid = (int)read_u24(lav->data + pos + 1);
            fn = find_function_symbol(dbg, current_funcid);
            saw_explicit_func = 1;
            pending_output_flush(out);
            if (in_function) {
                close_all_blocks(out, &blocks, &indent);
                emit_statement(out, 0, "}");
                fputc('\n', out);
            }
            snprintf(header, sizeof(header), "void %s(void)", fn ? fn->name : "func");
            emit_statement(out, 0, header);
            emit_statement(out, 0, "{");
            in_function = 1;
            indent = 1;
            stack_clear(&st);
            pos += size;
            continue;
        }

        if (!saw_explicit_func && inferred_entry_pos) {
            if (pos < inferred_entry_pos) {
                pos += size;
                continue;
            }
        }

        if (opcode & 0x80) {
            unsigned idx = (unsigned)(opcode & 0x7f);
            const char *name = idx < (sizeof(sys_ops) / sizeof(sys_ops[0])) && sys_ops[idx] ? sys_ops[idx] : "sys_unknown";
            pseudo_emit_call(out, &st, indent, name, syscall_fixed_arity(idx), syscall_returns_value(idx));
            pos += size;
            continue;
        }

        switch (opcode) {
        case 0x01:
            stack_push(&st, make_expr_const((int32_t)lav->data[pos + 1]));
            break;
        case 0x02:
            stack_push(&st, make_expr_const(read_i16(lav->data + pos + 1)));
            break;
        case 0x03:
            stack_push(&st, make_expr_const(read_i32(lav->data + pos + 1)));
            break;
        case 0x04: case 0x05: case 0x06:
        case 0x0E: case 0x0F: case 0x10:
        {
            uint32_t addr = read_addr(lav, lav->data + pos + 1);
            int is_local = (opcode >= 0x0E);
            char namebuf[128];
            format_addr_symbol(namebuf, sizeof(namebuf), dbg, addr, is_local, current_funcid);
            stack_push_text(&st, namebuf);
            break;
        }
        case 0x0A: case 0x0B: case 0x0C:
        case 0x14: case 0x15: case 0x16:
        case 0x19: case 0x6F:
        {
            uint32_t addr = read_addr(lav, lav->data + pos + 1);
            int is_local = (opcode == 0x14 || opcode == 0x15 || opcode == 0x16 || opcode == 0x19 || opcode == 0x6F);
            char namebuf[128];
            format_addr_symbol(namebuf, sizeof(namebuf), dbg, addr, is_local, current_funcid);
            stack_push_text(&st, namebuf);
            break;
        }
        case 0x0D:
        {
            char *s = decode_string_literal(lav, pos + 1, secret);
            stack_push_text(&st, s);
            free(s);
            break;
        }
        case 0x1C:
            stack_push_unary_prefix(&st, "-");
            break;
        case 0x1D:
        {
            Expr ptr = stack_pop(&st);
            char target[128];
            char exprbuf[256];
            pointer_target_text(target, sizeof(target), lav, dbg, ptr.is_const ? ptr.const_value : 0, current_funcid);
            snprintf(exprbuf, sizeof(exprbuf), "++%s", target);
            stack_push_text(&st, exprbuf);
            free_expr(&ptr);
            break;
        }
        case 0x1E:
        {
            Expr ptr = stack_pop(&st);
            char target[128];
            char exprbuf[256];
            pointer_target_text(target, sizeof(target), lav, dbg, ptr.is_const ? ptr.const_value : 0, current_funcid);
            snprintf(exprbuf, sizeof(exprbuf), "--%s", target);
            stack_push_text(&st, exprbuf);
            free_expr(&ptr);
            break;
        }
        case 0x1F:
        {
            Expr ptr = stack_pop(&st);
            char target[128];
            char exprbuf[256];
            Expr step_expr;
            pointer_target_text(target, sizeof(target), lav, dbg, ptr.is_const ? ptr.const_value : 0, current_funcid);
            snprintf(exprbuf, sizeof(exprbuf), "%s++", target);
            stack_set_pending_step(&st, exprbuf);
            step_expr = make_expr_text(exprbuf);
            step_expr.loop_step_suppressed = 1;
            stack_push(&st, step_expr);
            free_expr(&ptr);
            break;
        }
        case 0x20:
        {
            Expr ptr = stack_pop(&st);
            char target[128];
            char exprbuf[256];
            Expr step_expr;
            pointer_target_text(target, sizeof(target), lav, dbg, ptr.is_const ? ptr.const_value : 0, current_funcid);
            snprintf(exprbuf, sizeof(exprbuf), "%s--", target);
            stack_set_pending_step(&st, exprbuf);
            step_expr = make_expr_text(exprbuf);
            step_expr.loop_step_suppressed = 1;
            stack_push(&st, step_expr);
            free_expr(&ptr);
            break;
        }
        case 0x21:
            stack_push_binary(&st, "+");
            break;
        case 0x22:
            stack_push_binary(&st, "-");
            break;
        case 0x23:
            stack_push_binary(&st, "&");
            break;
        case 0x24:
            stack_push_binary(&st, "|");
            break;
        case 0x25:
            stack_push_unary_prefix(&st, "~");
            break;
        case 0x26:
            stack_push_binary(&st, "^");
            break;
        case 0x27:
            stack_push_binary(&st, "&&");
            break;
        case 0x28:
            stack_push_binary(&st, "||");
            break;
        case 0x29:
            stack_push_unary_prefix(&st, "!");
            break;
        case 0x2A:
            stack_push_binary(&st, "*");
            break;
        case 0x2B:
            stack_push_binary(&st, "/");
            break;
        case 0x2C:
            stack_push_binary(&st, "%");
            break;
        case 0x2D:
            stack_push_binary(&st, "<<");
            break;
        case 0x2E:
            stack_push_binary(&st, ">>");
            break;
        case 0x2F:
            stack_push_binary(&st, "==");
            break;
        case 0x30:
            stack_push_binary(&st, "!=");
            break;
        case 0x31:
            stack_push_binary(&st, "<=");
            break;
        case 0x32:
            stack_push_binary(&st, ">=");
            break;
        case 0x33:
            stack_push_binary(&st, ">");
            break;
        case 0x34:
            stack_push_binary(&st, "<");
            break;
        case 0x35:
        {
            Expr rhs = stack_pop(&st);
            Expr lhs = stack_pop(&st);
            char target[128];
            char stmt[1400];
            pointer_target_text(target, sizeof(target), lav, dbg, lhs.is_const ? lhs.const_value : 0, current_funcid);
            snprintf(stmt, sizeof(stmt), "%s = %s;", target, expr_cstr(&rhs));
            pending_output_flush(out);
            pending_output_store(indent, stmt);
            stack_set_recent_init(&st, stmt);
            if (st.pending_step[0] && strcmp(target, st.pending_step) != 0) {
                stack_clear_pending_step(&st);
            }
            stack_push_text(&st, expr_cstr(&rhs));
            free_expr(&lhs);
            free_expr(&rhs);
            break;
        }
        case 0x36:
            stack_push_unary_prefix(&st, "*(char *)");
            break;
        case 0x38:
        {
            Expr v = stack_pop(&st);
            if (!v.loop_step_suppressed) {
                stack_set_result(&st, &v);
            }
            free_expr(&v);
            break;
        }
        case 0x39:
        case 0x3A:
        {
            uint32_t target = read_addr(lav, lav->data + pos + 1);
            char stmt[1024];
            const char *cond = st.result_expr[0] ? st.result_expr : "<?>";
            pattern = find_pattern_at(&patterns, pos);
            if (pattern && pattern->kind == CFK_DO_WHILE) {
                pending_output_flush(out);
                if (blocks.count > 0) {
                    OpenBlock *top = &blocks.items[blocks.count - 1];
                    char condbuf[1024];
                    maybe_emit_loop_step(out, &st, top->indent + 1);
                    if (opcode == 0x39) {
                        snprintf(condbuf, sizeof(condbuf), "%s", cond);
                    } else {
                        snprintf(condbuf, sizeof(condbuf), "!%s", cond);
                    }
                    indent = top->indent;
                    snprintf(stmt, sizeof(stmt), "} while (%s);", condbuf);
                    emit_statement(out, indent, stmt);
                    blocks.count--;
                }
            } else if (pattern) {
                if (pattern->kind == CFK_WHILE) {
                    const char *while_cond = cond;
                    OpenBlock new_block;
                    char init_var[128];
                    char step_var[128];
                    int can_use_for = 0;
                    memset(&new_block, 0, sizeof(new_block));
                    new_block.kind = CFK_WHILE;
                    new_block.else_pos = 0;
                    new_block.end_pos = pattern->end_pos;
                    new_block.loop_start = pattern->start_label;
                    new_block.indent = indent;
                    new_block.header_oneline = 0;
                    if (opcode == 0x39) {
                        while_cond = cond;
                    } else {
                        static char while_cond_buf[1024];
                        snprintf(while_cond_buf, sizeof(while_cond_buf), "!(%s)", cond);
                        while_cond = while_cond_buf;
                    }
                    if (pending_output_contains(st.recent_init)
                        && st.recent_init_valid
                        && st.pending_step[0]
                        && parse_assignment_var(st.recent_init, init_var, sizeof(init_var))
                        && parse_step_var(st.pending_step, step_var, sizeof(step_var))
                        && strcmp(init_var, step_var) == 0
                        && condition_mentions_var(while_cond, init_var)) {
                        can_use_for = 1;
                    }
                    if (can_use_for) {
                        pending_output_remove_text(st.recent_init);
                        snprintf(new_block.init_stmt, sizeof(new_block.init_stmt), "%s", st.recent_init);
                        snprintf(new_block.step_stmt, sizeof(new_block.step_stmt), "%s", st.pending_step);
                        snprintf(stmt, sizeof(stmt), "for (%s %s; %s) {", new_block.init_stmt, while_cond, new_block.step_stmt);
                        stack_clear_recent_init(&st);
                        stack_clear_pending_step(&st);
                    } else {
                        pending_output_flush(out);
                        snprintf(stmt, sizeof(stmt), "while (%s) {", while_cond);
                    }
                    emit_while_header(out, indent, stmt, can_use_for ? init_var : NULL);
                    open_block_push(&blocks, new_block);
                    indent++;
                } else if (pattern->kind == CFK_IF_ELSE) {
                    snprintf(stmt, sizeof(stmt), "if (%s) {", cond);
                    emit_statement(out, indent, stmt);
                    open_block_push(&blocks, (OpenBlock){CFK_IF_ELSE, pattern->else_pos, pattern->end_pos, 0, indent, 0});
                    indent++;
                } else if (pattern->kind == CFK_IF) {
                    snprintf(stmt, sizeof(stmt), "if (%s) {", cond);
                    emit_statement(out, indent, stmt);
                    open_block_push(&blocks, (OpenBlock){CFK_IF, 0, pattern->end_pos, 0, indent, 0});
                    indent++;
                } else {
                    snprintf(stmt, sizeof(stmt), "if (!(%s)) goto loc_%06X;", cond, (unsigned)target);
                    emit_statement(out, indent, stmt);
                }
            } else {
                const OpenBlock *loop = find_enclosing_loop(&blocks, pos);
                if (loop && opcode == 0x39 && target == loop->end_pos) {
                    snprintf(stmt, sizeof(stmt), "if (!(%s)) break;", cond);
                } else if (loop && opcode == 0x3A && target == loop->loop_start) {
                    if (loop->step_stmt[0]) {
                        emit_step_stmt(out, indent, loop->step_stmt, NULL);
                    } else {
                        maybe_emit_loop_step(out, &st, indent);
                    }
                    snprintf(stmt, sizeof(stmt), "if (%s) continue;", cond);
                } else if (loop && opcode == 0x3A && target == loop->end_pos) {
                    snprintf(stmt, sizeof(stmt), "if (%s) break;", cond);
                } else if (opcode == 0x39) {
                    snprintf(stmt, sizeof(stmt), "if (!(%s)) goto loc_%06X;", cond, (unsigned)target);
                } else {
                    snprintf(stmt, sizeof(stmt), "if (%s) goto loc_%06X;", cond, (unsigned)target);
                }
                emit_statement(out, indent, stmt);
            }
            break;
        }
        case 0x3B:
        {
            uint32_t target = read_addr(lav, lav->data + pos + 1);
            char stmt[128];
            pending_output_flush(out);
            if (!should_suppress_jump(&patterns, pos)) {
                const OpenBlock *loop = find_enclosing_loop(&blocks, pos);
                if (loop && target == loop->loop_start) {
                    if (loop->step_stmt[0]) {
                        emit_step_stmt(out, indent, loop->step_stmt, NULL);
                    } else {
                        maybe_emit_loop_step(out, &st, indent);
                    }
                    if (!loop->header_oneline) {
                        emit_continue_stmt(out, indent);
                    }
                } else if (loop && target == loop->end_pos) {
                    emit_statement(out, indent, "break;");
                } else {
                    snprintf(stmt, sizeof(stmt), "goto loc_%06X;", (unsigned)target);
                    emit_statement(out, indent, stmt);
                }
            } else if (target == pos + size) {
                emit_statement(out, indent, "break;");
            }
            break;
        }
        case 0x3C:
        {
            uint32_t sp = read_addr(lav, lav->data + pos + 1);
            char stmt[128];
            snprintf(stmt, sizeof(stmt), "/* set_sp(0x%0*X) */", asz * 2, (unsigned)sp);
            emit_statement(out, indent, stmt);
            break;
        }
        case 0x3D:
        {
            uint32_t target = read_addr(lav, lav->data + pos + 1);
            char callbuf[128];
            snprintf(callbuf, sizeof(callbuf), "func_at_0x%06X()", (unsigned)target);
            stack_push_text(&st, callbuf);
            break;
        }
        case 0x3E:
        {
            uint32_t frame = read_addr(lav, lav->data + pos + 1);
            unsigned argc = lav->data[pos + 1 + asz];
            char stmt[128];
            snprintf(stmt, sizeof(stmt), "/* frame_size=0x%0*X argc=%u */", asz * 2, (unsigned)frame, argc);
            emit_statement(out, indent, stmt);
            break;
        }
        case 0x3F:
            stack_clear_recent_init(&st);
            pending_output_flush(out);
            emit_statement(out, indent, "return;");
            break;
        case 0x40:
            stack_clear_recent_init(&st);
            pending_output_flush(out);
            emit_statement(out, indent, "return 0;");
            break;
        case 0x41:
        {
            uint32_t addr = read_addr(lav, lav->data + pos + 1);
            uint32_t len = read_u16(lav->data + pos + 1 + asz);
            char namebuf[128];
            char stmt[256];
            format_addr_symbol(namebuf, sizeof(namebuf), dbg, addr, 0, current_funcid);
            snprintf(stmt, sizeof(stmt), "/* preset %s, %u bytes */", namebuf, (unsigned)len);
            emit_statement(out, indent, stmt);
            break;
        }
        case 0x43:
        {
            char stmt[96];
            snprintf(stmt, sizeof(stmt), "/* secret = 0x%02X */", lav->data[pos + 1]);
            emit_statement(out, indent, stmt);
            break;
        }
        case 0x45:
        {
            Expr v = stack_pop(&st);
            char buf[1024];
            snprintf(buf, sizeof(buf), "(%s + %d)", expr_cstr(&v), (int)read_i16(lav->data + pos + 1));
            stack_push_text(&st, buf);
            free_expr(&v);
            break;
        }
        case 0x46:
        {
            Expr v = stack_pop(&st);
            char buf[1024];
            snprintf(buf, sizeof(buf), "(%s - %d)", expr_cstr(&v), (int)read_i16(lav->data + pos + 1));
            stack_push_text(&st, buf);
            free_expr(&v);
            break;
        }
        case 0x4C:
        {
            Expr v = stack_pop(&st);
            char buf[1024];
            snprintf(buf, sizeof(buf), "(%s == %d)", expr_cstr(&v), (int)read_i16(lav->data + pos + 1));
            stack_push_text(&st, buf);
            free_expr(&v);
            break;
        }
        case 0x4D:
        {
            Expr v = stack_pop(&st);
            char buf[1024];
            snprintf(buf, sizeof(buf), "(%s != %d)", expr_cstr(&v), (int)read_i16(lav->data + pos + 1));
            stack_push_text(&st, buf);
            free_expr(&v);
            break;
        }
        case 0x4E:
            stack_push_cmp_immediate(&st, ">", read_i16(lav->data + pos + 1));
            break;
        case 0x4F:
            stack_push_cmp_immediate(&st, "<", read_i16(lav->data + pos + 1));
            break;
        case 0x50:
            stack_push_cmp_immediate(&st, ">=", read_i16(lav->data + pos + 1));
            break;
        case 0x51:
            stack_push_cmp_immediate(&st, "<=", read_i16(lav->data + pos + 1));
            break;
        case 0x52:
            stack_push_unary_prefix(&st, "*(int *)");
            break;
        case 0x53:
            stack_push_unary_prefix(&st, "*(long *)");
            break;
        case 0x6E:
        {
            Expr rhs = stack_pop(&st);
            Expr lhs = stack_pop(&st);
            char stmt[1400];
            snprintf(stmt, sizeof(stmt), "/* letx */ %s = %s;", expr_cstr(&lhs), expr_cstr(&rhs));
            emit_statement(out, indent, stmt);
            stack_push_text(&st, expr_cstr(&rhs));
            free_expr(&lhs);
            free_expr(&rhs);
            break;
        }
        default:
        {
            const char *name = (opcode < sizeof(base_ops) / sizeof(base_ops[0]) && base_ops[opcode].name) ? base_ops[opcode].name : "unknown";
            char stmt[128];
            snprintf(stmt, sizeof(stmt), "/* %s @ 0x%06X */", name, (unsigned)pos);
            emit_statement(out, indent, stmt);
            break;
        }
        }

        pos += size;
    }

    stack_clear(&st);
    pending_output_flush(out);
    if (in_function) {
        close_all_blocks(out, &blocks, &indent);
        emit_statement(out, 0, "}");
    }
    pseudo_output_flush(out);
}

static void decompile(FILE *out, const LavFile *lav, const DebugInfo *dbg)
{
    size_t pos = LAV_HEADER_SIZE;
    unsigned char secret = 0;
    int current_line = -1;
    int current_funcid = 0;
    LabelTable labels;

    collect_labels(lav, &labels);
    print_header(out, lav);
    print_debug_summary(out, dbg);

    while (pos < lav->size) {
        unsigned char opcode = lav->data[pos];
        size_t size = instruction_size(lav, pos, opcode, secret);
        const char *name;

        if (lav->debug_enabled && lav->debug_blob_offset > 0 && pos == lav->debug_blob_offset) {
            fprintf(out, "debug_blob_0x%06X:\n", lav->debug_blob_offset);
            fprintf(out, "    ; %d vars, %d structs stored here\n", dbg->var_count, dbg->struct_count);
            break;
        }

        if (has_label(&labels, (uint32_t)pos)) {
            fprintf(out, "loc_%06X:\n", (unsigned)pos);
        }

        if (!(opcode & 0x80) && opcode == 0x73 && pos + 4 <= lav->size) {
            int line = (int)read_u24(lav->data + pos + 1);
            if (line != current_line) {
                current_line = line;
                fprintf(out, "    ; line %d\n", current_line);
            }
        }
        if (!(opcode & 0x80) && opcode == 0x74 && pos + 4 <= lav->size) {
            current_funcid = (int)read_u24(lav->data + pos + 1);
            fprintf(out, "    ; func_id %d\n", current_funcid);
        }

        if (opcode & 0x80) {
            unsigned idx = (unsigned)(opcode & 0x7f);
            name = idx < (sizeof(sys_ops) / sizeof(sys_ops[0])) && sys_ops[idx] ? sys_ops[idx] : "sys_unknown";
        } else if (opcode < sizeof(base_ops) / sizeof(base_ops[0]) && base_ops[opcode].name) {
            name = base_ops[opcode].name;
        } else {
            name = "unknown";
        }

        fprintf(out, "%06X:  %02X", (unsigned)pos, (unsigned)opcode);
        {
            size_t i;
            for (i = 1; i < size && pos + i < lav->size && i < 8; ++i) {
                fprintf(out, " %02X", (unsigned)lav->data[pos + i]);
            }
            for (; i < 8; ++i) {
                fputs("   ", out);
            }
        }
        fprintf(out, "  %s", name);
        decode_operand(out, lav, dbg, pos, opcode, &secret, current_funcid);
        fputc('\n', out);

        if (size == 0) {
            break;
        }
        pos += size;
    }
}

int main(int argc, char **argv)
{
    const char *input = NULL;
    const char *output = NULL;
    FILE *out = stdout;
    LavFile lav;
    DebugInfo dbg;
    int i;
    int ok = 1;
    OutputMode mode = MODE_DISASM;

    if (argc < 2) {
        usage(argv[0]);
        return 1;
    }

    for (i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            usage(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "-o") == 0) {
            if (i + 1 >= argc) {
                usage(argv[0]);
                return 1;
            }
            output = argv[++i];
        } else if (strcmp(argv[i], "--pseudo-c") == 0) {
            mode = MODE_PSEUDO_C;
        } else if (argv[i][0] == '-') {
            usage(argv[0]);
            return 1;
        } else if (!input) {
            input = argv[i];
        } else {
            usage(argv[0]);
            return 1;
        }
    }

    if (!input) {
        usage(argv[0]);
        return 1;
    }

    if (!load_file(input, &lav)) {
        return 1;
    }
    parse_debug_info(&lav, &dbg);

    if (output) {
        out = fopen(output, "w");
        if (!out) {
            eprintf("error: cannot open output %s\n", output);
            free_debug_info(&dbg);
            free_lav(&lav);
            return 1;
        }
    }

    if (mode == MODE_PSEUDO_C) {
        decompile_pseudo_c(out, &lav, &dbg);
    } else {
        decompile(out, &lav, &dbg);
    }

    if (output && out) {
        fclose(out);
    }
    pseudo_output_free();
    free_debug_info(&dbg);
    free_lav(&lav);
    return ok ? 0 : 1;
}
