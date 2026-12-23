/* func_ov002_021c8400: thunk — tail-call func_ov002_021c8410 with r2=0x0.
 *
 *     ldr ip, =
 *     mov r2, #0x0
 *     bx  ip
 */

extern int func_ov002_021c8410(int player, int slot, int mode);

int func_ov002_021c8400(int player, int slot) {
    return func_ov002_021c8410(player, slot, 0);
}
