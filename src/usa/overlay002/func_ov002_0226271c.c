struct DuelState {
    char pad[0xd2c];
    unsigned int step;
    int sub;
    char pad2[0x68];
    int state;
};
struct EventState {
    int player;
    char pad[0x10];
    int active;
    int pad2;
    int value;
};
extern struct DuelState data_ov002_022d008c;
extern struct EventState data_ov002_022cd314;
extern void func_ov002_021e2be4(int bit, int val);
extern void func_ov002_021e2c30(int arg0, int arg1, int arg2);
extern void func_ov002_021d46ac(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern int func_ov002_022626c4(int a);

int func_ov002_0226271c(int a, int b)
{
    switch (data_ov002_022d008c.state) {
    case 0:
        data_ov002_022d008c.step = 6;
        data_ov002_022d008c.sub = 1;
        func_ov002_021e2be4(0, 1);
        func_ov002_021e2c30(a, 0x13, 1);
        if (b != 0) {
            func_ov002_021d46ac((unsigned short)((data_ov002_022cd314.player != 0 ? 0x8000 : 0) | 0x1b), (unsigned short)data_ov002_022cd314.value, 1, 0);
        }
        data_ov002_022cd314.active = 1;
        data_ov002_022d008c.state++;
        break;
    case 1:
        func_ov002_022626c4(a);
        return data_ov002_022d008c.step >= 9;
    }
    return 0;
}
