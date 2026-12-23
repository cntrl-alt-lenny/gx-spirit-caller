/* func_02000e34: clear three global fields (different bases), then tail-call
 * func_020057dc with func_02001540 as its argument.
 *
 *   str ip,[data_02104f4c,#0xa38]   ; r3 base
 *   str ip,[data_02102c60,#0]       ; r2 base
 *   str ip,[data_021040ac,#0xb64]   ; r1 base
 *   bl  func_020057dc               ; r0 = func_02001540
 */
extern char data_02102c60[];
extern char data_021040ac[];
extern char data_02104f4c[];
extern void func_02001540(void);
extern void func_020057dc(void *fn);

void func_02000e34(void) {
    *(int *)(data_02104f4c + 0xa38) = 0;
    *(int *)(data_02102c60) = 0;
    *(int *)(data_021040ac + 0xb64) = 0;
    func_020057dc(func_02001540);
}
