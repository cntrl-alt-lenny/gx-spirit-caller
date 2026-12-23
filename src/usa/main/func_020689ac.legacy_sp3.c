#include <nitro/types.h>

typedef struct {
    char _pad_18[0x18];
    void *field_18;
} Obj02068ab4;
extern int func_02068504(void *p);
extern int func_02068a40(Obj02068ab4 *self, int b, int c);
extern int func_020aae4c(const u8 *a, const u8 *b);
/* The original supplies only r0, fewer arguments than the four-argument thunk. */
extern int func_020acd0c();
extern u8 data_02101c80[];
extern const unsigned short data_020c3660[];

int func_020689ac(Obj02068ab4 *self, const u8 *name, int fallback)
{
    int result;
    int c;
    if (func_020aae4c(name, data_02101c80) == 0) {
        return func_02068504(self);
    }
    result = func_02068a40(self, (int)name, 0);
    if (result == 0 || (c = *(const u8 *)result, !(c < 0 || c >= 0x80 ? 0 : data_020c3660[c] & 8))) {
        return fallback;
    }
    return func_020acd0c(result);
}
