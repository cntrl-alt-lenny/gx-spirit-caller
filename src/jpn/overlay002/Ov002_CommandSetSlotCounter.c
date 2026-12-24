extern unsigned char data_ov002_022ce870[];
extern unsigned char data_ov002_022cf0c8[];
extern int func_ov002_0229acd0(int a, int b, int c, int d);
void Ov002_CommandSetSlotCounter(void) {
    int f = (*(unsigned short *)data_ov002_022ce870 & 0x8000) ? 1 : 0;
    int t = *(unsigned short *)(data_ov002_022ce870 + 2);
    int v = *(unsigned short *)(data_ov002_022ce870 + 4);
    int u = *(unsigned short *)(data_ov002_022ce870 + 6);
    int a = (unsigned char)t;
    int b = (unsigned char)(t >> 8);
    unsigned int value = v | (u << 16);
    if (b) {
        *(unsigned int *)(data_ov002_022cf0c8 + (f & 1) * 0x868 + a * 0x14) += value;
    } else {
        *(unsigned int *)(data_ov002_022cf0c8 + (f & 1) * 0x868 + a * 0x14) = value;
    }
    func_ov002_0229acd0(0x24, 0, 0, 0);
    *(int *)(data_ov002_022ce870 + 0x80c) = 0;
}
