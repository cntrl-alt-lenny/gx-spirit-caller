/* func_02043c54: invalidate the target buffer, run command 1 through the same
 * callback kickoff and poll loop as func_02043b20, then invalidate again. */
typedef unsigned int u32;
extern void func_020927e4(void *address, u32 size);
extern int func_02096318(int a0, int a1);
extern void func_02096340(int a0, void *a1);
/* NOTE: func_02043cec.legacy_sp3.c currently defines the third parameter as
 * u32. This caller narrows it to 16 bits and only matches with the parameter
 * itself declared unsigned short; an explicit cast swaps r8 and r9. */
extern int func_02043cec(u32 state, u32 a, unsigned short b, u32 c);
/* BIOS thunk's C definition omits the r0 delay argument used by callers. */
extern void WaitByLoop();
extern unsigned short func_02043ae8(int a0, int a1, int a2);

int func_02043c54(u32 a, u32 size, void *address) {
    func_020927e4(address, size);

    while (func_02096318(4, 1) == 0) {
    }

    func_02096340(4, (void *)func_02043ae8);

    for (;;) {
        if (func_02043cec(1, a, size, (u32)address) == 1) {
            break;
        }
        WaitByLoop(0x40000);
    }

    func_020927e4(address, size);
    return 1;
}
