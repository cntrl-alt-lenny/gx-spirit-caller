#include <runtime/string.h>

extern int Runtime_GetStringLength(const char *);
extern void *GsMem_Alloc(int size);

char *Gs_DuplicateString(void *self) {
    char *result;

    if (self == 0) return 0;

    result = GsMem_Alloc(Runtime_GetStringLength(self) + 1);
    if (result != 0) {
        strcpy(result, self);
    }
    return result;
}
