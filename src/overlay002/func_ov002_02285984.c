/* func_ov002_02285984: copy the two 0x64-byte cf19c/cfa04 tables into the
 * arg0 / arg0+0x64 destinations via 0229cd70. */
extern void func_ov002_0229cd70(void *dst, void *src, int n);
extern char data_ov002_022cf19c[];
extern char data_ov002_022cfa04[];

void func_ov002_02285984(void *backup, int unused1) {
    func_ov002_0229cd70(backup, data_ov002_022cf19c, 0x64);
    func_ov002_0229cd70((char *)backup + 0x64, data_ov002_022cfa04, 0x64);
}
