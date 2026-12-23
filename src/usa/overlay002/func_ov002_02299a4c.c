extern int data_ov002_022cd444[];
struct DuelState { char pad[0xcec]; int player; char gap[0x3c]; int step; int sub; int flag; };
extern struct DuelState data_ov002_022d008c;
extern int func_ov002_02259e8c(int x);
extern int func_ov002_02259ff8(int x);
extern int func_ov002_02285cc0(void *self, void *arg1);
extern int func_ov002_02297b70(void *thing, int flag);
extern void func_ov002_02244efc(int a, unsigned int b);
extern int func_ov002_022626c4(int a);
extern void func_ov002_021d46ac(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
int func_ov002_02299a4c(void)
{
    int a = data_ov002_022d008c.player;
    switch (data_ov002_022cd444[2]) {
    case 0:
        if (!func_ov002_02259e8c(a)) return 1;
        if (func_ov002_02259ff8(a)) {
            if (!func_ov002_02285cc0((void *)a, 0)) return 1;
        }
        if (func_ov002_02297b70((void *)a, 1)) return 0;
        data_ov002_022d008c.step = 0;
        data_ov002_022d008c.sub = 0;
        data_ov002_022cd444[2]++;
        break;
    case 1:
        func_ov002_02244efc(3, 0);
        data_ov002_022cd444[2]++;
        break;
    case 2:
        if (func_ov002_022626c4(a)) {
            if (data_ov002_022d008c.flag) return 1;
            data_ov002_022cd444[2]++;
        }
        break;
    case 3:
        func_ov002_021d46ac((a ? 0x8000 : 0) | 0x10, 0, 0, 0);
        return 1;
    }
    return 0;
}

