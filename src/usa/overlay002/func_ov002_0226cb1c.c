typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 low:13; u32 flag:1; u32 mid:8; u32 value:8; u32 high:2; } Packed;
extern struct { char pad[0xd9c]; int state; } data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern struct { char pad[0xb0]; u16 result; } data_ov002_022d0d8c;
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern int *func_ov002_021afa94(void);
extern int func_ov002_02280594(int a, int b, int c);
int func_ov002_0226cb1c(int a, int b, int c) {
    Packed *p;
    switch (data_ov002_022d008c.state) {
    case 0:
        if (data_ov002_022cd664[a] == 1) {
            func_ov002_02280594(a, b, c);
            p = (Packed *)func_ov002_021afa94();
            data_ov002_022d0d8c.result = ((Packed *)func_ov002_021afa94())->value * 2 + p->flag;
            return 1;
        }
        switch (b) {
        case 0x133b:
        case 0x1488:
        case 0x1990:
            func_ov002_021ae320(a, 0xf0);
            break;
        case 0x1365:
            func_ov002_021ae320(a, 0xef);
            break;
        default:
            return 1;
        }
        data_ov002_022d008c.state++;
        return 0;
    case 1:
        func_ov002_021af8f0(a, 6, b, c);
        data_ov002_022d008c.state++;
        return 0;
    default:
        p = (Packed *)func_ov002_021afa94();
        data_ov002_022d0d8c.result = ((Packed *)func_ov002_021afa94())->value * 2 + p->flag;
        return 1;
    }
}
