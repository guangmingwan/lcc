#if defined(__GNUC__)
  #define LAVA_NATIVE_COMPILED 1
  #define LAVA_WIDTH 160
  #define LAVA_HEIGHT 80
  #define LAVA_COLOR 4
  #define LAVA_ENCODING_UTF8 1
  #include "../common/lava_rt_native.h"
#else

#width 160
#height 80
#color 4
#bigram
#encoding utf8

#endif
// 文曲星 LavaX 电子书阅读器（修复优化版）
#define MAX_BOOKMARK      10
#define PAGE_SIZE         130
#define SCREEN_WIDTH      160
#define SCREEN_HEIGHT     80
#define PROGRESS_WIDTH    3
#define FILE_PATH_MAX     128
#define NAME_MAX          16

// 按键定义
#define KEY_ENTER           13
#define KEY_UP              20
#define KEY_DOWN            21
#define KEY_LEFT            23
#define KEY_RIGHT           22
#define KEY_ESC             27

struct TIME {
    int year;
    char month;
    char day;
    char hour;
    char minute;
    char second;
    char week;
};

struct Bookmark {
    char filename[FILE_PATH_MAX];
    long offset;
    long total;
    char name_short[8];
};

char g_last_file[FILE_PATH_MAX];
long g_last_offset = 0;
long g_file_total = 0;
int  g_auto_flip = 0;
int  g_auto_tick = 0;
struct Bookmark g_bm[MAX_BOOKMARK];
int  g_bm_count = 0;
char g_file_list[32][FILE_PATH_MAX];
int  g_file_count = 0;

// ==============================================
// 辅助函数: 安全拷贝并截断
// ==============================================
void safe_name_copy(char *dest, char *src, int n) {
    int len;
    len = strlen(src);
    if(len >= n) len = n - 1;
    memcpy(dest, src, len);
    dest[len] = 0;
}

// ==============================================
// 列出 LavaData 下所有 .txt 文件
// ==============================================
void scan_txt_files() {
    char buf[32][16];
    int i, j, n;
    char ext[5];
    char name[16];
    g_file_count = 0;
    
    printf("[DEBUG] scan_txt_files: starting\n");
      if(ChDir("/LavaData") == 0) {
         SetScreen(0);
         ClearScreen();

         printf("Cannot chdir /LavaData");
         TextOut(0, 0, "无法进入 /LavaData", 1);
         
         Refresh();
         getchar();
         return;
     }
    printf("[DEBUG] scan_txt_files: chdir /LavaData OK\n");
    
    n = FindFile(0, 32, (char*)buf);
    printf("Found %d files in /LavaData\n", n);
    printf("[DEBUG] scan_txt_files: Start processing %d files\n", n);
    for(i=0; i<n && g_file_count<32; i++) {
        strcpy(name, buf[i]);
        printf("[DEBUG] File %d: %s\n", i, name);
        j = strlen(name)-4;
        if(j>=0) {
            strcpy(ext, name+j);
            if(ext[0]=='.' && (ext[1]=='t'||ext[1]=='T')
               && (ext[2]=='x'||ext[2]=='X')
               && (ext[3]=='t'||ext[3]=='T'))
            {
                strcpy(g_file_list[g_file_count], name);
                printf("[DEBUG] Added txt file: %s -> index %d\n", name, g_file_count);
                g_file_count++;
            }
        }
    }
    printf("[DEBUG] scan_txt_files: done, total txt files: %d\n", g_file_count);
}

// ==============================================
// 文件选择界面
// ==============================================
int select_file_ui() {
    int sel, key, i, idx, start;

    sel = 0;
     if(g_file_count == 0) {
         SetScreen(0);
         ClearScreen();
         
         printf("No txt files found in /LavaData");
         TextOut(0, 0, "无TXT文件", 1);

         Refresh();
         getchar();
         return -1;
     }
     printf("Entering file selection UI\n");
     while(1) {
         SetScreen(0);
         ClearScreen();

         printf("File selection UI: sel=%d\n", sel);
         TextOut(0, 0, "选择电子书:", 1);

        start = (sel / 4) * 4;
         char line[32];
         for(i=0; i<4 && (start + i) < g_file_count; i++) {
            printf("[DEBUG] Displaying file index %d: %s\n", start + i, g_file_list[start + i]);
             idx = start + i;
             if(idx == sel) {
                 sprintf(line, ">%s", g_file_list[idx]);
                 TextOut(0, (i+1)*16, line, 1);
             } else {
                 sprintf(line, " %s", g_file_list[idx]);
                 TextOut(0, (i+1)*16, line, 1);
             }
             printf("[DEBUG] Displayed file index %d: %s\n", idx, line);
         }

        key = getchar();
        if(key == KEY_ESC) return -1;
        if(key == KEY_ENTER) return sel;
        if(key == KEY_UP && sel>0) sel--;
        if(key == KEY_DOWN && sel<g_file_count-1) sel++;
    }
}

