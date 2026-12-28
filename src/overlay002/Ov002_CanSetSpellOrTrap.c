#include "game/ov002_areas.h"
#include "game/ov002_effect_cards.h"

extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);

int Ov002_CanSetSpellOrTrap(int player) {
    if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, JUDGMENT_OF_PHARAOH, 2) != 0) {
        return 0;
    }
    return Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x1a1b) == 0;
}
