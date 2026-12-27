typedef unsigned int u32;
typedef signed int s32;
typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short kind : 5;
    unsigned short pad1 : 8;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
    unsigned short pad4 : 6;
    unsigned short id : 9;
    unsigned short pad5 : 1;
} S021ff3bc;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *effect, int unused1);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int Ov002_FindInGrave(int player, int copy);
extern s32 Ov002_FindInHand(u32 a, u32 b);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
extern char data_ov002_022cf08c[];
int Ov002_ResolveForestGuardGreenBaboon(S021ff3bc *p, int unused1) {
    int index;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(p, unused1) == 0) return 0;
    if (func_ov002_021ca310(p->bit0, p->w0) == 0) return 0;
    if (p->kind == 14) {
        index = Ov002_FindInGrave(p->bit0, p->id);
        if (index >= 0) {
            func_ov002_0227acc8(p->bit0, data_ov002_022cf08c + (p->bit0 & 1) * 0x868 + 0x418 + index * 4, 1, p->w0 << 16);
        }
    } else {
        index = Ov002_FindInHand(p->bit0, p->id);
        if (index >= 0) {
            func_ov002_0227acc8(p->bit0, data_ov002_022cf08c + (p->bit0 & 1) * 0x868 + 0x120 + index * 4, 1, p->w0 << 16);
        }
    }
    return 0;
}
