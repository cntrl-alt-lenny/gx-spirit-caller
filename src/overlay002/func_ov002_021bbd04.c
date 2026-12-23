/* func_ov002_021bbd04: thunk — tail-call func_ov002_021bbc68 with r2=~0x0.
 *
 *     ldr ip, =
 *     mvn r2, #0x0
 *     bx  ip
 */

extern int func_ov002_021bbc68(int player, int attr, int exclude);

int func_ov002_021bbd04(int player, int attr) {
    return func_ov002_021bbc68(player, attr, -1);
}
