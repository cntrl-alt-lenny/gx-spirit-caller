#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_piles.h"

int Ov002_ResolveRecoverLocatedGraveCopy(Ov002Effect *effect) {
    u32 found = Ov002_FindCard(effect->eventCopy);
    u16 place = found;
    u32 high = found >> 16;
    u32 area = (place >> 8) & 0xff;
    u32 player = found & 0xff;
    u16 index = high;

    if (area == GRAVE) {
        Ov002_ReturnGraveCardToHandOrExtra(effect, player, &DUEL.players[player & 1].grave[index]);
    }
    return 0;
}
