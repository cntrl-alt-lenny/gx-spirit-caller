/* func_ov002_021bbc24: thunk — tail-call func_ov002_021bbb88 with r2=~0x0.
 *
 *     ldr ip, =
 *     mvn r2, #0x0
 *     bx  ip
 */

extern int func_ov002_021bbb88(int player, int attr, int exclude);

int func_ov002_021bbc24(int player, int attr) {
    return func_ov002_021bbb88(player, attr, -1);
}
