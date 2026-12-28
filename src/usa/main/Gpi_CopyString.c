/* The capacity includes the final zero, even if the source fills the buffer. */
#include <runtime/string.h>

extern char gGpiUtilityFileName;
extern char gGpiAssertDestNotNull;
extern char gGpiAssertSrcNotNull;
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);

void Gpi_CopyString(char *dst, char *src, int capacity) {
    if (dst == 0) {
        Assert_Fail(&gGpiAssertDestNotNull, &gGpiUtilityFileName, 0, 0x2f);
    }
    if (src == 0) {
        Assert_Fail(&gGpiAssertSrcNotNull, &gGpiUtilityFileName, 0, 0x30);
    }
    strncpy(dst, src, capacity);
    {
        char *end = dst + capacity;
        end[-1] = 0;
    }
}
