typedef unsigned short u16;
typedef unsigned char u8;

extern unsigned int data_ov002_022d008c[];
extern char data_ov002_022cf0c4[];

extern int Ov002_IsTargetStillThere(u16 *self, int idx, int out);
extern unsigned short Ov002_GetTargetSlot(u16 *p, int a);
extern int func_ov002_021d5918(u16 *p, int a, int b, u16 c, u16 d, u16 e);

int Ov002_ResolveApplyBattleTargetOnFlagTwo(u16 *p) {
    unsigned int flags = data_ov002_022d008c[0xd0 / 4];
    if (flags & 1) {
        return 0;
    }
    if (!((flags >> 1) & 1)) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(p, 0, 0)) {
        int r0 = Ov002_GetTargetSlot(p, 0);
        int lo = (u8)r0;
        u16 r = r0;
        int hi = (u8)(r >> 8);
        if (*(u16 *)(data_ov002_022cf0c4 + (lo & 1) * 0x868 + hi * 0x14) != 0) {
            func_ov002_021d5918(p, lo, hi, *p, 4, 0);
        }
    }
    return 0;
}
