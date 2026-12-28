#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Card_IsNinja(int id);
extern int Ov002_SlotMatchesCardId(int player, int slot, int cardId);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

int Ov002_FitsSlotFaceUpTributeForSummon(Ov002Effect *effect, int player, int slot) {
    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    if (Ov002_CanTribute(effect->player, player, slot) == 0) {
        return 0;
    }
    int slotOffset = slot * (int)sizeof(Ov002Slot);
    int playerOffset = (player & 1) * (int)sizeof(Ov002Player);
    char *row = gOv002_Duel_SlotActive + playerOffset;

    if (*(unsigned short *)(slotOffset + row) == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        if (effect->player != player) {
            return 0;
        }
        if (Ov002_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    switch (effect->id) {
    case MULTIPLY:
        return Ov002_SlotMatchesCardId(player, slot, KURIBOH);
    case 0x167d:
        return Ov002_SlotMatchesCardId(player, slot, DARK_MAGICIAN);
    case NINJITSU_ART_OF_TRANSFORMATION:
        return Card_IsNinja(Ov002_GetSlotCardId(player, slot));
    default:
        return 1;
    }
}
