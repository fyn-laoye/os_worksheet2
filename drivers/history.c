#include "history.h"
#include "framebuffer.h"

static char history_buffer[HISTORY_MAX][CMD_MAX_LEN];
static int history_count = 0;

static void str_cpy(char *dest, const char *src, int max) {
    int i = 0;
    while (src[i] != '\0' && i < max - 1) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void history_init(void) {
    history_count = 0;
    for (int i = 0; i < HISTORY_MAX; i++) {
        history_buffer[i][0] = '\0';
    }
}

void history_add(const char *cmd) {
    if (cmd[0] == '\0') return;

    if (history_count < HISTORY_MAX) {
        str_cpy(history_buffer[history_count], cmd, CMD_MAX_LEN);
        history_count++;
    } else {
        for (int i = 1; i < HISTORY_MAX; i++) {
            str_cpy(history_buffer[i - 1], history_buffer[i], CMD_MAX_LEN);
        }
        str_cpy(history_buffer[HISTORY_MAX - 1], cmd, CMD_MAX_LEN);
    }
}

void history_print(void) {
    if (history_count == 0) {
        fb_write_str("No command history available.\n");
        return;
    }

    fb_write_str("  #  Command\n");
    fb_write_str("---------------------\n");

    for (int i = 0; i < history_count; i++) {
        char num_str[5];
        num_str[0] = ' ';
        num_str[1] = '0' + (i + 1);
        num_str[2] = ' ';
        num_str[3] = ' ';
        num_str[4] = '\0';

        fb_write_str(num_str);
        fb_write_str(history_buffer[i]);
        fb_write_str("\n");
    }
}
