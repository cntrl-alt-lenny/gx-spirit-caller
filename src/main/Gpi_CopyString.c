#include <runtime/string.h>

extern char data_02101244;
extern char data_02101338;
extern char data_02101348;
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);

void Gpi_CopyString(char *dst, char *src, int n) {
    if (dst == 0) {
        Assert_Fail(&data_02101338, &data_02101244, 0, 0x2f);
    }
    if (src == 0) {
        Assert_Fail(&data_02101348, &data_02101244, 0, 0x30);
    }
    strncpy(dst, src, n);
    {
        char *end = dst + n;
        end[-1] = 0;
    }
}
