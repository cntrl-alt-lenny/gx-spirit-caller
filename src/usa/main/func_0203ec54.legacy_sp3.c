/* func_0203ec54: hand the two DNS servers of the selected connection entry (0xc8 and 0xcc) to
 * func_0206ea1c, which sets them. Not if the entry's own IP address, at 0xc0, starts with a byte
 * other than zero, or if the first server is all zero. The entries are 0x100 bytes apart. */
extern unsigned int func_0203c7c4(unsigned int x);
extern unsigned int func_0203ed30(const unsigned char *p);
extern int func_0206ea1c(unsigned int *first, unsigned int *second);

void func_0203ec54(unsigned char *p) {
    unsigned int first, second;
    unsigned int side = p[0xd0d];
    int sum;

    if (side < 6) {
        p += func_0203c7c4(side) << 8;
    } else {
        return;
    }
    sum = p[0xc8] + p[0xc9];
    sum = p[0xca] + sum + p[0xcb];
    if (p[0xc0] != 0) return;
    if (sum == 0) return;
    first = func_0203ed30(p + 0xc8);
    second = func_0203ed30(p + 0xcc);
    func_0206ea1c(&first, &second);
}