// ==============================================
// 绘制进度条
// ==============================================
void draw_progress(long pos, long total) {
    int h;
    if(total <= 0) return;
    h = (pos * SCREEN_HEIGHT) / total;
    if(h > SCREEN_HEIGHT) h = SCREEN_HEIGHT;

    Block(SCREEN_WIDTH-PROGRESS_WIDTH, 0, SCREEN_WIDTH-1, SCREEN_HEIGHT-1, 0);
    Block(SCREEN_WIDTH-PROGRESS_WIDTH, SCREEN_HEIGHT-h,
          SCREEN_WIDTH-1, SCREEN_HEIGHT-1, 1);
}

// ==============================================
// 保存书签
// ==============================================
void save_bookmark(char* file, long pos, long total) {
    int i;

    for(i=0; i<g_bm_count; i++) {
        if(strcmp(g_bm[i].filename, file) == 0) {
            g_bm[i].offset = pos;
            g_bm[i].total = total;
            return;
        }
    }

    if(g_bm_count >= MAX_BOOKMARK) return;

    strcpy(g_bm[g_bm_count].filename, file);
    g_bm[g_bm_count].offset = pos;
    g_bm[g_bm_count].total = total;
    // 取文件名的一部分作为简短显示名
    safe_name_copy(g_bm[g_bm_count].name_short, file, 8);
    g_bm_count++;
}

