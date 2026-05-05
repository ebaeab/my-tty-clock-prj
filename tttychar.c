
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>
#include <sys/ioctl.h>

/* ANSI控制代码 */
#define COLOR_RESET   "\033[0m"
#define COLOR_BLACK   "\033[30m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN    "\033[36m"
#define COLOR_WHITE   "\033[37m"
#define BG_BLACK      "\033[40m"
#define BG_RED        "\033[41m"
#define BG_GREEN      "\033[42m"
#define BG_YELLOW     "\033[43m"
#define BG_BLUE       "\033[44m"
#define BG_MAGENTA    "\033[45m"
#define BG_CYAN       "\033[46m"
#define BG_WHITE      "\033[47m"
#define CLEAR_SCREEN  "\033[2J"
#define CURSOR_HOME   "\033[H"
#define CURSOR_HIDE   "\033[?25l"
#define CURSOR_SHOW   "\033[?25h"

/* 全局变量，用于信号处理 */
volatile sig_atomic_t running = 1;

/* 字体数据 - 现代极简风格，细线条 */
static const char *font[128][15] = {
    ['0'] = {
        " ###### ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ###### ",
        "        ",
        "        "
    },
    ['1'] = {
        "   ###  ",
        "   ###  ",
        "   ###  ",
        "   ###  ",
        "   ###  ",
        "   ###  ",
        "   ###  ",
        "   ###  ",
        "   ###  ",
        "   ###  ",
        "   ###  ",
        "   ###  ",
        "   ###  ",
        "        ",
        "        "
    },
    ['2'] = {
        " ###### ",
        " ##  ## ",
        " ##  ## ",
        "     ## ",
        "     ## ",
        "     ## ",
        " ###### ",
        " ###### ",
        " ##     ",
        " ##     ",
        " ##     ",
        " ##  ## ",
        " ###### ",
        "        ",
        "        "
    },
    ['3'] = {
        " ###### ",
        " ##  ## ",
        " ##  ## ",
        "     ## ",
        "     ## ",
        "     ## ",
        " ###### ",
        " ###### ",
        "     ## ",
        "     ## ",
        "     ## ",
        " ##  ## ",
        " ###### ",
        "        ",
        "        "
    },
    ['4'] = {
        " ##     ",
        " ##     ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ###### ",
        " ###### ",
        "     ## ",
        "     ## ",
        "     ## ",
        "     ## ",
        "     ## ",
        "        ",
        "        "
    },
    ['5'] = {
        " ###### ",
        " ##     ",
        " ##     ",
        " ##     ",
        " ##     ",
        " ##     ",
        " ###### ",
        " ###### ",
        "     ## ",
        "     ## ",
        "     ## ",
        " ##  ## ",
        " ###### ",
        "        ",
        "        "
    },
    ['6'] = {
        " ###### ",
        " ##  ## ",
        " ##     ",
        " ##     ",
        " ##     ",
        " ##     ",
        " ###### ",
        " ###### ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ###### ",
        "        ",
        "        "
    },
    ['7'] = {
        " ###### ",
        " ##  ## ",
        " ##  ## ",
        "     ## ",
        "     ## ",
        "     ## ",
        "     ## ",
        "     ## ",
        "     ## ",
        "     ## ",
        "     ## ",
        "     ## ",
        "     ## ",
        "        ",
        "        "
    },
    ['8'] = {
        " ###### ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ###### ",
        " ###### ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ###### ",
        "        ",
        "        "
    },
    ['9'] = {
        " ###### ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ##  ## ",
        " ###### ",
        " ###### ",
        "     ## ",
        "     ## ",
        "     ## ",
        " ##  ## ",
        " ###### ",
        "        ",
        "        "
    },
    [':'] = {
        "        ",
        "        ",
        "  ####  ",
        "  ####  ",
        "        ",
        "        ",
        "        ",
        "        ",
        "        ",
        "  ####  ",
        "  ####  ",
        "        ",
        "        ",
        "        ",
        "        "
    },
    [' '] = {
        "        ",
        "        ",
        "        ",
        "        ",
        "        ",
        "        ",
        "        ",
        "        ",
        "        ",
        "        ",
        "        ",
        "        ",
        "        ",
        "        ",
        "        "
    }
};

/* 信号处理函数 - Ctrl+C */
void handle_sigint(int sig) {
    (void)sig;
    running = 0;
}

/* 获取背景色代码 */
const char* get_bg_color_code(int color) {
    switch(color) {
        case 0: return BG_BLACK;
        case 1: return BG_RED;
        case 2: return BG_GREEN;
        case 3: return BG_YELLOW;
        case 4: return BG_BLUE;
        case 5: return BG_MAGENTA;
        case 6: return BG_CYAN;
        case 7: return BG_WHITE;
        default: return BG_WHITE;
    }
}

/* 获取前景色代码 */
const char* get_fg_color_code(int color) {
    switch(color) {
        case 0: return COLOR_BLACK;
        case 1: return COLOR_RED;
        case 2: return COLOR_GREEN;
        case 3: return COLOR_YELLOW;
        case 4: return COLOR_BLUE;
        case 5: return COLOR_MAGENTA;
        case 6: return COLOR_CYAN;
        case 7: return COLOR_WHITE;
        default: return COLOR_WHITE;
    }
}

