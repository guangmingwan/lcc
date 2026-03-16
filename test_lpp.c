/*
 * test_lpp.c - LPP Preprocessor Unit Tests
 * 
 * 测试 LavaX 预处理器的各项功能
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define TEST_DIR "test/lpp"
#define LPP_BIN "./lpp"

static int tests_passed = 0;
static int tests_failed = 0;
static int tests_total = 0;

/* 测试结果宏 */
#define TEST_START(name) do { \
    tests_total++; \
    printf("  [%d] %s: ", tests_total, name); \
    fflush(stdout); \
} while(0)

#define TEST_PASS() do { \
    tests_passed++; \
    printf("\033[32mPASS\033[0m\n"); \
} while(0)

#define TEST_FAIL(msg) do { \
    tests_failed++; \
    printf("\033[31mFAIL\033[0m - %s\n", msg); \
} while(0)

/* 运行 lpp 命令并获取输出 */
static int run_lpp(const char *input_file, const char *output_file, 
                   const char *extra_args, char *error_msg, int error_size)
{
    char cmd[512];
    int ret;
    FILE *fp;
    
    if (extra_args && extra_args[0]) {
        snprintf(cmd, sizeof(cmd), "%s %s %s -o %s 2>&1", 
                 LPP_BIN, extra_args, input_file, output_file);
    } else {
        snprintf(cmd, sizeof(cmd), "%s %s -o %s 2>&1", 
                 LPP_BIN, input_file, output_file);
    }
    
    fp = popen(cmd, "r");
    if (!fp) {
        if (error_msg && error_size > 0)
            strncpy(error_msg, "Failed to run lpp", error_size);
        return -1;
    }
    
    if (error_msg && error_size > 0) {
        error_msg[0] = '\0';
        if (fgets(error_msg, error_size, fp) == NULL) {
            error_msg[0] = '\0';
        }
    }
    
    ret = pclose(fp);
    return WEXITSTATUS(ret);
}

/* 检查文件是否存在 */
static int file_exists(const char *path)
{
    return access(path, F_OK) == 0;
}

/* 读取文件内容 */
static char *read_file(const char *path, char *buf, int size)
{
    FILE *fp = fopen(path, "r");
    if (!fp) return NULL;
    
    size_t len = fread(buf, 1, size - 1, fp);
    buf[len] = '\0';
    fclose(fp);
    return buf;
}

/* 比较文件内容 */
static int compare_content(const char *path, const char *expected)
{
    char buf[4096];
    if (!read_file(path, buf, sizeof(buf)))
        return 0;
    return strstr(buf, expected) != NULL;
}

/*------------------------------------------------------------
 * 测试用例
 *------------------------------------------------------------*/

/* 测试 1: 帮助信息 */
static void test_help(void)
{
    TEST_START("Help message");
    
    char cmd[128];
    snprintf(cmd, sizeof(cmd), "%s --help >/dev/null 2>&1", LPP_BIN);
    int ret = system(cmd);
    
    if (ret == 0) {
        TEST_PASS();
    } else {
        TEST_FAIL("lpp --help failed");
    }
}

/* 测试 2: 版本信息 */
static void test_version(void)
{
    TEST_START("Version info");
    
    char cmd[128];
    snprintf(cmd, sizeof(cmd), "%s --version 2>&1 | grep -q 'lpp'", LPP_BIN);
    int ret = system(cmd);
    
    if (ret == 0) {
        TEST_PASS();
    } else {
        TEST_FAIL("lpp --version failed");
    }
}

/* 测试 3: 简单文件处理 */
static void test_simple_file(void)
{
    TEST_START("Simple file processing");
    
    const char *input = TEST_DIR "/simple.c";
    const char *output = TEST_DIR "/simple.i";
    char error_msg[256] = {0};
    
    /* 创建测试文件 */
    FILE *fp = fopen(input, "w");
    if (!fp) {
        TEST_FAIL("Cannot create test file");
        return;
    }
    fprintf(fp, "int main() { return 0; }\n");
    fclose(fp);
    
    int ret = run_lpp(input, output, NULL, error_msg, sizeof(error_msg));
    
    if (ret == 0 && file_exists(output)) {
        TEST_PASS();
        unlink(output);
    } else {
        TEST_FAIL(error_msg[0] ? error_msg : "Processing failed");
    }
    
    unlink(input);
}

