typedef unsigned short u16;

typedef struct {
    u16 flags;
    u16 a;
    u16 b;
    char pad[0x806];
    int f80c;
    int f810;
} State;

extern State data_ov002_022ce870;
extern int func_ov002_0229acd0(int cmd, int a, int b, int c);
extern int Ov002_IsScreenCommandBusy(int arg);

void func_ov002_021d15a8(void)
{
    int flag = (data_ov002_022ce870.flags & 0x8000) ? 1 : 0;
    int cnt = data_ov002_022ce870.f810;
    u16 a = data_ov002_022ce870.a;
    u16 b = data_ov002_022ce870.b;

    if (cnt == 0) {
        func_ov002_0229acd0(0x2f, flag, a, b);
        data_ov002_022ce870.f810++;
    } else {
        if (Ov002_IsScreenCommandBusy(0x2f) == 0) {
            data_ov002_022ce870.f80c = 0;
        }
    }
}
