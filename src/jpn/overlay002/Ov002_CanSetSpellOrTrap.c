#include "game/ov002_areas.h"

/* Ov002_CanSetSpellOrTrap: true iff Ov002_SlotHasEffectValue(...,0x1679) is clear and
 * Ov002_SlotHasEffect(...,0x1a1b) is also clear. */
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
int Ov002_CanSetSpellOrTrap(int arg0) {
    if (Ov002_SlotHasEffectValue(arg0, PLAYER_EFFECTS, 0x1679, 2) != 0)
        return 0;
    return Ov002_SlotHasEffect(arg0, PLAYER_EFFECTS, 0x1a1b) == 0;
}
