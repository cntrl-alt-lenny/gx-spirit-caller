#include "../game/ov002_summon.h"

extern int Ov002_CountFreeMonsterZonesUncapped(int self);
extern int Ov002_FilterUriaLordOfSearingFlamesTrap(int player, int area, int index);
extern int Ov002_FilterHamonLordOfStrikingThunderSpell(int player, int area, int index);
extern int Ov002_FilterMaterialForCard6600(int player, int area, int index);

int Ov002_HasSpellTrapSummonMaterials(int player, int id) {
    int usesMonsterSlot;
    int remaining;
    int (*filter)(int, int, int);
    int slot;
    Ov002Selection *choice = &SUMMON;
    choice->player = player;
    choice->card = id;
    choice->specialSummon = 1;
    choice->count = 0;
    usesMonsterSlot = 0;
    switch (id) {
    case URIA_LORD_OF_SEARING_FLAMES:
        filter = Ov002_FilterUriaLordOfSearingFlamesTrap;
        remaining = 3;
        break;
    case HAMON_LORD_OF_STRIKING_THUNDER:
        filter = Ov002_FilterHamonLordOfStrikingThunderSpell;
        remaining = 3;
        break;
    case 0x19c8:
        filter = Ov002_FilterMaterialForCard6600;
        remaining = 2;
        break;
    }
    for (slot = 0; slot <= FIELD_SLOT; slot++) {
        if (filter(player, slot, 0) != 0) {
            if (slot <= LAST_MONSTER_SLOT) {
                usesMonsterSlot = 1;
            }
            remaining--;
        }
    }
    if (remaining > 0) {
        return 0;
    }
    if (usesMonsterSlot == 0) {
        if (Ov002_CountFreeMonsterZonesUncapped(player) == 0) {
            return 0;
        }
    }
    return 1;
}
