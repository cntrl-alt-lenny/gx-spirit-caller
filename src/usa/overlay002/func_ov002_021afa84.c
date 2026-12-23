/* func_ov002_021afa84: write u32 at data_ov002_022cdb98+0x8. */

extern char data_ov002_022cdb98[];

void func_ov002_021afa84(void *p) {
    *(void **)(data_ov002_022cdb98 + 0x8) = p;
}