/* 测试 4: 空文件 */
static void test_empty_file(void)
{
    TEST_START("Empty file");
    
    const char *input = TEST_DIR "/empty.c";
    const char *output = TEST_DIR "/empty.i";
    char error_msg[256] = {0};
    
    /* 创建空文件 */
    FILE *fp = fopen(input, "w");
    if (!fp) {
        TEST_FAIL("Cannot create test file");
        return;
    }
    fclose(fp);
    
    int ret = run_lpp(input, output, NULL, error_msg, sizeof(error_msg));
    
    if (ret == 0) {
        TEST_PASS();
        unlink(output);
    } else {
        TEST_FAIL(error_msg[0] ? error_msg : "Processing failed");
    }
    
    unlink(input);
}

/* 测试 5: 注释处理 */
static void test_comments(void)
{
    TEST_START("Comment handling");
    
    const char *input = TEST_DIR "/comments.c";
    const char *output = TEST_DIR "/comments.i";
    char error_msg[256] = {0};
    
    /* 创建测试文件 */
    FILE *fp = fopen(input, "w");
    if (!fp) {
        TEST_FAIL("Cannot create test file");
        return;
    }
    fprintf(fp, "/* block comment */\n");
    fprintf(fp, "// line comment\n");
    fprintf(fp, "int x; /* inline comment */\n");
    fclose(fp);
    
    int ret = run_lpp(input, output, NULL, error_msg, sizeof(error_msg));
    
    if (ret == 0) {
        TEST_PASS();
        unlink(output);
    } else {
        TEST_FAIL(error_msg[0] ? error_msg : "Processing failed");
    }
    
    unlink(input);
}

/* 测试 6: 字符串处理 */
static void test_strings(void)
{
    TEST_START("String literals");
    
    const char *input = TEST_DIR "/strings.c";
    const char *output = TEST_DIR "/strings.i";
    char error_msg[256] = {0};
    
    /* 创建测试文件 */
    FILE *fp = fopen(input, "w");
    if (!fp) {
        TEST_FAIL("Cannot create test file");
        return;
    }
    fprintf(fp, "char *s1 = \"hello\";\n");
    fprintf(fp, "char c = 'x';\n");
    fprintf(fp, "char *s2 = \"string with \\\"escape\\\"\";\n");
    fclose(fp);
    
    int ret = run_lpp(input, output, NULL, error_msg, sizeof(error_msg));
    
    if (ret == 0) {
        TEST_PASS();
        unlink(output);
    } else {
        TEST_FAIL(error_msg[0] ? error_msg : "Processing failed");
    }
    
    unlink(input);
}

/* 测试 7: 数字处理 */
static void test_numbers(void)
{
    TEST_START("Number literals");
    
    const char *input = TEST_DIR "/numbers.c";
    const char *output = TEST_DIR "/numbers.i";
    char error_msg[256] = {0};
    
    /* 创建测试文件 */
    FILE *fp = fopen(input, "w");
    if (!fp) {
        TEST_FAIL("Cannot create test file");
        return;
    }
    fprintf(fp, "int a = 123;\n");
    fprintf(fp, "int b = 0xFF;\n");
    fprintf(fp, "int c = 0755;\n");
    fprintf(fp, "double d = 3.14;\n");
    fprintf(fp, "double e = 1.5e-10;\n");
    fclose(fp);
    
    int ret = run_lpp(input, output, NULL, error_msg, sizeof(error_msg));
    
    if (ret == 0) {
        TEST_PASS();
        unlink(output);
    } else {
        TEST_FAIL(error_msg[0] ? error_msg : "Processing failed");
    }
    
    unlink(input);
}

