#include "../game/ov004_core.h"

extern void *func_02032638(void);
extern void func_02033250(void *o, const unsigned short *src);
extern int func_020332c4(void *self, int flag);
extern int func_020332f4(void *p);
extern int func_02033304(void *p);
extern char *func_ov004_021c9c80(int a, int b);
extern int func_ov004_021d86ac(void *ctx, char *value, int flags);
extern int func_ov004_021db660(unsigned char *src, unsigned short *dst);
extern int func_ov004_021db780(unsigned char *src, unsigned short *dst);
typedef struct {
    char pad[0xa3c];
    unsigned char lang:3;
    unsigned char rest:5;
} Settings;
extern Settings data_02104e6c;
extern int data_ov004_02291388[];
extern unsigned char data_021058a9[];

static inline int take_flag(Ov004State *self) {
    if (self->entered != 0) {
        self->entered = 0;
        return 1;
    }
    return 0;
}

int func_ov004_021d44a4(Ov004State *self) {
    unsigned short name[0x16];

    if (take_flag(self)) {
        func_ov004_021d86ac(data_ov004_02291388, func_ov004_021c9c80(0, 0x14), 0);
        if (data_02104e6c.lang == 0) {
            func_ov004_021db660(data_021058a9, name);
        } else {
            func_ov004_021db780(data_021058a9, name);
        }
        func_02033250(func_02032638(), name);
        if (func_020332c4(func_02032638(), 1) < 0) {
            self->state = 0x27;
            self->entered = 1;
            self->step = 0;
            return 0;
        }
    }
    {
        int r = func_020332f4(func_02032638());
        if (r == 0) return r;
    }
    if (func_02033304(func_02032638()) < 0) {
        self->state = 0x27;
        self->entered = 1;
        self->step = 0;
        return 0;
    }
    self->state = 0xf;
    self->entered = 1;
    self->step = 0;
    return 0;
}
