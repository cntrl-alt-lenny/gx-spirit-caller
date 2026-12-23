/* func_ov002_021c8860: thunk — tail-call func_ov002_021c8870 with r2=~0x0.
 *
 *     ldr ip, =
 *     mvn r2, #0x0
 *     bx  ip
 */

extern int func_ov002_021c8870(int player, int slot, int exclude);

int func_ov002_021c8860(int player, int slot) {
    return func_ov002_021c8870(player, slot, ~0x0);
}
