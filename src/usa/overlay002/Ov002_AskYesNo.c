/* Ov002_AskYesNo: tail-call into func_ov002_0229acd0 with
 * 3 fixed constants + arg.
 */

extern int func_ov002_0229acd0(int a, int b, int c, int d);

int Ov002_AskYesNo(int x) {
    return func_ov002_0229acd0(0x31, 1, x, 0);
}
