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

extern char data_ov002_022cf08c[];
extern int func_ov002_021ff2cc(void *self, int);
extern int Ov002_GetTargetCopy(void *self, int idx);
extern int Ov002_FindCard(unsigned int);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);

/* func_ov002_02229998: gate on func_ov002_021ff2cc(self) and self's field6
 * top byte == 1; call Ov002_GetTargetCopy(self, 0), then decode
 * Ov002_FindCard()'s packed return (lo byte, mid byte via
 * (u16)>>8, hi16), requiring mid == 14; func_ov002_021c3304 gates a
 * final func_ov002_0227acc8 dispatch into the per-player cf08c table. */
int func_ov002_02229998(struct Self *self, int arg1) {
    if (func_ov002_021ff2cc(self, arg1) == 0)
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

        if (func_ov002_021c3304(self->f2.bit0, lo, hi16) == 0)
            goto tail;

        {
            char *addr = data_ov002_022cf08c + (lo & 1) * 0x868 + 0x418 + hi16 * 4;
            func_ov002_0227acc8(self->f2.bit0, addr, 1, self->f0 << 16);
        }
    }

tail:
    return 0;
}
