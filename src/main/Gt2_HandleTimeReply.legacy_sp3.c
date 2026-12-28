#include <runtime/string.h>

typedef struct Self020619b8 Self020619b8;
typedef void (*Cb020619b8)(Self020619b8 *, int);
struct Self020619b8 {
    unsigned char pad[0x34];
    Cb020619b8 f34;
};
extern int Gs_GetMilliseconds(void);
extern int Gt2_NotifyPingTime(Self020619b8 *self, int arg1);
extern unsigned char gGt2TimeMessageTag[];
extern void *__memcpy(void *dest, const void *src, unsigned long size);

int Gt2_HandleTimeReply(Self020619b8 *self, unsigned char *p, int len) {
    int value;
    if (self->f34 == 0) return 1;
    if (len != 8) return 1;
    if (memcmp(p, gGt2TimeMessageTag, 4) != 0) return 1;
    __memcpy(&value, p + 4, 4);
    return Gt2_NotifyPingTime(self, Gs_GetMilliseconds() - value) != 0;
}

