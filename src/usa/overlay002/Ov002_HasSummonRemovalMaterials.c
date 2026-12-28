#include "../game/ov002_summon.h"

extern int Ov002_GetSummonRemovalCountPerPass(int cardId);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern int Ov002_CountFreeMonsterZones(int player);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int Ov002_SlotHasAttribute(int player, int slot, int bit);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_HasSummonRemovalMaterials(int player, int card) {
    int remaining = Ov002_GetSummonRemovalCountPerPass(card);
    int useField = Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x14a0);
    int i;
    Ov002Slot *slot;
    int matches;
    if (Ov002_CanSpecialSummon(player) == 0) {
        return 0;
    }
    if (Ov002_CanRemoveFromGrave(player, player) == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(player) == 0 && useField == 0) {
        return 0;
    }
    if (useField != 0) {
        slot = DUEL.players[player & 1].slots;
        for (i = 0; i < MONSTER_SLOTS; i++, slot++) {
            if (slot->card.id != 0) {
                if (card == DARK_NECROFEAR || card == 0x18b4 || card == 0x19ca) {
                    int type = Ov002_GetSlotType(player, i);
                    matches = type == Card_GetType(card);
                } else {
                    matches = Ov002_SlotHasAttribute(player, i, Card_GetAttribute(card));
                }
                if (matches != 0) {
                    if (--remaining == 0) {
                        return 1;
                    }
                }
            }
        }
        return 0;
    } else {
        return Ov002_CountListableCards(player, card, 0) >= remaining;
    }
}
