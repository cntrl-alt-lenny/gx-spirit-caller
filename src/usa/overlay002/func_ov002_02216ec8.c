typedef unsigned int u32;
typedef unsigned short u16;

struct Hdr {
    u16 w0;
    u16 b0 : 1;
    u16 rest : 15;
};

extern int data_ov002_022ce1a8[];
extern char data_ov002_022cf08c[];
extern int func_ov002_021ba1b4(int a, int b);
extern int func_ov002_021d8198();
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021e277c(int a);
extern void func_ov002_0226af64(int a);

int func_ov002_02216ec8(struct Hdr *arg)
{
    switch (data_ov002_022ce1a8[0x5a8 / 4]) {
    case 0x80: {
        int idx = func_ov002_021ba1b4(arg->b0, 0x12e5);
        if (idx >= 0) {
            if (func_ov002_021d8198(arg->b0, data_ov002_022cf08c + (arg->b0 & 1) * 0x868 + 0x260 + idx * 4)) {
                return 0x64;
            }
        }
        func_ov002_021ae320(arg->b0, 0x15);
        return 0x6f;
    }
    case 0x6f:
        func_ov002_0226af64(1 - arg->b0);
        return 0x64;
    case 0x64:
        func_ov002_021e277c(arg->b0);
        return 0;
    }
    return 0;
}
