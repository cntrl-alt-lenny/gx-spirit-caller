typedef unsigned int u32;
typedef int s32;

typedef struct {
    char pad0[0x80c];
    s32 f80c;
    s32 f810;
} State;

extern State data_ov002_022ce870;
extern void func_ov002_0229acd0(s32 a, s32 b, s32 c, s32 d);
extern int func_ov002_0229c6e8(int arg);

void func_ov002_021d0e68(void)
{
    if (data_ov002_022ce870.f810 == 0) {
        func_ov002_0229acd0(1, 0, 0, 0);
        data_ov002_022ce870.f810 += 1;
        return;
    }
    if (func_ov002_0229c6e8(1) == 0) {
        data_ov002_022ce870.f80c = 0;
    }
}
