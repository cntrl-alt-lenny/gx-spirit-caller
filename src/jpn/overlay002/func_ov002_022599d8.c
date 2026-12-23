/* func_ov002_022599d8: family d1b39ebf sibling of 022599ac — identical
 * shape, same global block.
 */

extern char data_ov002_022d008c[];
extern void func_ov002_02271988(int a, int b, int c);

int func_ov002_022599d8(int a, int b, int c) {
    *(int *)(data_ov002_022d008c + 0xd70) = a;
    *(int *)(data_ov002_022d008c + 0xd60) = c;
    func_ov002_02271988(1, 1, 0);
    return 1;
}
