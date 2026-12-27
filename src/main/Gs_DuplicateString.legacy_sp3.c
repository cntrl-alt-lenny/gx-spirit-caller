#include <runtime/string.h>

extern int func_020aaddc(const char *);
extern void *GsMem_Alloc(int size);

char *Gs_DuplicateString(void *self) {
    char *result;

    if (self == 0) return 0;

    result = GsMem_Alloc(func_020aaddc(self) + 1);
    if (result != 0) {
        strcpy(result, self);
    }
    return result;
}
