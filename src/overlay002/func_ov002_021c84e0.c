/* func_ov002_021c84e0: thunk — tail-call func_ov002_021c84f0 with r2=0x0.
 *
 *     ldr ip, =
 *     mov r2, #0x0
 *     bx  ip
 */

extern int func_ov002_021c84f0(int player, int slot, int mode);

int func_ov002_021c84e0(int player, int slot) {
    return func_ov002_021c84f0(player, slot, 0);
}