/* 获取终端尺寸 */
void get_terminal_size(int *rows, int *cols) {
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {
        *rows = ws.ws_row;
        *cols = ws.ws_col;
    } else {
        *rows = 24;
        *cols = 80;
    }
}

/* 移动光标到指定位置 */
void move_cursor(int row, int col) {
    printf("\033[%d;%dH", row, col);
}

/* 打印时间 - 用两个字符表示一个像素 */
void print_time_bg(const char* time_str, int start_row, int start_col, const char* bg_color) {
    int i, j, k, m;
    int len = strlen(time_str);
    const char *glyph;

    for (i = 0; i < 15; i++) {
        move_cursor(start_row + i, 1);
        for (j = 0; j < start_col - 1; j++) {
            printf(" ");
        }
        for (m = 0; m < len; m++) {
            char c = time_str[m];
            glyph = font[(unsigned char)c][i];
            if (!glyph) glyph = font[' '][i];
            for (k = 0; k < 8; k++) {
                if (glyph[k] == '#') {
                    printf("%s  %s", bg_color, COLOR_RESET);
                } else {
                    printf("  ");
                }
            }
            printf("  ");
        }
        printf("\n");
    }
}

/* 打印时间 - 用一个字符表示一个像素 */
void print_time_hash(const char* time_str, int start_row, int start_col, const char* color) {
    int i, j, k, m;
    int len = strlen(time_str);
    const char *glyph;

    printf("%s", color);
    for (i = 0; i < 15; i++) {
        move_cursor(start_row + i, 1);
        for (j = 0; j < start_col - 1; j++) {
            printf(" ");
        }
        for (m = 0; m < len; m++) {
            char c = time_str[m];
            glyph = font[(unsigned char)c][i];
            if (!glyph) glyph = font[' '][i];
            for (k = 0; k < 8; k++) {
                if (glyph[k] == '#') {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf(" ");
        }
        printf("\n");
    }
    printf("%s", COLOR_RESET);
}

/* 显示帮助 */
void show_help(const char* prog) {
    printf("TTY时钟程序\n\n");
    printf("用法: %s [选项]\n\n", prog);
    printf("选项:\n");
    printf("  -c <颜色>    颜色 (0-7)\n");
    printf("                 0=黑, 1=红, 2=绿, 3=黄\n");
    printf("                 4=蓝, 5=品红, 6=青, 7=白(默认)\n");
    printf("  -p           使用#号模式(默认:背景色像素模式)\n");
    printf("  -h           显示此帮助\n\n");
    printf("按 Ctrl+C 退出程序\n\n");
    printf("示例:\n");
    printf("  %s\n", prog);
    printf("  %s -c 2\n", prog);
}

int main(int argc, char* argv[]) {
    int color = 7;
    int use_bg = 1;  /* 默认为背景像素模式 */
    int opt;
    time_t now;
    struct tm *tm_info;
    char time_str[64];
    const char* color_code;
    const char* bg_color;
    int rows, cols;
    int start_row, start_col;
    int total_width;

    /* 解析命令行参数 */
    while ((opt = getopt(argc, argv, "c:ph")) != -1) {
        switch (opt) {
            case 'c':
                color = atoi(optarg);
                if (color < 0) color = 0;
                if (color > 7) color = 7;
                break;
            case 'p':
                use_bg = 0;  /* -p 表示用#号模式 */
                break;
            case 'h':
                show_help(argv[0]);
                return 0;
            default:
                show_help(argv[0]);
                return 1;
        }
    }

    color_code = get_fg_color_code(color);
    bg_color = get_bg_color_code(color);

    /* 设置信号处理 */
    signal(SIGINT, handle_sigint);

    /* 隐藏光标并清屏 */
    printf("%s%s", CURSOR_HIDE, CLEAR_SCREEN);
    fflush(stdout);

    while (running) {
        /* 获取终端尺寸 */
        get_terminal_size(&rows, &cols);

        /* 计算居中位置 */
        if (use_bg) {
            total_width = 8 * 8 * 2 + 7 * 2;
        } else {
            total_width = 8 * 8 + 7;
        }
        start_col = (cols - total_width) / 2;
        if (start_col < 1) start_col = 1;

        start_row = (rows - 15) / 2;
        if (start_row < 1) start_row = 1;

        /* 获取当前时间 */
        time(&now);
        tm_info = localtime(&now);

        /* 格式化时间 */
        strftime(time_str, sizeof(time_str), "%H:%M:%S", tm_info);

        /* 清屏 */
        printf("%s", CLEAR_SCREEN);

        /* 打印时间 */
        if (use_bg) {
            print_time_bg(time_str, start_row, start_col, bg_color);
        } else {
            print_time_hash(time_str, start_row, start_col, color_code);
        }

        fflush(stdout);

        /* 每秒刷新一次 */
        sleep(1);
    }

    /* 恢复光标显示并清屏 */
    printf("%s%s", CURSOR_SHOW, CLEAR_SCREEN);
    fflush(stdout);

    return 0;
}
