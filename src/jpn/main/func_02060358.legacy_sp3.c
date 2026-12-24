#include <runtime/stdio.h>

extern char data_02101234[];
extern char data_0210123c[];
extern char data_02101244[];
extern char data_02101250[];
extern int strncmp(void *a, void *h, unsigned int n);
extern int func_02060250(char *line, char *key, char *out, int size);
extern char *strstr(char *haystack, char *needle);
extern void Gpi_QueueError(void *a0, int a1, int a2);

int func_02060358(char **ctx, char *line, int check) {
    char *st = *ctx;
    char buf[0x10];
    int found;

    if (strncmp(line, data_02101234, 7) == 0) {
        if (func_02060250(line, data_0210123c, buf, 0x10) != 0) {
            *(int *)(st + 0x418) = atol(buf);
        }
        if (func_02060250(line, data_02101244, st, 0x100) == 0) {
            *st = 0;
        }
        if (check != 0) {
            found = strstr(line, data_02101250) != 0 ? 1 : 0;
            Gpi_QueueError(ctx, 4, found ? 1 : 0);
        }
        return 1;
    }
    return 0;
}
