/* func_ov002_022a50bc: zero-out leaf — *(int *)(data + 4) = 0. */

extern char data_ov002_022d1a18[];

void func_ov002_022a50bc(void) {
    *(int *)(data_ov002_022d1a18 + 0x4) = 0;
}
