/* func_ov002_021bb90c: thunk — tail-call func_ov002_021bb7f8 with r2=~0x0.
 *
 *     ldr ip, =
 *     mvn r2, #0x0
 *     bx  ip
 */

extern int func_ov002_021bb7f8(int player, int id, int exclude);

int func_ov002_021bb90c(int player, int id) {
    return func_ov002_021bb7f8(player, id, -1);
}
