/* func_ov002_021bb82c: thunk — tail-call func_ov002_021bb718 with r2=~0x0.
 *
 *     ldr ip, =
 *     mvn r2, #0x0
 *     bx  ip
 */

extern int func_ov002_021bb718(int player, int id, int exclude);

int func_ov002_021bb82c(int player, int id) {
    return func_ov002_021bb718(player, id, -1);
}
