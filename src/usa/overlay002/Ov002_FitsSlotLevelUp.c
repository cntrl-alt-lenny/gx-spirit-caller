#include "../game/ov002_effect_steps.h"

extern int Card_IsLvMonster(int id);
extern int Card_ListNamedSummonTargets(int card, int *out);
extern int Ov002_CanSlotGoToGrave(int player, int index);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_IsZoneUsable(int player, int slot);

/* The player's face-up LV monster that has a next level and can go to the graveyard. Without a free
 * monster zone, its own must be usable. With event 35 every slot fits. */
int Ov002_FitsSlotLevelUp(Ov002Effect *effect, int player, int slot) {
    int id = Ov002_GetSlotCardId(player, slot);

    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    if (id == 0) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Card_IsLvMonster(id) == 0) {
        return 0;
    }
    if (Card_ListNamedSummonTargets(id, 0) == 0) {
        return 0;
    }
    if (Ov002_CanSlotGoToGrave(player, slot) == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        if (Ov002_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    return 1;
}
