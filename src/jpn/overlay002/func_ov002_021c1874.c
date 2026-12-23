extern char data_ov002_022cf0cc[];
extern char data_ov002_022cf0c4[];
extern int func_ov002_021b9dec(int self, int arg1);
extern int func_02031710();
extern int func_ov002_021bbc24(int player, int attr);

int func_ov002_021c1874(int self, int arg1) {
    int off = (self & 1) * 0x868;
    unsigned int a = *(unsigned int *)(data_ov002_022cf0cc + off + arg1 * 20);
    unsigned int b = *(unsigned short *)(data_ov002_022cf0c4 + off + arg1 * 20);
    if ((b & ~((a >> 6) & 1)) & ~(((a >> 1) | (a >> 2)) & 1)) {
        int r = func_ov002_021b9dec(self, arg1);
        if (func_02031710() != 0) {
            return 1;
        }
        if (r == 0x17e4 || r == 0x1826 || r == 0x1860) {
            if (func_ov002_021bbc24(self, 3) != 0 || func_ov002_021bbc24(1 - self, 3) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
