#include "game/ov004_core.h"

extern char *func_ov004_021c9d60(int a, int b);
extern int func_ov004_021d8798(void *ctx, char *value, int flags);
extern void *func_0203268c(void);
extern void func_020332a4(void *obj, const unsigned short *src);
extern int func_02033318(void *self, int flag);
extern int func_02033344(void *p);
extern int func_02033354(void *p);
extern int func_ov004_021db874(unsigned char *src, unsigned short *dst);
extern int func_ov004_021db994(unsigned char *src, unsigned short *dst);
extern int data_ov004_022915e8[];
extern unsigned char data_02105989[];

struct Lang02104f4c {
    char pad[0xa3c];
    unsigned char lang : 3;
};
extern struct Lang02104f4c data_02104f4c;

void func_ov004_021d46a4(Ov004State *p) {
    int flag;
    unsigned short name[22];
    if (p->entered != 0) {
        p->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d8798(data_ov004_022915e8, func_ov004_021c9d60(0, 20), 0);
        if (data_02104f4c.lang == 0) {
            func_ov004_021db874(data_02105989, name);
        } else {
            func_ov004_021db994(data_02105989, name);
        }
        func_020332a4(func_0203268c(), name);
        if (func_02033318(func_0203268c(), 1) < 0) {
            p->state = 39;
            p->entered = 1;
            p->step = 0;
        }
    }
    if (func_02033344(func_0203268c()) != 0) {
        if (func_02033354(func_0203268c()) < 0) {
            p->state = 39;
            p->entered = 1;
            p->step = 0;
            return;
        }
        p->state = 15;
        p->entered = 1;
        p->step = 0;
    }
}
