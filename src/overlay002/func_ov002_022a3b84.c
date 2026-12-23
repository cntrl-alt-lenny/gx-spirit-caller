typedef unsigned int u32;
typedef unsigned short u16;
struct Mtx22 { int _[4]; };
extern int func_02037208(int, int, int, int);
extern void func_0208b0f0(int, int, int);
extern void func_0208b0fc(int, int, int);
extern void func_0208b108(int *, int *, int, int);
extern void func_0208e318(int *, int, int, int, int);
extern void func_0208e2f4(u16 *, int, int);
extern void G2x_SetBGyAffine_(u32, const struct Mtx22 *, int, int, int, int);
extern void func_ov002_022a57b8(int *, unsigned int, int);
extern const short data_020bef80[];
extern char data_ov002_022d0fb4[];
extern char data_ov002_022d0fc4[];
void func_ov002_022a3b84(int *p) {
    struct Mtx22 m;
    int t, left, scale;
    switch (p[2]) {
    case 0:
        if (p[3] == 0) func_02037208(0x8a, -1, 0, 1);
        {
            int index;
            t = p[3];
            left = 16 - t;
            p[3]++;
            scale = 0x1000 - left * 3072 / 16;
            index = ((u16)((t << 16) / 8) >> 4) * 2;
            func_0208b0fc((int)&m, data_020bef80[index], data_020bef80[index + 1]);
        }
        func_0208b108(m._, m._, scale, scale);
        G2x_SetBGyAffine_((u32)data_ov002_022d0fb4, &m, 128, 20, 0, -56);
        func_0208e318((int *)0x04000050, 4, 63, t, left);
        {
            u32 bits = (*(volatile u32 *)0x04000000 & 0x1f00)>>8;
            *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((bits|4)<<8);
        }
        if (p[3] > 16) { p[2]++; p[3]=0; }
        break;
    case 1:
        t = p[3]++;
        func_0208e2f4((volatile u16 *)0x04000050, 4, 16-(t%8)*2);
        if (p[3] >= 16) { p[2]++; p[3]=0; }
        break;
    case 2:
        t = ++p[3];
        left = 16-t;
        scale = 0x1000 - ((left*3)<<10)/16;
        func_0208b0f0((int)&m, scale, scale);
        G2x_SetBGyAffine_((u32)data_ov002_022d0fc4, &m, 128, 20, 0, -96);
        func_0208e318((int *)0x04000050, 8, 63, t, left);
        {
            u32 bits = (*(volatile u32 *)0x04000000 & 0x1f00)>>8;
            *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((bits|8)<<8);
        }
        if (p[3] >= 16) { p[2]++; p[3]=0; }
        break;
    case 3:
        t = p[3]++;
        func_0208e2f4((volatile u16 *)0x04000050, 8, 16-(t%8)*2);
        if (p[3] >= 16) { p[2]++; p[3]=0; }
        break;
    case 4:
        if (++p[3] >= 32) { p[2]++; p[3]=0; }
        break;
    case 5:
        t = ++p[3];
        scale = (t<<8)/16;
        func_0208b0f0((int)&m, 0x1000, 0x1000);
        G2x_SetBGyAffine_((u32)data_ov002_022d0fb4, &m, 128, 20, scale, -56);
        G2x_SetBGyAffine_((u32)data_ov002_022d0fc4, &m, 128, 20, -scale, -96);
        if (p[3] >= 16) { p[2]++; p[3]=0; }
        break;
    case 6:
        func_ov002_022a57b8(p, 2, 0);
        break;
    }
}
