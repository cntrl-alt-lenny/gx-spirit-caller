#include "../game/ov002_ai.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_effects.h"

int Ov002_AiUsesHieroglyphLithograph(Ov002Effect *effect) {
    if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, effect->id) != 0) {
        return 0;
    }
    return Ov002_CountHandExceptSource(effect, effect->player) > 6;
}
