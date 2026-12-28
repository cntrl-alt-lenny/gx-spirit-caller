#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetSlotAttribute(int player, int slot);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_HasLightAndDarkSummonMaterials(int player, int card) {
    int i;
    int hasLight;
    int hasDark;
    Ov002Slot *slot;
    if (Ov002_CanSpecialSummon(player) == 0) {
        return 0;
    }
    if (Ov002_CanRemoveFromGrave(player, player) == 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x14a0) != 0) {
        slot = DUEL.players[player & 1].slots;
        hasLight = 0;
        hasDark = 0;
        for (i = 0; i < MONSTER_SLOTS; i++, slot++) {
            if (slot->card.id != 0) {
                switch (Ov002_GetSlotAttribute(player, i)) {
                case ATTR_LIGHT:
                    hasLight = 1;
                    break;
                case ATTR_DARK:
                    hasDark = 1;
                    break;
                }
            }
        }
        return hasLight != 0 && hasDark != 0;
    } else {
        if (Ov002_CountFreeMonsterZones(player) != 0) {
            if (Ov002_CountListableCards(player, card, 0) > 0 &&
                    Ov002_CountListableCards(player, card, 1) > 0) {
                return 1;
            }
            return 0;
        }
        return 0;
    }
}
