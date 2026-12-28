#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

enum {
    DARK_MAGICIAN = 0xfc9,
    BLUE_EYES_ULTIMATE_DRAGON = 0x1122,
    ZOA = 0x112d,
    THE_SANCTUARY_IN_THE_SKY = 0x175e,
    ARMED_DRAGON_LV7 = 0x17db,
    HELIOS_THE_PRIMORDIAL_SUN = 0x19f6
};

extern int Card_HasSameName(int first, int second);
extern int Card_IsInSet152E_17C7_17C8_17C9_18B1_18B2(int card);
extern int Ov002_CountSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_IsFieldSpell(int cardId);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetSlotType(int player, int slot);

int Ov002_MatchesSpecialSummonTribute(int player, int area, int index) {
    int slot = area + index;
    int tributeId;
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (Ov002_CanTribute(SUMMON.player, player, slot) == 0) {
        return 0;
    }
    if (SUMMON.player != player) {
        if (ACTIVE(PLAYER_OFFSET(player), slot) == 0) {
            return 0;
        }
    }
    tributeId = Ov002_GetSlotCardId(player, slot);
    switch (SUMMON.card) {
    case METALZOA:
        if (Card_HasSameName(tributeId, ZOA) &&
                Ov002_CountSlotLinksById(player, slot, METALMORPH)) {
            return PICK_TARGET_MASK;
        }
        break;
    case RED_EYES_BLACK_METAL_DRAGON:
        if (Card_HasSameName(tributeId, RED_EYES_B_DRAGON) &&
                Ov002_CountSlotLinksById(player, slot, METALMORPH)) {
            return PICK_TARGET_MASK;
        }
        break;
    case 0x1758:
        if (Ov002_IsFieldSpell(THE_SANCTUARY_IN_THE_SKY) == 0) {
            return 0;
        }
        if (ACTIVE(PLAYER_OFFSET(player), slot) && tributeId == 0x173b) {
            return PICK_TARGET_MASK;
        }
        break;
    case 0x176c:
        if (Ov002_IsFieldSpell(PANDEMONIUM) == 0) {
            return 0;
        }
        if (ACTIVE(PLAYER_OFFSET(player), slot) && tributeId == 0x173b) {
            return PICK_TARGET_MASK;
        }
        break;
    case BLUE_EYES_SHINING_DRAGON:
        if (Card_HasSameName(tributeId, BLUE_EYES_ULTIMATE_DRAGON)) {
            return PICK_TARGET_MASK;
        }
        break;
    case 0x17c6:
        if (Ov002_GetSlotLevel(player, slot) >= 6 && Ov002_GetSlotType(player, slot) == 0x12) {
            return PICK_TARGET_MASK;
        }
        break;
    case RED_EYES_DARKNESS_DRAGON:
        if (Card_HasSameName(tributeId, RED_EYES_B_DRAGON)) {
            return PICK_TARGET_MASK;
        }
        break;
    case 0x18b9:
        if (Card_HasSameName(tributeId, 0x18b8)) {
            return PICK_TARGET_MASK;
        }
        break;
    case 0x18e8:
        if (Card_HasSameName(tributeId, 0x1707)) {
            return PICK_TARGET_MASK;
        }
        break;
    case 0x1982:
        if (Card_HasSameName(tributeId, DARK_MAGICIAN)) {
            return PICK_TARGET_MASK;
        }
        break;
    case ARMED_DRAGON_LV10:
        if (Card_HasSameName(tributeId, ARMED_DRAGON_LV7)) {
            return PICK_TARGET_MASK;
        }
        break;
    case RAVIEL_LORD_OF_PHANTASMS:
        if (Ov002_GetSlotType(player, slot) == 3) {
            return PICK_TARGET_MASK;
        }
        break;
    case HELIOS_DUO_MEGISTUS:
        if (Card_HasSameName(tributeId, HELIOS_THE_PRIMORDIAL_SUN)) {
            return PICK_TARGET_MASK;
        }
        break;
    case HELIOS_TRIS_MEGISTUS:
        if (Card_HasSameName(tributeId, HELIOS_DUO_MEGISTUS)) {
            return PICK_TARGET_MASK;
        }
        break;
    case 0x19f0:
        if (Card_IsInSet152E_17C7_17C8_17C9_18B1_18B2(tributeId)) {
            return PICK_TARGET_MASK;
        }
        break;
    }
    return 0;
}
