#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_SlotHasAttribute(int a, int b, int bit);

int Ov002_FilterSummonRemovalMonster(int player, int area, int index) {
    u32 card;
    int slot;
    int match;
    if (player != SUMMON.player) {
        return 0;
    }
    slot = area + index;
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    card = SUMMON.card;
    switch (card) {
    case DARK_NECROFEAR:
    case 0x18b4:
    case 0x19ca:
        match = Ov002_GetSlotType(player, slot);
        match = match == Card_GetType(card);
        break;
    case CHAOS_SORCERER:
    case BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
    case CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END:
        match = Ov002_SlotHasAttribute(player, slot, SUMMON.part1 ? ATTR_DARK : ATTR_LIGHT);
        break;
    default:
        match = Ov002_SlotHasAttribute(player, slot, Card_GetAttribute(card));
        break;
    }
    return match ? PICK_TARGET_MASK : 0;
}
