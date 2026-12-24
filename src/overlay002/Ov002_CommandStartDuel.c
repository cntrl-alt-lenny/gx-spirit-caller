typedef unsigned int u32;
typedef int s32;

typedef struct {
    char pad0[0x80c];
    s32 f80c;
    s32 f810;
} State;

extern State data_ov002_022ce950;
extern int func_ov002_0229ade0(s32 a, s32 b, s32 c, s32 d);
extern int Ov002_IsScreenCommandBusy(int arg);

void Ov002_CommandStartDuel(void)
{
    if (data_ov002_022ce950.f810 == 0) {
        func_ov002_0229ade0(1, 0, 0, 0);
        data_ov002_022ce950.f810 += 1;
        return;
    }
    if (Ov002_IsScreenCommandBusy(1) == 0) {
        data_ov002_022ce950.f80c = 0;
    }
}
