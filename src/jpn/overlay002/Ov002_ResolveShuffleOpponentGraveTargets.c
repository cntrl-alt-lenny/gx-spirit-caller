#include "../game/ov002_effect.h"
struct Ov002Effect;
#include "../game/ov002_duel.h"


extern int Ov002_GetTargetCopy(struct Ov002Effect *effect, int index);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_QueueMoveCopyGraveToDeck(int player, int copy, int flag);
extern void Ov002_QueueDeckShuffle(int player);
int Ov002_ResolveShuffleOpponentGraveTargets(Ov002Effect *self) {
    /* unk7 counts the targets still to shuffle back. */
    if (self->unk7) {
        int copy = Ov002_GetTargetCopy(self, self->unk7 - 1);
        int index = Ov002_FindInGrave(1 - self->player, copy);
        if (index >= 0) {
            int player = 1 - self->player;
            Ov002CardWord *p = gOv002_Duel.players[player & 1].grave;
            Ov002_QueueMoveCopyGraveToDeck(player, p[index].index * 2 + p[index].player, 1);
        }
        self->unk7 = (u16)(self->unk7 + 0xffff);
        return 0x80;
    }
    Ov002_QueueDeckShuffle(1 - self->player);
    return 0;
}
