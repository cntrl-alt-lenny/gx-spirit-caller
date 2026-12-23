typedef struct {
    char pad[0xd9c];
    int state;
} Ctx;

extern int data_ov002_022cd664[];
extern char data_ov002_022cf09c[];
extern Ctx data_ov002_022d008c;

extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int a, int b, int c, int d);

int func_ov002_0226ce60(int idx)
{
    int other;

    if (data_ov002_022cd664[idx] == 1) {
        return 1;
    }
    other = 1 - idx;
    if (*(int *)(data_ov002_022cf09c + (other & 1) * 0x868) == 0) {
        return 1;
    }
    switch (data_ov002_022d008c.state) {
    case 0:
        func_ov002_021ae320(idx, 0xf9);
        data_ov002_022d008c.state++;
        return 0;
    case 1:
        func_ov002_021af8f0(other, 2, -1, 0xd);
        data_ov002_022d008c.state++;
        return 0;
    }
    return 1;
}
