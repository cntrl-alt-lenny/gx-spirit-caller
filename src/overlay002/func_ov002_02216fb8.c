typedef unsigned int u32;
typedef unsigned short u16;

struct Hdr {
    u16 w0;
    u16 b0 : 1;
    u16 rest : 15;
};

extern int data_ov002_022ce288[];
extern char data_ov002_022cf16c[];
extern int Ov002_FindInDeckById(int a, int b);
extern int Ov002_AddDeckCardToHand(int a, int b);
extern void func_ov002_021ae400(int a, int b);
extern void Ov002_QueueDeckShuffle(int a);
extern void func_ov002_0226b054(int a);

int func_ov002_02216fb8(struct Hdr *arg)
{
    switch (data_ov002_022ce288[0x5a8 / 4]) {
    case 0x80: {
        int idx = Ov002_FindInDeckById(arg->b0, 0x12e5);
        if (idx >= 0) {
            if (Ov002_AddDeckCardToHand(arg->b0, data_ov002_022cf16c + (arg->b0 & 1) * 0x868 + 0x260 + idx * 4)) {
                return 0x64;
            }
        }
        func_ov002_021ae400(arg->b0, 0x15);
        return 0x6f;
    }
    case 0x6f:
        func_ov002_0226b054(1 - arg->b0);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(arg->b0);
        return 0;
    }
    return 0;
}
