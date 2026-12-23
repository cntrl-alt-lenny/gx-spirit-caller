/* func_ov002_02285874: copy the two 0x64-byte cf19c/cfa04 tables into the
 * two halves of `backup` via 0229cc60. */
extern void func_ov002_0229cc60(void *dst, void *src, int n);
extern char data_ov002_022cf0bc[];
extern char data_ov002_022cf924[];

void func_ov002_02285874(void *backup, int unused1) {
    func_ov002_0229cc60(backup, data_ov002_022cf0bc, 0x64);
    func_ov002_0229cc60((char *)backup + 0x64, data_ov002_022cf924, 0x64);
}
