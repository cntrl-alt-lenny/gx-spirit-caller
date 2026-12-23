#include "../game/ov004_core.h"

extern char data_02104acc[];
extern char data_ov004_02291388[];
extern char *func_0202c06c(int id);
extern void func_ov004_021d86ac(void *rec, char *b, int c);
extern void func_ov004_021d8be4(void *rec);
extern void func_ov004_021ce0dc(int idx);

void func_ov004_021d5238(void *selfv) {
    char *self = selfv;
    int flag;
    if (*(int *)(self + 0x38) != 0) {
        *(int *)(self + 0x38) = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        char *r = func_0202c06c(0x66e);
        func_ov004_021d86ac(data_ov004_02291388, r, 0);
        { Ov004Scene *state = &data_ov004_0220b2a0; int value = state->screen; if (value == 0) state->selectedRow = -1; }
    }
    if (*(unsigned int *)(self + 0x3c) < 0x78) {
        if ((*(unsigned short *)(data_02104acc + 0x54) & 1) == 0) return;
    }
    func_ov004_021d8be4(data_ov004_02291388);
    func_ov004_021ce0dc(0);
    *(int *)(self + 0x30) = 0x18;
    *(int *)(self + 0x38) = 1;
    *(int *)(self + 0x3c) = 0;
}
