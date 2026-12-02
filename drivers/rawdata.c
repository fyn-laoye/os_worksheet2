#include "rawdata.h"

/* Helper declared in kmain.c */
extern void itoa(int num, char *str);

#define RAWDATA_PRESET_COUNT 5

static const char *preset_prompts[RAWDATA_PRESET_COUNT] = {
    "Total points scored",
    "Weekly study hours",
    "Monthly budget remaining",
    "Items per batch",
    "Average score / split total"
};

static rawdata_entry_t rawdata_store[RAWDATA_MAX_ENTRIES];
static int rawdata_count = 0;

static void copy_str(char *dst, const char *src, int max_len) {
    int i = 0;
    if (max_len <= 0) return;
    while (src[i] != '\0' && i < max_len - 1) {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

void rawdata_init(void) {
    rawdata_count = 0;
    for (int i = 0; i < RAWDATA_MAX_ENTRIES; i++) {
        rawdata_store[i].valid = 0;
    }
}

int rawdata_preset_count(void) {
    return RAWDATA_PRESET_COUNT;
}

const char *rawdata_get_preset(int index) {
    if (index < 0 || index >= RAWDATA_PRESET_COUNT) {
        return 0;
    }
    return preset_prompts[index];
}

void rawdata_print_presets(void) {
    char num_buf[16];
    fb_write_str("Pre-installed prompts:\n");
    for (int i = 0; i < RAWDATA_PRESET_COUNT; i++) {
        fb_write_str("  ");
        itoa(i + 1, num_buf);
        fb_write_str(num_buf);
        fb_write_str(". ");
        fb_write_str(preset_prompts[i]);
        fb_write_str("\n");
    }
}

/* Parse whitespace-separated integers from user input */
int rawdata_parse_numbers(const char *line, int *out_nums, int max_nums) {
    int i = 0;
    int count = 0;

    while (line[i] != '\0') {
        while (line[i] == ' ' || line[i] == '\t') {
            i++;
        }
        if (line[i] == '\0') break;

        if (count >= max_nums) {
            return -1; /* Too many numbers */
        }

        int sign = 1;
        if (line[i] == '-') {
            sign = -1;
            i++;
        } else if (line[i] == '+') {
            i++;
        }

        /* Must have at least one digit after optional sign */
        if (line[i] < '0' || line[i] > '9') {
            return -2; /* Invalid token */
        }

        int val = 0;
        while (line[i] >= '0' && line[i] <= '9') {
            val = val * 10 + (line[i] - '0');
            i++;
        }

        /* Reject trailing non-space characters attached to a number */
        if (line[i] != '\0' && line[i] != ' ' && line[i] != '\t') {
            return -2;
        }

        out_nums[count++] = val * sign;
    }

    return count;
}

/* Compute left-to-right arithmetic across 2 or more numbers */
int rawdata_eval(char op, const int *nums, int count, int *out_result, const char **err_msg) {
    if (count < 2) {
        if (err_msg) *err_msg = "Please enter at least 2 numbers.\n";
        return 0;
    }

    if (op != '+' && op != '-' && op != '*' && op != '/') {
        if (err_msg) *err_msg = "Invalid operation. Use +, -, *, or /.\n";
        return 0;
    }

    int acc = nums[0];
    for (int i = 1; i < count; i++) {
        if (op == '+') {
            acc += nums[i];
        } else if (op == '-') {
            acc -= nums[i];
        } else if (op == '*') {
            acc *= nums[i];
        } else if (op == '/') {
            if (nums[i] == 0) {
                if (err_msg) *err_msg = "Error: Division by zero.\n";
                return 0;
            }
            acc /= nums[i];
        }
    }

    *out_result = acc;
    return 1;
}

/* Save entry into .rawdata memory table */
int rawdata_add(const char *question, char op, const int *nums, int count, int result) {
    int idx;
    if (rawdata_count < RAWDATA_MAX_ENTRIES) {
        idx = rawdata_count++;
    } else {
        /* Shift older entries up if buffer is full */
        for (int i = 1; i < RAWDATA_MAX_ENTRIES; i++) {
            rawdata_store[i - 1] = rawdata_store[i];
            rawdata_store[i - 1].id = i;
        }
        idx = RAWDATA_MAX_ENTRIES - 1;
    }

    rawdata_entry_t *e = &rawdata_store[idx];
    e->id = idx + 1;
    copy_str(e->question, question, RAWDATA_MAX_QUESTION);
    e->op = op;
    e->count = (count > RAWDATA_MAX_NUMBERS) ? RAWDATA_MAX_NUMBERS : count;
    for (int i = 0; i < e->count; i++) {
        e->numbers[i] = nums[i];
    }
    e->result = result;
    e->valid = 1;
    return e->id;
}

void rawdata_print_entry(const rawdata_entry_t *entry) {
    char buf[16];

    fb_write_str("[.rawdata #");
    itoa(entry->id, buf);
    fb_write_str(buf);
    fb_write_str("] ");
    fb_write_str(entry->question);
    fb_write_str("\n");

    fb_write_str("  Numbers (");
    char op_str[2] = { entry->op, '\0' };
    fb_write_str(op_str);
    fb_write_str("): ");

    for (int i = 0; i < entry->count; i++) {
        itoa(entry->numbers[i], buf);
        fb_write_str(buf);
        if (i < entry->count - 1) {
            fb_write_str(", ");
        }
    }
    fb_write_str("\n");

    fb_write_str("  Answer: ");
    itoa(entry->result, buf);
    fb_write_str(buf);
    fb_write_str("\n");
}

void rawdata_print_all(void) {
    if (rawdata_count == 0) {
        fb_write_str("No .rawdata entries saved yet. Type 'calc' to create one.\n");
        return;
    }

    fb_write_str("--- Saved .rawdata Records ---\n");
    for (int i = 0; i < rawdata_count; i++) {
        if (rawdata_store[i].valid) {
            rawdata_print_entry(&rawdata_store[i]);
        }
    }
}