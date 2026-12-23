/* func_ov002_022599ac: family d1b39ebf — stash two args into a global
 * block, kick a helper with (1, 1, 0), return 1.
 */

extern char data_ov002_022d008c[];
extern void func_ov002_02271988(int a, int b, int c);

int func_ov002_022599ac(int a, int b, int c) {
    *(int *)(data_ov002_022d008c + 0xd70) = a;
    *(int *)(data_ov002_022d008c + 0xd60) = c;
    func_ov002_02271988(1, 1, 0);
    return 1;
}
