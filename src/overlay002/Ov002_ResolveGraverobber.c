typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 f0;
    u16 bit0 : 1;
    u16 pad2 : 15;
    u16 pad4 : 2;
    u16 flag2 : 1;
    u16 pad4b : 13;
    u16 pad6 : 8;
    u16 kind : 8;
} Obj;

typedef struct {
    u32 lo : 13;
    u32 b : 1;
    u32 mid : 8;
    u32 a : 8;
    u32 hi : 2;
} Slot;

extern char gOv002_Duel[];
extern int Ov002_GetTargetCopy(Obj *effect, int index);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_QueueGraveToOtherHandOrExtra(Obj *self, u32 player, u32 *card);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);

int Ov002_ResolveGraverobber(Obj *self) {
    int idx;
    u32 *tab;
    Slot *sp;
    u32 hi;
    u32 lo;

    if (self->flag2) {
        return 0;
    }
    if (self->kind == 1) {
        idx = Ov002_FindInGrave(1 - self->bit0, Ov002_GetTargetCopy(self, 0));
        if (idx >= 0) {
            tab = (u32 *)(gOv002_Duel + ((1 - self->bit0) & 1) * 0x868 + 0x418);
            Ov002_QueueGraveToOtherHandOrExtra(self, 1 - self->bit0, &tab[idx]);
            sp = (Slot *)&tab[idx];
            Ov002_AddPlayerEffect(self->bit0, self->f0, 1,
                                (u16)(sp->b + (sp->a << 1)));
        }
    }
    return 0;
}
