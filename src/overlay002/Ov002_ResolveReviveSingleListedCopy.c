typedef unsigned short u16;

struct Self {
    u16 f0;
    struct {
        u16 bit0  : 1;
        u16 _rest : 15;
    } f2;
    u16 _pad4;
    struct {
        u16 lo : 8;
        u16 hi : 8;
    } f6;
};

extern char gOv002_Duel[];
struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);
extern int Ov002_GetTargetCopy(void *effect, int index);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void func_ov002_0227adb8(int player, void *card, int faceUp, int sourceAndFlags);

/* Ov002_ResolveReviveSingleListedCopy: gate on Ov002_CanActivateSpecialSummonWithFreeZone(self) and self's field6
 * top byte == 1; call Ov002_GetTargetCopy(self, 0), then decode
 * Ov002_FindCard()'s packed return (lo byte, mid byte via
 * (u16)>>8, hi16), requiring mid == 14; Ov002_CanSpecialSummonFromGrave gates a
 * final func_ov002_0227adb8 dispatch into the per-player cf16c table. */
int Ov002_ResolveReviveSingleListedCopy(struct Self *self, struct Ov002Effect *arg1) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)self, arg1) == 0)
        return 0;

    if (self->f6.hi != 1)
        goto tail;

    {
        int ret = Ov002_FindCard(Ov002_GetTargetCopy(self, 0));
        int lo = ret & 0xff;
        int mid = ((u16)ret >> 8) & 0xff;
        int hi16 = (u16)((unsigned int)ret >> 16);

        if (mid != 14)
            goto tail;

        if (Ov002_CanSpecialSummonFromGrave(self->f2.bit0, lo, hi16) == 0)
            goto tail;

        {
            char *addr = gOv002_Duel + (lo & 1) * 0x868 + 0x418 + hi16 * 4;
            func_ov002_0227adb8(self->f2.bit0, addr, 1, self->f0 << 16);
        }
    }

tail:
    return 0;
}
