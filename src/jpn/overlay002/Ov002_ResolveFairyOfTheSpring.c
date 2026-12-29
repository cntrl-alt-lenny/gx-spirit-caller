#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_piles.h"

int Ov002_ResolveFairyOfTheSpring(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        int index = Ov002_FindInGrave(effect->player, Ov002_GetTargetCopy(effect, 0));
        if (index < 0) {
            return 0;
        }
        Ov002_ReturnGraveCardToHandOrExtra(effect, effect->player,
                &DUEL.players[effect->player & 1].grave[index]);
        return 0x7f;
    }
    case 0x7f: {
        u32 copy = Ov002_GetTargetCopy(effect, 0);
        Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1, (u16)copy);
        return 0;
    }
    }
    return 0;
}
