#ifndef RAWDATA_H
#define RAWDATA_H

#include "framebuffer.h"

#define RAWDATA_MAX_ENTRIES 32
#define RAWDATA_MAX_QUESTION 80
#define RAWDATA_MAX_NUMBERS 16

typedef struct {
    int id;
    char question[RAWDATA_MAX_QUESTION];
    char op;
    int numbers[RAWDATA_MAX_NUMBERS];
    int count;
    int result;
    int valid;
} rawdata_entry_t;

void rawdata_init(void);
int rawdata_preset_count(void);
const char *rawdata_get_preset(int index);
void rawdata_print_presets(void);
int rawdata_parse_numbers(const char *line, int *out_nums, int max_nums);
int rawdata_eval(char op, const int *nums, int count, int *out_result, const char **err_msg);
int rawdata_add(const char *question, char op, const int *nums, int count, int result);
void rawdata_print_entry(const rawdata_entry_t *entry);
void rawdata_print_all(void);

#endif