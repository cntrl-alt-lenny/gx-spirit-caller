extern char data_02101234[];
extern char data_0210123c[];
extern char data_02101244[];
extern char data_02101250[];
extern int func_020aaf60(void *a, void *h, unsigned int n);
extern int func_02060250(char *line, char *key, char *out, int size);
extern int func_020acd0c(const char *s);
extern char *func_020aafd0(char *haystack, char *needle);
extern void func_02058560(void *a0, int a1, int a2);

int func_02060358(char **ctx, char *line, int check) {
    char *st = *ctx;
    char buf[0x10];
    int found;

    if (func_020aaf60(line, data_02101234, 7) == 0) {
        if (func_02060250(line, data_0210123c, buf, 0x10) != 0) {
            *(int *)(st + 0x418) = func_020acd0c(buf);
        }
        if (func_02060250(line, data_02101244, st, 0x100) == 0) {
            *st = 0;
        }
        if (check != 0) {
            found = func_020aafd0(line, data_02101250) != 0 ? 1 : 0;
            func_02058560(ctx, 4, found ? 1 : 0);
        }
        return 1;
    }
    return 0;
}
