typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u16 a;
    u16 side : 1;
    u16 rest : 15;
} Arg;

extern s32 func_ov002_02280870(u32 side);
extern s32 Ov002_CountFittingSlots(Arg *p);
extern s32 Ov002_CountListableCards(u32 side, u16 a, s32 c);

s32 Ov002_AiUsesBigWaveSmallWave(Arg *p)
{
    s32 v;

    if (func_ov002_02280870(p->side) >= 0) {
        return 0;
    }
    v = Ov002_CountFittingSlots(p);
    return v <= Ov002_CountListableCards(p->side, p->a, 0);
}