/* 测试 8: 文件不存在 */
static void test_file_not_found(void)
{
    TEST_START("File not found");
    
    char cmd[256];
    snprintf(cmd, sizeof(cmd), "%s %s/nonexistent.c -o /dev/null 2>/dev/null", 
             LPP_BIN, TEST_DIR);
    int ret = system(cmd);
    
    /* 应该返回非零值 */
    if (ret != 0) {
        TEST_PASS();
    } else {
        TEST_FAIL("Should fail for non-existent file");
    }
}

/* 测试 9: -D 定义宏 */
static void test_define_macro(void)
{
    TEST_START("-D macro definition");
    
    const char *input = TEST_DIR "/define.c";
    const char *output = TEST_DIR "/define.i";
    char error_msg[256] = {0};
    
    /* 创建测试文件 */
    FILE *fp = fopen(input, "w");
    if (!fp) {
        TEST_FAIL("Cannot create test file");
        return;
    }
    fprintf(fp, "#ifdef TEST_MACRO\n");
    fprintf(fp, "int defined = 1;\n");
    fprintf(fp, "#else\n");
    fprintf(fp, "int defined = 0;\n");
    fprintf(fp, "#endif\n");
    fclose(fp);
    
    int ret = run_lpp(input, output, "-DTEST_MACRO", error_msg, sizeof(error_msg));
    
    if (ret == 0) {
        TEST_PASS();
        unlink(output);
    } else {
        TEST_FAIL(error_msg[0] ? error_msg : "Processing failed");
    }
    
    unlink(input);
}

/* 测试 10: 多行输入 */
static void test_multiline(void)
{
    TEST_START("Multiline input");
    
    const char *input = TEST_DIR "/multiline.c";
    const char *output = TEST_DIR "/multiline.i";
    char error_msg[256] = {0};
    
    /* 创建测试文件 */
    FILE *fp = fopen(input, "w");
    if (!fp) {
        TEST_FAIL("Cannot create test file");
        return;
    }
    fprintf(fp, "int main() {\n");
    fprintf(fp, "    int x = 1;\n");
    fprintf(fp, "    int y = 2;\n");
    fprintf(fp, "    return x + y;\n");
    fprintf(fp, "}\n");
    fclose(fp);
    
    int ret = run_lpp(input, output, NULL, error_msg, sizeof(error_msg));
    
    if (ret == 0) {
        TEST_PASS();
        unlink(output);
    } else {
        TEST_FAIL(error_msg[0] ? error_msg : "Processing failed");
    }
    
    unlink(input);
}

/*------------------------------------------------------------
 * 主测试运行器
 *------------------------------------------------------------*/

int main(void)
{
    printf("\n");
    printf("==========================================\n");
    printf("  LPP Preprocessor Unit Tests\n");
    printf("==========================================\n\n");
    
    /* 确保 lpp 存在 */
    if (!file_exists(LPP_BIN)) {
        printf("ERROR: lpp binary not found. Run 'make lpp' first.\n");
        return 1;
    }
    
    printf("Running tests...\n\n");
    
    /* 基本功能测试 */
    printf("--- Basic Tests ---\n");
    test_help();
    test_version();
    test_file_not_found();
    
    /* 文件处理测试 */
    printf("\n--- File Processing Tests ---\n");
    test_simple_file();
    test_empty_file();
    test_multiline();
    
    /* 词法分析测试 */
    printf("\n--- Lexical Analysis Tests ---\n");
    test_comments();
    test_strings();
    test_numbers();
    
    /* 预处理测试 */
    printf("\n--- Preprocessing Tests ---\n");
    test_define_macro();
    
    /* 结果汇总 */
    printf("\n==========================================\n");
    printf("  Test Results\n");
    printf("==========================================\n");
    printf("  Total:  %d\n", tests_total);
    printf("  \033[32mPassed:\033[0m %d\n", tests_passed);
    printf("  \033[31mFailed:\033[0m %d\n", tests_failed);
    printf("==========================================\n\n");
    
    return (tests_failed > 0) ? 1 : 0;
}
