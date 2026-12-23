extern char data_02101164[], data_02101174[], data_02101180[], data_0210121c[], data_0210122c[];
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern int func_020aace8(const char *s);
extern unsigned char *func_020aafd0(unsigned char *haystack, const unsigned char *needle);

int func_02060250(char *line, char *key, char *out, int size) {
    int delimiter;
    char *start;
    int i;
    int c;
    if (line == 0) func_020a6c60(data_0210121c, data_02101164, 0, 0x10d);
    if (key == 0) func_020a6c60(data_02101174, data_02101164, 0, 0x10e);
    if (out == 0) func_020a6c60(data_02101180, data_02101164, 0, 0x10f);
    if (size <= 0) func_020a6c60(data_0210122c, data_02101164, 0, 0x110);
    delimiter = *key;
    start = (char *)func_020aafd0((unsigned char *)line, (const unsigned char *)key);
    if (start == 0) return 0;
    start += func_020aace8(key);
    size--;
    i = 0;
    while (i < size && (c = start[i]) != 0 && c != delimiter) {
        out[i] = c;
        i++;
    }
    out[i] = 0;
    return 1;
}



