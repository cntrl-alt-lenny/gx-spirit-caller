#include <runtime/string_compare.h>

extern char data_02101244[], data_02101254[], data_02101260[], data_021012fc[], data_0210130c[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int func_020aaddc(const char *s);

int Gpi_CopyCommandValue(char *line, char *key, char *out, int size) {
    int delimiter;
    char *start;
    int i;
    int c;
    if (line == 0) Assert_Fail(data_021012fc, data_02101244, 0, 0x10d);
    if (key == 0) Assert_Fail(data_02101254, data_02101244, 0, 0x10e);
    if (out == 0) Assert_Fail(data_02101260, data_02101244, 0, 0x10f);
    if (size <= 0) Assert_Fail(data_0210130c, data_02101244, 0, 0x110);
    delimiter = *key;
    start = (char *)strstr((unsigned char *)line, (const unsigned char *)key);
    if (start == 0) return 0;
    start += func_020aaddc(key);
    size--;
    i = 0;
    while (i < size && (c = start[i]) != 0 && c != delimiter) {
        out[i] = c;
        i++;
    }
    out[i] = 0;
    return 1;
}



