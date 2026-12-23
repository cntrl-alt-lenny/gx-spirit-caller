/* func_ov004_021db860: thunk — tail-call func_ov004_021c9f94(&data).
 *
 *     ldr ip, .L_021db86c    ; func_ov004_021c9f94
 *     ldr r0, .L_021db870    ; data_ov004_02211490
 *     bx  ip
 */

extern int func_ov004_021c9f94(void *p);

extern struct {
    char pad0[0x5f90];
    int cursor;
} data_ov004_0220b500;

int func_ov004_021db860(void) {
    return func_ov004_021c9f94(&data_ov004_0220b500.cursor);
}
