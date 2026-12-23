/* func_ov002_021bbc58: thunk — tail-call func_ov002_021bbbc0 with r2=~0x0.
 *
 *     ldr ip, =
 *     mvn r2, #0x0
 *     bx  ip
 */

extern int func_ov002_021bbbc0(int player, int attr, int exclude);

int func_ov002_021bbc58(int player, int attr) {
    return func_ov002_021bbbc0(player, attr, -1);
}
