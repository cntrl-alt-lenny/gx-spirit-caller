/* func_02087ef8: indexed 32-bit store of zero-extended u16. */

extern char data_021a4bec[];

void func_02087ef8(int idx, int v) {
    *(int *)(data_021a4bec + idx * 0x24) = (unsigned short)v;
}
