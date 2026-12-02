#ifndef HISTORY_H
#define HISTORY_H

#define HISTORY_MAX 10
#define CMD_MAX_LEN 128

void history_init(void);
void history_add(const char *cmd);
void history_print(void);

#endif
