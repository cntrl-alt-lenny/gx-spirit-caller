typedef unsigned int u32;
typedef unsigned short u16;
struct Mtx22 { int _[4]; };
typedef struct { int state, index, step, timer; } Sequence;
extern int func_020371b8(int, int, int, int);
extern void func_0208b008(int, int, int);
extern void func_0208b014(int, int, int);
extern void func_0208b020(int *, int *, int, int);
extern void func_0208e230(int *, int, int, int, int);
extern void func_0208e2f4(volatile u16 *, int, int);
extern void G2x_SetBGyAffine_(u32, const struct Mtx22 *, int, int, int, int);
extern void func_ov002_022a567c(int *, unsigned int, int);
extern const short data_020bee8c[];
extern char data_ov002_022d0ed4[];
extern char data_ov002_022d0ee4[];
void func_ov002_022a3a74(Sequence *p) {
    struct Mtx22 m;
    int t, left, scale;
    switch (p->step) {
    case 0:
        if (p->timer == 0) func_020371b8(0x8a, -1, 0, 1);
        {
            int index;
            t = p->timer;
            left = 16 - t;
            p->timer++;
            scale = 0x1000 - left * 3072 / 16;
            index = ((u16)((t << 16) / 8) >> 4) * 2;
            func_0208b014((int)&m, data_020bee8c[index], data_020bee8c[index + 1]);
        }
        func_0208b020(m._, m._, scale, scale);
        G2x_SetBGyAffine_((u32)data_ov002_022d0ed4, &m, 128, 20, 0, -56);
        func_0208e230((int *)0x04000050, 4, 63, t, left);
        {
            u32 bits = (*(volatile u32 *)0x04000000 & 0x1f00)>>8;
            *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((bits|4)<<8);
        }
        if (p->timer > 16) { p->step++; p->timer=0; }
        break;
    case 1:
        t = p->timer++;
        func_0208e2f4((volatile u16 *)0x04000050, 4, 16-(t%8)*2);
        if (p->timer >= 16) { p->step++; p->timer=0; }
        break;
    case 2:
        t = ++p->timer;
        left = 16-t;
        scale = 0x1000 - left * 3072 / 16;
        func_0208b008((int)&m, scale, scale);
        G2x_SetBGyAffine_((u32)data_ov002_022d0ee4, &m, 128, 20, 0, -96);
        func_0208e230((int *)0x04000050, 8, 63, t, left);
        {
            u32 bits = (*(volatile u32 *)0x04000000 & 0x1f00)>>8;
            *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((bits|8)<<8);
        }
        if (p->timer >= 16) { p->step++; p->timer=0; }
        break;
    case 3:
        t = p->timer++;
        func_0208e2f4((volatile u16 *)0x04000050, 8, 16-(t%8)*2);
        if (p->timer >= 16) { p->step++; p->timer=0; }
        break;
    case 4:
        if (++p->timer >= 32) { p->step++; p->timer=0; }
        break;
    case 5:
        t = ++p->timer;
        scale = (t<<8)/16;
        func_0208b008((int)&m, 0x1000, 0x1000);
        G2x_SetBGyAffine_((u32)data_ov002_022d0ed4, &m, 128, 20, scale, -56);
        G2x_SetBGyAffine_((u32)data_ov002_022d0ee4, &m, 128, 20, -scale, -96);
        if (p->timer >= 16) { p->step++; p->timer=0; }
        break;
    case 6:
        func_ov002_022a567c(&p->state, 2, 0);
        break;
    }
}
