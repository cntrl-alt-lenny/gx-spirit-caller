#include "../game/ov004_core.h"

typedef struct { int state, hover, choice, height, y, timer, mode; } Dialog;
extern Dialog data_ov004_02291388;
extern void func_02005c84(int which);
extern void func_02005e04(int which);
extern void func_0208c79c(unsigned short *a0, int a1);
extern void func_ov004_021ca0b8(void);
extern void func_ov004_021ce10c(void);
extern int func_ov004_021d6648(void);
extern void func_ov004_021d7824(void);
extern int func_ov004_021d82c4(void);
extern void func_ov004_021d851c(void);
extern int func_ov004_021d8c6c(Dialog *p);
extern void func_ov004_021d9000(Dialog *p);
extern void func_ov004_021d9204(void);
extern int func_ov004_021d9b44(void);
extern void func_ov004_021d9c90(void);
extern void func_ov004_021da158(void);
extern int func_ov004_021db56c(void);
extern int func_ov004_021db64c(void);
int func_ov004_021d6924(void) {
    Ov004Scene *b = &data_ov004_0220b2a0;
    if (b->nextScreen != b->screen) {
        if (b->fade < 16) b->fade++;
    } else {
        if (b->fade != 0) b->fade--;
    }
    switch (b->screen) {
    case 1: func_ov004_021d82c4(); break;
    case 0: func_ov004_021db56c(); break;
    case 2: func_ov004_021d9b44(); break;
    }
    func_ov004_021d6648();
    func_ov004_021d8c6c(&data_ov004_02291388);
    func_ov004_021d9000(&data_ov004_02291388);
    func_ov004_021ca0b8();
    func_ov004_021ce10c();
    b->frame++;
    func_02005e04(1);
    func_02005e04(2);
    func_02005c84(1);
    func_02005c84(2);
    func_0208c79c((unsigned short *)0x0400006c, -b->fade);
    func_0208c79c((unsigned short *)0x0400106c, -b->fade);
    if (b->fade == 16) {
        switch (b->screen) {
        case 1: func_ov004_021d851c(); break;
        case 0: func_ov004_021db64c(); break;
        case 2: func_ov004_021d9c90(); break;
        }
        b->lastScreen = b->screen;
        b->screen = b->nextScreen;
        switch (b->screen) {
        case 1: func_ov004_021d7824(); break;
        case 0: func_ov004_021da158(); break;
        case 2: func_ov004_021d9204(); break;
        default: return 1;
        }
    }
    return 0;
}
