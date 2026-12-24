extern unsigned char data_ov002_022ce870[];
extern unsigned short data_ov002_022d0172[][2];
extern unsigned char data_ov002_022cf0c6[];
extern void func_ov002_021b1fec(int idx, int id, int flag);
extern void func_ov002_021b204c(int idx, int val, int flag);
extern void func_ov002_021b20ac(int idx, int arg1, int arg2, int arg3);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
void Ov002_CommandRemoveSlotEffect(void) {
    int f = (*(unsigned short *)data_ov002_022ce870 & 0x8000) ? 1 : 0;
    int t = *(unsigned short *)(data_ov002_022ce870 + 2);
    int v = *(unsigned short *)(data_ov002_022ce870 + 4);
    int u = *(unsigned short *)(data_ov002_022ce870 + 6);
    int a = (unsigned char)t;
    int b = (unsigned char)(t >> 8);
    int id = v & 0x7fff;
    int c = (unsigned char)u;
    int d = (unsigned char)(u >> 8);
    if (v & 0x8000) {
        func_ov002_021b204c(data_ov002_022d0172[a * 2 + f][0], (unsigned short)id, c);
    } else if (d) {
        func_ov002_021b20ac(*(unsigned short *)(data_ov002_022cf0c6 + (f & 1) * 0x868 + a * 0x14), (unsigned short)id, b, c);
    } else if (b >= 6) {
        func_ov002_021b1fec(*(unsigned short *)(data_ov002_022cf0c6 + (f & 1) * 0x868 + a * 0x14), (unsigned short)id, c);
    } else {
        func_ov002_021b204c(*(unsigned short *)(data_ov002_022cf0c6 + (f & 1) * 0x868 + a * 0x14), (unsigned short)id, c);
    }
    func_ov002_0229acd0(0x24, 0, 0, 0);
    *(int *)(data_ov002_022ce870 + 0x80c) = 0;
}
