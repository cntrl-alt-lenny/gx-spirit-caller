typedef unsigned short u16;

struct Self {
    char _pad0[4];
    struct {
        u16 b0 : 1;
        u16 b1 : 1;
        u16 flag : 1;
    } f4;
};

extern char data_ov002_022cf0c2[];
extern char data_ov002_022cf0c4[];
extern int Ov002_IsTargetStillThere(void *self, int idx, int *out);
extern unsigned short Ov002_GetTargetSlot(void *self, int idx);
extern int Ov002_TryChangePosition(void *self, int player, int idx, int c, int d);
extern void Ov002_FlipCardByEffect(void *self, int a, int b, int c);

int Ov002_ResolveBookOfTaiyou(struct Self *self) {
    if (self->f4.flag)
        return 0;
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        int r = Ov002_GetTargetSlot(self, 0);
        int player = r & 0xff;
        u16 v = r;
        unsigned char idx = (int)v >> 8;
        int off = (player & 1) * 0x868;
        int rec = (short)idx * 20;
        if (*(u16 *)(data_ov002_022cf0c4 + off + rec) == 0) {
            if (*(u16 *)(data_ov002_022cf0c2 + off + rec) != 0)
                Ov002_TryChangePosition(self, player, idx, 1, 1);
            else
                Ov002_FlipCardByEffect(self, player, idx, 1);
        }
    }
    return 0;
}
