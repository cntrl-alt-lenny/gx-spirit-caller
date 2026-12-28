#include "../game/ov002_field.h"
#include "game/ov002_effect_cards.h"
#include "game/card_ids.h"

enum { OWN_SPELLS = 1, OPPOSING_SPELLS = 2, ALL_SPELLS = OWN_SPELLS | OPPOSING_SPELLS };

extern char gOv002_Chain[];
extern char gOv002_Duel_SlotActive[];
extern char gOv002_Duel_SlotFlags[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountEnabledLinksFromPlayer(int player, int slot, int sourceId, int sourcePlayer);
extern int Ov002_IsEffectMonsterInSlot(int player, int slot);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsFieldSpell(int arg0);

/* Which Spells the monster in this slot is immune to: the OWN_SPELLS and OPPOSING_SPELLS bits.
 * Nothing is immune while the chain's word at 0x5c4 is set. */
int Ov002_GetSpellImmunityMask(int player, int slot) {
    int id = Ov002_GetSlotCardId(player, slot);
    int result = 0;
    int row;
    int slotOffset;
    char *rowFlags;
    if (id == 0) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (*(int *)(gOv002_Chain + 0x5c4) != 0) {
        return 0;
    }
    row = (player & 1) * (int)sizeof(Ov002Player);
    slotOffset = slot * (int)sizeof(Ov002Slot);
    if (*(u16 *)(gOv002_Duel_SlotActive + row + slotOffset) == 0) {
        return 0;
    }
    rowFlags = gOv002_Duel_SlotFlags + row;
    if (((*(u32 *)(rowFlags + slotOffset) >> 6) & 1) == 0) {
        u32 flags = *(u32 *)(slotOffset + (u32)rowFlags);
        if ((((flags >> 1) | (flags >> 2)) & 1) == 0) {
            switch (id) {
            case 0x12a8:
            case THE_LEGENDARY_FISHERMAN:
            case TORPEDO_FISH:
            case CANNONBALL_SPEAR_SHELLFISH:
                if (Ov002_IsFieldSpell(UMI) != 0) {
                    if (((*(u32 *)(rowFlags + slotOffset) >> 6) & 1) == 0) {
                        return ALL_SPELLS;
                    }
                }
                break;
            case 0x164e:
            case 0x1742:
            case 0x17d1:
            case HORUS_THE_BLACK_FLAME_DRAGON_LV6:
                return ALL_SPELLS;
            case SILENT_SWORDSMAN_LV5:
            case SILENT_MAGICIAN_LV8:
                result |= OPPOSING_SPELLS;
                break;
            }
        }
    }
    if (Ov002_CountEnabledLinksFromPlayer(player, slot, 0x1693, player) != 0) {
        result |= OPPOSING_SPELLS;
    }
    if (Ov002_CountEnabledLinksFromPlayer(player, slot, 0x1693, 1 - player) != 0) {
        result |= OWN_SPELLS;
    }
    if (Ov002_IsEffectMonsterInSlot(player, slot) == 0) {
        if (Ov002_CountActiveCards(0x1667) != 0) {
            return ALL_SPELLS;
        }
        if (Ov002_CountActiveCardsOf(player, DUST_BARRIER, -1) != 0) {
            result |= OPPOSING_SPELLS;
        }
        if (Ov002_CountActiveCardsOf(1 - player, DUST_BARRIER, -1) != 0) {
            result |= OWN_SPELLS;
        }
    }
    return result;
}
