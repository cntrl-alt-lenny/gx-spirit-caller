#include "../game/ov002_effect.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_slot_effects.h"

typedef unsigned short u16;
typedef unsigned int u32;

#include "../game/ov002_duel.h"

int Ov002_ResolveGraverobber(Ov002Effect *effect) {
    int graveIndex;
    Ov002CardWord *grave;
    Ov002CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->choiceCount == 1) {
        graveIndex = Ov002_FindInGrave(1 - effect->player, Ov002_GetTargetCopy(effect, 0));
        if (graveIndex >= 0) {
            grave = gOv002_Duel.players[(1 - effect->player) & 1].grave;
            Ov002_QueueGraveToOtherHandOrExtra(effect, 1 - effect->player, &grave[graveIndex]);
            card = &grave[graveIndex];
            Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1,
                                (u16)(card->player + (card->index << 1)));
        }
    }
    return 0;
}
