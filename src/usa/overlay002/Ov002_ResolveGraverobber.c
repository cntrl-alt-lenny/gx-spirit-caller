#include "../game/ov002_effect.h"

typedef unsigned short u16;
typedef unsigned int u32;

#include "../game/ov002_duel.h"
extern int Ov002_GetTargetCopy(Ov002Effect *effect, int index);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_QueueGraveToOtherHandOrExtra(Ov002Effect *self, u32 player, Ov002CardWord *card);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);

int Ov002_ResolveGraverobber(Ov002Effect *self) {
    int idx;
    Ov002CardWord *tab;
    Ov002CardWord *sp;

    if (self->effectNegated) {
        return 0;
    }
    if (self->unk7 == 1) {
        idx = Ov002_FindInGrave(1 - self->player, Ov002_GetTargetCopy(self, 0));
        if (idx >= 0) {
            tab = gOv002_Duel.players[(1 - self->player) & 1].grave;
            Ov002_QueueGraveToOtherHandOrExtra(self, 1 - self->player, &tab[idx]);
            sp = &tab[idx];
            Ov002_AddPlayerEffect(self->player, self->id, 1,
                                (u16)(sp->player + (sp->index << 1)));
        }
    }
    return 0;
}
