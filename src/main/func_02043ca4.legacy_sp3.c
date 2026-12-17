/* func_02043ca4: invalidate the target buffer, run command 1 through the same
 * callback kickoff and poll loop as func_02043b70, then invalidate again. */
typedef unsigned int u32;
extern void func_020928cc(void *address, u32 size);
extern int func_0209640c(int a0, int a1);
extern void func_02096434(int a0, void *a1);
/* NOTE: func_02043d3c.legacy_sp3.c currently defines the third parameter as
 * u32. This caller narrows it to 16 bits and only matches with the parameter
 * itself declared unsigned short; an explicit cast swaps r8 and r9. */
extern int func_02043d3c(u32 state, u32 a, unsigned short b, u32 c);
/* BIOS thunk's C definition omits the r0 delay argument used by callers. */
extern void WaitByLoop();
extern unsigned short func_02043b38(int a0, int a1, int a2);

int func_02043ca4(u32 a, u32 size, void *address) {
    func_020928cc(address, size);

    while (func_0209640c(4, 1) == 0) {
    }

    func_02096434(4, (void *)func_02043b38);

    for (;;) {
        if (func_02043d3c(1, a, size, (u32)address) == 1) {
            break;
        }
        WaitByLoop(0x40000);
    }

    func_020928cc(address, size);
    return 1;
}
