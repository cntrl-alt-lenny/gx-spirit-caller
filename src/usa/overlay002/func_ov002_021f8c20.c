typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 pad0;
    u16 bit : 1;
} Arg;

extern struct { char pad[0x5b4]; int state; } data_ov002_022ce1a8;
extern int data_ov002_022cd664[];
extern struct { char pad[0xd70]; int a; int pad2; int b; } data_ov002_022d008c;

extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021d7b50(int a, int b);
extern int func_ov002_022106c4(int a, int b, int c);
extern void func_ov002_02259204(void *fn);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AiPickTarget(int a, int b, void *fn);

int func_ov002_021f8c20(Arg *arg)
{
    switch (data_ov002_022ce1a8.state) {
    case 0: {
        func_ov002_021ae320(arg->bit, 0x3a);
        if (data_ov002_022cd664[arg->bit] == 1) {
            Ov002_AiPickTarget(arg->bit, 2, func_ov002_022106c4);
        } else {
            func_ov002_02259204(func_ov002_022106c4);
        }
        data_ov002_022ce1a8.state++;
        return 0;
    }
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            func_ov002_021d7b50(data_ov002_022d008c.a, data_ov002_022d008c.b);
            return 1;
        }
        data_ov002_022ce1a8.state--;
        return 0;
    default:
        return 0;
    }
}
