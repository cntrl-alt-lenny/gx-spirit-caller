extern void func_02094ba0(int cmd, int a, int b, int c, int d);
extern void func_02095b04(int index);

void func_02094f3c(int a, int b, unsigned int mask, int d) {
    int i;
    unsigned int bits = mask;
    for (i = 0; i < 8 && bits != 0; i++, bits >>= 1) {
        if (bits & 1) {
            func_02095b04(i);
        }
    }
    func_02094ba0(13, a, b, mask, d);
}
