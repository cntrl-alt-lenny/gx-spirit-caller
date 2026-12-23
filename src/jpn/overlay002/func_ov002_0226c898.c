typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
extern struct { char pad[0xd70]; int player, kind, extra; char gap[0x20]; int state; } data_ov002_022d008c;
extern struct { char pad[0xa2]; u16 request; char gap[0xc]; u16 packed, result; } data_ov002_022d0d8c;
extern int data_ov002_022cd314[];
extern int data_ov002_022cd664[];
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021c9570(int player, int kind, int extra);
extern void func_ov002_02259204(int arg0);
extern int func_ov002_0225930c(void);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern void func_ov002_022903f0(int a, int b, int c);
extern int func_ov002_0226c494(int arg0, int arg1, int arg2);
extern int func_ov002_0226c504(u32 a, int b, int c);
extern int func_ov002_0226c5b8(int arg0, int arg1, int arg2);
extern int func_ov002_0226c618(u32 a, int b, int c);
extern int func_ov002_0226c6dc(u32 a, int b, int c);
extern int func_ov002_0226c794(int player, int a1, int a2);
extern int func_ov002_0226c840(int a, int b, int c);
int func_ov002_0226c898(int a, int b, int c)
{
    int x, y, kind, extra;
    switch (data_ov002_022d008c.state) {
    case 0:
        switch (b) {
        case 0x12dc:
            func_ov002_021ae320(a, 0x12);
            c = (int)func_ov002_0226c494;
            break;
        case 0x139c:
            data_ov002_022cd314[0] = 1 - a;
            data_ov002_022cd314[7] = data_ov002_022d0d8c.request;
            func_ov002_0229acd0(11, data_ov002_022d0d8c.request, a, -1);
            func_ov002_0229acd0(10, 0, 0, 0);
            func_ov002_021ae320(a, 0xde);
            c = (int)func_ov002_0226c840;
            break;
        case 0x142a:
        case 0x18b5:
            func_ov002_021ae320(a, 0x95);
            c = (int)func_ov002_0226c504;
            break;
        case 0x1516:
            c = (int)func_ov002_0226c6dc;
            break;
        case 0x151a:
            func_ov002_021ae320(a, 0x4d);
            c = (int)func_ov002_0226c5b8;
            break;
        case 0x1544:
        case 0x15f3:
            func_ov002_021ae320(a, 0x7b);
            c = (int)func_ov002_0226c5b8;
            break;
        case 0x16df:
            c = (int)func_ov002_0226c794;
            break;
        case 0x198e:
            func_ov002_021ae320(a, 0x7c);
            c = (int)func_ov002_0226c618;
            break;
        }
        if (data_ov002_022cd664[a] == 1)
            func_ov002_022903f0(a, b, c);
        else
            func_ov002_02259204(c);
        data_ov002_022d008c.state++;
        return 0;
    case 1:
        if (func_ov002_0225930c() != 0) {
            kind = data_ov002_022d008c.kind;
            extra = data_ov002_022d008c.extra;
            x = data_ov002_022d008c.player;
            y = kind + extra;
            data_ov002_022d0d8c.packed = (u8)x | ((u8)y << 8);
            data_ov002_022d0d8c.result = func_ov002_021c9570(x, kind, extra);
            data_ov002_022d008c.state++;
            return 0;
        } else {
            data_ov002_022d008c.state--;
        }
        return 0;
    default:
        return 1;
    }
}



