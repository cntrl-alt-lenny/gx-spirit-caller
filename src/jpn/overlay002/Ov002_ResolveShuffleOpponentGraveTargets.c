#include "../game/ov002_effect.h"
struct Ov002Effect;
#include "../game/ov002_duel.h"

extern int Ov002_GetTargetCopy(Ov002Effect *effect, int index);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_QueueMoveCopyGraveToDeck(int player, int copy, int flag);
extern void Ov002_QueueDeckShuffle(int player);

int Ov002_ResolveShuffleOpponentGraveTargets(Ov002Effect *self) {
    if (self->choiceCount) {
        int copy = Ov002_GetTargetCopy(self, self->choiceCount - 1);
        int graveIndex = Ov002_FindInGrave(1 - self->player, copy);
        if (graveIndex >= 0) {
            int player = 1 - self->player;
            Ov002CardWord *grave = gOv002_Duel.players[player & 1].grave;
            Ov002_QueueMoveCopyGraveToDeck(player, grave[graveIndex].index * 2 +
                    grave[graveIndex].player, 1);
        }
        self->choiceCount = (u16)(self->choiceCount + 0xffff);
        return 0x80;
    }
    Ov002_QueueDeckShuffle(1 - self->player);
    return 0;
}
