typedef unsigned short u16;

typedef struct {
    u16 a;
    u16 b;
    char pad[0x808];
    int c;
    int d;
} Data;

extern Data data_ov002_022ce870;
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
extern void func_ov002_021b0a74(int a, int b);

void func_ov002_021d17a0(void)
{
    int flag = (data_ov002_022ce870.a & 0x8000) != 0;
    int d = data_ov002_022ce870.d;
    u16 v = data_ov002_022ce870.b;
    if (d == 0) {
        func_ov002_0229acd0(0x39, flag, v, 0);
        data_ov002_022ce870.d++;
        return;
    }
    if (Ov002_IsScreenCommandBusy(0x39) != 0) {
        return;
    }
    if (v != 0) {
        func_ov002_021b0a74(0x3e, 1);
    }
    data_ov002_022ce870.c = 0;
}
