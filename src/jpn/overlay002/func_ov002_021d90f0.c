typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u32 id:13; u32 flag:1; u32 rest:8; u32 value:8; u32 tail:2; } Card;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0cc[];
extern char data_ov002_022d008c[];
extern int func_ov002_021b9d20(int arg0, int arg1);
extern int func_ov002_021b9dec(int a, int b);
extern int func_02031084(int x);
extern int func_ov002_021babc8(int a0, int a1, int a2);
extern void func_ov002_021d46ac(u16 a0, u16 a1, u16 a2, u16 a3);
extern int func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
void func_ov002_021d90f0(int a, int b, int c) {
    int v = func_ov002_021b9d20(a,b);
    int limit = func_02031084(func_ov002_021b9dec(a,b));
    if (limit == 0) return;
    if (c > 0) {
        int off = (a & 1) * 0x868;
        int row = b * 0x14;
        if ((*(u32 *)(data_ov002_022cf0cc + off + row) >> 6) & 1) return;
        if (v < limit) {
            func_ov002_021d46ac((u16)((a ? 0x8000 : 0) | 0x3c), (u16)b, (short)c, 0);
        }
        if (func_ov002_021babc8(a,b,0x1817) && v < 5 && v + c >= 5) {
            func_ov002_021d58dc(a,b,0x181a,(u16)(((unsigned char)((*(int *)(data_ov002_022d008c + 0xcec) == a) + 1) << 4) | 2),0);
        }
        if (func_ov002_021babc8(a,b,0x16de) && v < 4 && v + c >= 4) {
            Card *p = (Card *)(data_ov002_022cf08c + off + 0x30 + row);
            u32 sign = ((u32)a << 31) & 0x80000000;
            u16 id = p->id;
            u16 power = p->value * 2 + p->flag;
            sign |= 0x200000;
            sign |= ((u32)b << 16) & 0x1f0000;
            sign |= id;
            func_ov002_021e2fc4(sign, power, 0);
        }
    } else if (v > 0) {
        func_ov002_021d46ac((u16)((a ? 0x8000 : 0) | 0x3c), (u16)b, (short)c, 0);
    }
}



