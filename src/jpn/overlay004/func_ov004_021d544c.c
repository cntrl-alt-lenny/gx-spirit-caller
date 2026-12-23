/* func_ov004_021d544c: if self->f38, clear it, play a sfx and maybe stop
 * a voice track. Then if func_02046a74() < 2, transition self to state
 * 0x27 and return; else if data_ov004_0220b2a0.unk78 == 0, bail; else
 * fire a second transition via func_ov004_021d8be4/func_ov004_021d3978. */
#include "../game/ov004_core.h"
extern int data_ov004_02291388[];
extern char *func_0202c06c(int id);
extern void func_ov004_021d86ac(void *rec, char *b, int c);
extern int func_02046a58(void);
extern void func_ov004_021d61cc(int a);
extern int func_02046a74(void);
extern void func_ov004_021d8be4(void *rec);
extern void func_ov004_021d3978(Ov004State *p, int a1, int a2);

void func_ov004_021d544c(Ov004State *self) {
    int flag;
    if (self->entered != 0) {
        self->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        char *r = func_0202c06c(0xde);
        func_ov004_021d86ac(data_ov004_02291388, r, 0);
        if (func_02046a58() != 0) {
            func_ov004_021d61cc(0);
        }
    }
    if (func_02046a74() < 2) {
        self->state = 0x27;
        self->entered = 1;
        self->step = 0;
        return;
    }
    if (data_ov004_0220b2a0.unk78 == 0) return;
    func_ov004_021d8be4(data_ov004_02291388);
    func_ov004_021d3978(self, 0x25, 0x78);
}
