/* func_ov004_021c9cac: setter — *(int *)(data + 0x48) = arg. */

extern char data_ov004_0220b2a0[];

void func_ov004_021c9cac(int x) {
    *(int *)(data_ov004_0220b2a0 + 0x48) = x;
}