void display_page(char* str) {
    int i, line_ptr, len;
    int x, y;
    char line[32];  // 每行最多26字节（13个汉字）
    char c;

    x = 0;
    y = 0;
    line_ptr = 0;
    len = strlen(str);

    for (i = 0; i < len && y < SCREEN_HEIGHT; i++) {
        c = *(char*)(str + i);

        // 跳过回车符
        if (c == '\r') continue;

         // 处理换行符
         if (c == '\n') {
             line[line_ptr] = 0;  // 结束当前行
             TextOut(0, y, line, 1);
             y += 16;  // 下一行
             line_ptr = 0;  // 重置指针
             continue;
         }

          // GBK编码：检测高位字节 (bit7=1)，判断是否为汉字
          if (c & 0x80) {
              // 如果剩余空间不足以显示完整的汉字（2字节），则换行
              // 一行最多13汉字=26字节，所以>=25就换行（留2字节）
              if (line_ptr >= 25) {
                  line[line_ptr] = 0;
                  TextOut(0, y, line, 1);
                  y += 16;  // 下一行
                  line_ptr = 0;  // 重置指针
              }
              line[line_ptr++] = c;  // 存储高字节
              i++;  // 跳过下一个字节
              if (i < len) {
                  line[line_ptr++] = *(char*)(str + i);  // 存储低字节
              }
          } else {
              // 处理单字节字符（ASCII字符）
              // 如果只剩1个位置，而当前是ASCII字符，虽然可以放下，但为了避免下一个汉字放不下，直接换行
              if (line_ptr >= 25) {
                  line[line_ptr] = 0;
                  TextOut(0, y, line, 1);
                  y += 16;  // 下一行
                  line_ptr = 0;  // 重置指针
              }
              line[line_ptr++] = c;
          }

          // 如果当前行已经满了，进行换行（保证永远不会超过26）
          if (line_ptr >= 26) {
              line[line_ptr] = 0;
              TextOut(0, y, line, 1);
              y += 16;  // 下一行
              line_ptr = 0;  // 重置指针
          }
     }

     // 最后一行可能没满，需要处理
    if (line_ptr > 0 && y < SCREEN_HEIGHT) {

        // ===== 修复：防止最后是半个汉字 =====
        char last = line[line_ptr - 1];
        int v = last & 0xFF;

        if(v >= 0x81 && v <= 0xFE) {
            // 最后是高字节 → 半个汉字 → 丢掉
            line_ptr--;
        }

        line[line_ptr] = 0;
        TextOut(0, y, line, 1);
    }
}
void read_file(char* path) {
#ifdef LAVA_NATIVE_COMPILED
    FILE *fp;
#else
    char fp;
#endif
    long pos;
    char buf[PAGE_SIZE]; // 多留4字节，防止GBK半个汉字
    int key;
    struct TIME t;
    int last_min;
    long check_pos;
    char check_byte;
    int cnt;
    int i, j, len, cnt1, cnt2;
    if(sizeof(void*) == 8) {
        printf("64位程序\n");
    } else {
        printf("32位程序\n");
    }
    printf("[DEBUG] read_file: opening %s\n", path);
    //fflush(stdout);
    fp = fopen(path, "r");
    if(fp == 0) {
        SetScreen(0);
        printf("打开失败: %s", path);
        getchar();
        return;
    }

    fseek(fp, 0, 2);
    g_file_total = ftell(fp);
    fseek(fp, 0, 0);

    pos = 0;
    if(strcmp(g_last_file, path) == 0)
        pos = g_last_offset;

    last_min = -1;
    int eat_char = 0; // 记录是否已经吃过输入，避免自动翻页后立即响应残留按键
    while(1) {
        eat_char = 0;
        GetTime(&t);
        if(t.minute != last_min) {
            last_min = t.minute;
            strcpy(g_last_file, path);
            g_last_offset = pos;
            save_bookmark(path, pos, g_file_total);
        }

         // 每次读取前统一GBK对齐：确保pos在完整汉字开头
         if(pos > 0 && pos < g_file_total) {
             cnt = 0;
             check_pos = pos - 1;
             // 从当前pos向前一直找，直到遇到非高位字节
             while(check_pos >= 0) {
                 fseek(fp, check_pos, 0);
                 fread(&check_byte, 1, 1, fp);
                 if(check_byte & 0x80) {
                     cnt ^= 1;  // 翻转奇偶计数
                     check_pos--;
                 } else {
                     break;
                 }
             }
             // 如果奇数，说明pos正好在第二个字节，需要调整
             if(cnt && pos < g_file_total - 1) {
                 pos++;
                 // 调整后不要超出文件范围
                 if(pos >= g_file_total) {
                     pos = g_file_total - PAGE_SIZE;
                     if(pos < 0) pos = 0;
                 }
             }
         }
          
          // 现在pos一定在正确边界，读取完整PAGE_SIZE
          fseek(fp, pos, 0);
          memset(buf, 0, PAGE_SIZE); // 先清空，防止残留数据
          fread(buf, 1, PAGE_SIZE, fp);
          
           // GBK修复：确保不在半个汉字结束
           len = strlen(buf);
           if(len > 0) {
               char last = buf[len - 1];
                int v = last & 0xFF;

                // 如果最后一个字节是GBK高字节，说明是“半个汉字”
                if(v >= 0x81 && v <= 0xFE) {
                    buf[len - 1] = 0;  // 直接丢掉
                    eat_char = 1; // 标记已经吃掉一个字节，避免自动翻页后立即响应残留按键
                }
            }

        SetScreen(0);
        ClearScreen();  // 清空屏幕

         display_page(buf);
        draw_progress(pos, g_file_total);
        Refresh();

         key = Inkey(); // 使用非阻塞输入
         if(key != 0) {
              if(key == KEY_ESC) {
                  SetScreen(0);
                  ClearScreen();
                  TextOut(0, 4*16, "保存并退出? (Y/N)", 1);
                  Refresh();
                  key = getchar();
                 if(key=='y' || key=='Y' || key==KEY_ENTER) {
                     strcpy(g_last_file, path);
                     g_last_offset = pos;
                     save_bookmark(path, pos, g_file_total);
                 }
                 break;
             }
             if(key == 's' || key == 'S') {
                 save_bookmark(path, pos, g_file_total);
             }
              if(key == KEY_UP) {
                  pos = pos - PAGE_SIZE;
                  if(pos < 0) pos = 0;
                  g_auto_tick = 0;
                //   if(eat_char == 1) {
                //     pos = pos - 1; // 如果之前吃掉了一个字节，这里需要回退一个字节，确保不会跳过内容
                //     eat_char =0;
                //   }
              }
              if(key == KEY_DOWN || key == KEY_ENTER) {
                  pos = pos + PAGE_SIZE;
                  if(pos >= g_file_total) pos = g_file_total - PAGE_SIZE;
                  if(pos < 0) pos = 0;
                  g_auto_tick = 0;
                   if(eat_char == 1) {
                    pos = pos - 1; // 如果之前吃掉了一个字节，这里需要回退一个字节，确保不会跳过内容
                    eat_char =0;
                  }
              }
        }
        Delay(20);
    }
    fclose(fp);
}

