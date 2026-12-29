#include "../game/ov002_effect.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue_moves.h"

struct Ov002Effect;
#include "../game/ov002_duel.h"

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
