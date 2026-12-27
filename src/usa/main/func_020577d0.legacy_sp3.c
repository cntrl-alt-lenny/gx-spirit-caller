#include <runtime/stdio.h>
#include <runtime/string_compare.h>
#include <runtime/string_size.h>

extern int Gpi_CopyCommandValue(char *line, char *key, char *out, int size);
extern unsigned char data_020fffc4[];
extern char data_020fffcc[];
extern char data_020fffd0[];
struct Buffer { char *data; int unk4; int size; int used; };
int func_020577d0(void *ctx, struct Buffer *buf, char **out, int *value, int *length) {
    char tmp[16];
    char *end;
    int n;
    *out = 0;
    if (buf->size < 5) return 0;
    end = Strchr(buf->data, 10);
    if (end) {
        if (strncmp((unsigned char *)(end - 5), data_020fffc4, 5) != 0) return 3;
        *end = 0;
        if (Gpi_CopyCommandValue(buf->data, data_020fffcc, tmp, 16) == 0) return 3;
        *value = atol(tmp);
        if (Gpi_CopyCommandValue(buf->data, data_020fffd0, tmp, 16) == 0) return 3;
        n = atol(tmp);
        if (buf->size > n + 1 + (end - buf->data)) {
            if (end[n + 1] != 0) return 3;
            *out = end + 1;
            *length = n;
            buf->used = n + 1 + (end - buf->data) + 1;
        } else {
            *end = 10;
        }
    }
    return 0;
}


