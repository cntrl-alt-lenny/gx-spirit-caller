#include "../game/ov002_summon.h"
#include "../game/ov002_chain.h"

extern int Ov002_CountFreeMonsterZonesUncapped(int self);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_FilterUriaLordOfSearingFlamesTrap(int player, int area, int index);
extern int Ov002_FilterHamonLordOfStrikingThunderSpell(int player, int area, int index);
extern int Ov002_FilterMaterialForCard6600(int player, int area, int index);

int Ov002_FilterSpellTrapSummonMaterial(int player, int area, int index) {
    int slot = area + index;
    int i;
    u16 location;
    if (slot > FIELD_SLOT) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SUMMON.count == 0) {
        if (Ov002_CountFreeMonsterZonesUncapped(player) == 0) {
            if (player != SUMMON.player) {
                return 0;
            }
            if (slot > LAST_MONSTER_SLOT) {
                return 0;
            }
            if (Ov002_IsZoneUsable(player, slot) == 0) {
                return 0;
            }
        }
    } else {

        for (i = 0; i < SUMMON.count; i++) {
            location = (u8)player | ((u8)slot << 8);
            if (location == SUMMON.list[i]) {
                return 0;
            }
        }
    }
    switch (SUMMON.card) {
    case URIA_LORD_OF_SEARING_FLAMES:
        return Ov002_FilterUriaLordOfSearingFlamesTrap(player, area, index);
    case HAMON_LORD_OF_STRIKING_THUNDER:
        return Ov002_FilterHamonLordOfStrikingThunderSpell(player, area, index);
    case 0x19c8:
        return Ov002_FilterMaterialForCard6600(player, area, index);
    default:
        return 0;
    }
}
