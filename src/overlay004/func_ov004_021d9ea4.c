/* func_ov004_021d9ea4: tear down record A handles (021c9f94), clear b500.220;
 * when armed (unk48==1), stop the active stream (02033864 if 02034844) and run
 * the 020338b8 settle. */
extern void func_ov004_021c9f94(void *rec);
extern int func_02034844(void);
extern void *func_0203268c(void);
extern void func_02033864(void *ctx);
extern void func_020338b8(void *ctx);
typedef struct { char pad0[0x48]; int armed; char pad4c[0x1d4]; int unk220; char pad224[0x5d6c]; char cursor[0x38]; } State;
extern State data_ov004_0220b500;

void func_ov004_021d9ea4(void) {
    State *state = &data_ov004_0220b500;
    func_ov004_021c9f94(data_ov004_0220b500.cursor);
    state->unk220 = 0;
    if (state->armed != 1) return;
    if (func_02034844() != 0) func_02033864(func_0203268c());
    func_020338b8(func_0203268c());
}
