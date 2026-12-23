#include "../game/ov004_core.h"

extern char *func_ov004_021c9c80(int a, int b);
extern int func_ov004_021d86ac(void *ctx, char *value, int flags);
extern void *func_02032638(void);
extern void func_02033250(void *obj, const unsigned short *src);
extern int func_020332c4(void *self, int flag);
extern int func_020332f4(void *p);
extern int func_02033304(void *p);
extern int func_ov004_021db660(unsigned char *src, unsigned short *dst);
extern int func_ov004_021db780(unsigned char *src, unsigned short *dst);
extern int data_ov004_02291388[];
extern unsigned char data_021058a9[];

struct Lang02104f4c {
    char pad[0xa3c];
    unsigned char lang : 3;
};
extern struct Lang02104f4c data_02104e6c;

void func_ov004_021d45c4(Ov004State *p) {
    int flag;
    unsigned short name[22];
    if (p->entered != 0) {
        p->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d86ac(data_ov004_02291388, func_ov004_021c9c80(0, 20), 0);
        if (data_02104e6c.lang == 0) {
            func_ov004_021db660(data_021058a9, name);
        } else {
            func_ov004_021db780(data_021058a9, name);
        }
        func_02033250(func_02032638(), name);
        if (func_020332c4(func_02032638(), 1) < 0) {
            p->state = 39;
            p->entered = 1;
            p->step = 0;
        }
    }
    if (func_020332f4(func_02032638()) != 0) {
        if (func_02033304(func_02032638()) < 0) {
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
