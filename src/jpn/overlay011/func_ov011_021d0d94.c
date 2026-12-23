extern char data_ov011_021d4580[];

void func_ov011_021d0d94(int idx, unsigned int val) {
    unsigned int *p = (unsigned int *)(data_ov011_021d4580 + idx * 0x28 + 0x8);
    *p = (*p & 0xf807ffffu) | ((val << 24) >> 5);
}
