/* func_ov004_021d9c90: tear down record A handles (021c9eb4), clear b500.220;
 * when armed (unk48==1), stop the active stream (02033814 if 020347f4) and run
 * the 02033868 settle. */
#include "../game/ov004_core.h"

extern void func_ov004_021c9eb4(void *rec);
extern int func_020347f4(void);
extern void *func_02032638(void);
extern void func_02033814(void *ctx);
extern void func_02033868(void *ctx);

void func_ov004_021d9c90(void) {
    Ov004Scene *state = &data_ov004_0220b2a0;
    func_ov004_021c9eb4(&data_ov004_0220b2a0.sprites);
    state->unk220 = 0;
    if (state->nextScreen != 1) return;
    if (func_020347f4() != 0) func_02033814(func_02032638());
    func_02033868(func_02032638());
}
