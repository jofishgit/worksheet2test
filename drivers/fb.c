#include "fb.h"
#include "../source/io.h"

#define FB_ADDRESS           0x000B8000
#define FB_COMMAND_PORT      0x3D4
#define FB_DATA_PORT         0x3D5
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND  15

static char * const fb = (char *) FB_ADDRESS;
static unsigned short cursor_x = 0;
static unsigned short cursor_y = 0;
static unsigned char current_fg = FB_GREEN;
static unsigned char current_bg = FB_BLACK;

static void sync_hardware_cursor(void) {
    unsigned short pos = cursor_y * FB_WIDTH + cursor_x;
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT,    (pos >> 8) & 0x00FF);
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT,    pos & 0x00FF);
}

void fb_set_color(unsigned char fg, unsigned char bg) {
    current_fg = fg & 0x0F;
    current_bg = bg & 0x0F;
}

void fb_move(unsigned short x, unsigned short y) {
    if (x >= FB_WIDTH)  x = FB_WIDTH - 1;
    if (y >= FB_HEIGHT) y = FB_HEIGHT - 1;
    cursor_x = x;
    cursor_y = y;
    sync_hardware_cursor();
}

void fb_clear(void) {
    for (unsigned int i = 0; i < FB_WIDTH * FB_HEIGHT; i++) {
        fb_write_cell(i, ' ', current_fg, current_bg);
    }
    fb_move(0, 0);
}

void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg) {
    fb[2 * i] = c;
    fb[2 * i + 1] = ((bg & 0x0F) << 4) | (fg & 0x0F);
}

void fb_put_char(char c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\r') {
        cursor_x = 0;
    } else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
        } else if (cursor_y > 0) {
            cursor_y--;
            cursor_x = FB_WIDTH - 1;
        }
        fb_write_cell(cursor_y * FB_WIDTH + cursor_x, ' ', current_fg, current_bg);
    } else {
        fb_write_cell(cursor_y * FB_WIDTH + cursor_x, c, current_fg, current_bg);
        cursor_x++;
        if (cursor_x >= FB_WIDTH) {
            cursor_x = 0;
            cursor_y++;
        }
    }

    if (cursor_y >= FB_HEIGHT) {
        cursor_y = FB_HEIGHT - 1;
    }
    sync_hardware_cursor();
}

void fb_write(const char *buf, unsigned int len) {
    for (unsigned int i = 0; i < len; i++) {
        fb_put_char(buf[i]);
    }
}

void fb_write_string(const char *str) {
    unsigned int i = 0;
    while (str[i] != '\0') {
        fb_put_char(str[i]);
        i++;
    }
}

void fb_write_int(int num) {
    char buf[12];
    int i = 0;
    unsigned int u;

    if (num == 0) {
        fb_put_char('0');
        return;
    }

    if (num < 0) {
        fb_put_char('-');
        u = (unsigned int)(-(num + 1)) + 1U;
    } else {
        u = (unsigned int)num;
    }

    while (u > 0) {
        buf[i++] = '0' + (u % 10);
        u /= 10;
    }

    while (i > 0) {
        fb_put_char(buf[--i]);
    }
}