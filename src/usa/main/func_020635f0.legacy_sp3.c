#include <runtime/string.h>

typedef struct Self020619b8 Self020619b8;
typedef void (*Cb020619b8)(Self020619b8 *, int);
struct Self020619b8 {
    unsigned char pad[0x34];
    Cb020619b8 f34;
};
extern int Gs_GetMilliseconds(void);
extern int func_02061944(Self020619b8 *self, int arg1);
extern unsigned char data_02101454[];
extern void *__memcpy(void *dest, const void *src, unsigned long size);

int func_020635f0(Self020619b8 *self, unsigned char *p, int len) {
    int value;
    if (self->f34 == 0) return 1;
    if (len != 8) return 1;
    if (memcmp(p, data_02101454, 4) != 0) return 1;
    __memcpy(&value, p + 4, 4);
    return func_02061944(self, Gs_GetMilliseconds() - value) != 0;
}

