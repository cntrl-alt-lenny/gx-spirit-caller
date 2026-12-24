typedef unsigned short u16;

typedef struct {
    u16 flags;
    u16 f2;
    u16 f4;
    u16 f6;
    char pad[0x804];
    int f80c;
    int f810;
} State;

extern State data_ov002_022ce870;
extern int func_ov002_0229acd0(int cmd, int a, int b, int c);
extern int Ov002_IsScreenCommandBusy(int arg);

void func_ov002_021d1c00(void)
{
    int flag = (data_ov002_022ce870.flags & 0x8000) ? 1 : 0;
    if (data_ov002_022ce870.f810 == 0) {
        func_ov002_0229acd0(0x3e, flag, data_ov002_022ce870.f2,
                            data_ov002_022ce870.f4 | (data_ov002_022ce870.f6 << 16));
        data_ov002_022ce870.f810++;
    }
    if (Ov002_IsScreenCommandBusy(0x3e) == 0) {
        data_ov002_022ce870.f80c = 0;
    }
}