// ==============================================
// 书签列表
// ==============================================
void bookmark_ui() {
    int sel, key, i, pct;

     sel = 0;
     if(g_bm_count == 0) {
         SetScreen(0);
         ClearScreen();
         TextOut(0, 0, "无书签", 1);
         Refresh();
         getchar();
         return;
     }

     while(1) {
         SetScreen(0);
         ClearScreen();
         TextOut(0, 0, "书签列表:", 1);

         char line[40];
         for(i=0; i<4 && i<g_bm_count; i++) {
             pct = 0;
             if(g_bm[i].total > 0)
                 pct = (g_bm[i].offset * 100) / g_bm[i].total;

             if(i == sel) {
                 sprintf(line, ">%d.%s %d%%", i+1, g_bm[i].name_short, pct);
                 TextOut(0, (i+1)*16, line, 1);
             } else {
                 sprintf(line, " %d.%s %d%%", i+1, g_bm[i].name_short, pct);
                 TextOut(0, (i+1)*16, line, 1);
             }
         }

        key = getchar();
        if(key == KEY_ESC) return;
        if(key == KEY_ENTER) {
             read_file(g_bm[sel].filename);
            return;
        }
        if(key == KEY_UP && sel>0) sel--;
        if(key == KEY_DOWN && sel<g_bm_count-1) sel++;
    }
}

// ==============================================
// 自动翻页设置
// ==============================================
 void auto_flip_ui() {
     int key;
     char line[32];
     while(1) {
         SetScreen(0);
         ClearScreen();
         TextOut(0, 0*16, "设置自动翻页", 1);
         sprintf(line, "当前: %d 秒", g_auto_flip);
         TextOut(0, 1*16, line, 1);
         TextOut(0, 2*16, "上/下修改, ENTER确定", 1);
         
         Refresh();
         key = getchar();
        if(key == KEY_UP) g_auto_flip++;
        if(key == KEY_DOWN && g_auto_flip > 0) g_auto_flip--;
        if(key == KEY_ENTER || key == KEY_ESC) break;
        if(g_auto_flip > 99) g_auto_flip = 99;
    }
    g_auto_tick = 0;
}

// ==============================================
// 主菜单
// ==============================================
 void main_ui() {
     int sel, key;
     char full[FILE_PATH_MAX];

     sel = 0;
     while(1) {
         SetScreen(0);
         ClearScreen();
         TextOut(0, 0*16, "===== 电子书 =====", 1);
         TextOut(0, 1*16, "1.文件夹打开", 1);
         TextOut(0, 2*16, "2.继续上次", 1);
         TextOut(0, 3*16, "3.书签", 1);
         TextOut(0, 4*16, "4.自动翻页", 1);
         TextOut(0, 5*16, "5.退出", 1);

         TextOut((sel+1)*16*8, (sel+1)*16, "<", 1);

        key = getchar();
        if(key == KEY_UP) {
            if(sel > 0) sel--;
        }
        if(key == KEY_DOWN) {
            if(sel < 4) sel++;
        }
        if(key == KEY_ENTER) {
             if(sel == 0) {
                 printf("Scanning /LavaData for .txt files...\n");
                 //fflush(stdout);
                 scan_txt_files();
                 printf("[DEBUG] main_ui: scan_txt_files done, calling select_file_ui (%d txt files)\n", g_file_count);
                 //fflush(stdout);
                 key = select_file_ui();
                 printf("[DEBUG] main_ui: select_file_ui returned %d\n", key);
                 //fflush(stdout);
                 if(key >= 0) {
                     strcpy(full, "/LavaData/");
                     strcat(full, g_file_list[key]);
                     printf("opening file: %s\n", full);
                     //fflush(stdout);
                     read_file(full);
                 }
             }
            if(sel == 1) {
                 if(g_last_file[0] != 0) read_file(g_last_file);
                else {
                    SetScreen(0);
                    printf("无记录");
                    getchar();
                }
            }
            if(sel == 2) bookmark_ui();
            if(sel == 3) auto_flip_ui();
            if(sel == 4) exit(0);
        }
    }
}

// ==============================================
// 主函数
// ==============================================
int main() {
    printf("[DEBUG] ebook: main starting\n");
//    fflush(stdout);
    SetGraphMode(1);
    printf("[DEBUG] ebook: SetGraphMode done\n");
    //fflush(stdout);
    SetScreen(0);
    printf("[DEBUG] ebook: SetScreen done\n");
    //fflush(stdout);
    g_last_file[0] = 0; // 正确初始化
    printf("[DEBUG] ebook: initialization done, entering main_ui\n");
    //fflush(stdout);
    main_ui();
    printf("[DEBUG] ebook: main_ui returned, exiting\n");
    //fflush(stdout);
    return 0;
}

/* On Linux, we need a regular main function that calls SDL_main */
#if defined(__GNUC__) && defined(__linux__)
  #undef main /* Don't rename this main function! */
  extern int SDL_main(int argc, char *argv[]);
  int main(int argc, char *argv[]) {
      return SDL_main(argc, argv);
  }
#endif
