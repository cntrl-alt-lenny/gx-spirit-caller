#include "../game/ov002_ai.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountHandExceptSource(Ov002Effect *p, int bit);

int Ov002_AiUsesHieroglyphLithograph(Ov002Effect *effect) {
    if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, effect->id) != 0) {
        return 0;
    }
    return Ov002_CountHandExceptSource(effect, effect->player) > 6;
}
