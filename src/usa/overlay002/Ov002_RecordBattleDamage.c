#include "../game/ov002_battle.h"
#include "game/card_ids.h"

enum { AMAZONESS_SWORDS_WOMAN = 0x14a4, DIMENSION_WALL = 0x1930 };

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);

/* A direct hit has no recipient card. Slot 5 stands in for the player. */
void Ov002_RecordBattleDamage(Ov002BattleCard *source, Ov002BattleCard *recipient, int amount) {
    int index = BATTLE.damage[0].amount != 0;
    int redirected = 0;
    int i;
    BATTLE.damage[index].amount = amount;
    BATTLE.damage[index].source = source->player;
    BATTLE.damage[index].slot = source->slot;
    if (recipient == 0) {
        BATTLE.damage[index].target = 1 - source->player;
        BATTLE.damage[index].targetSlot = 5;
    } else {
        BATTLE.damage[index].target = recipient->player;
        BATTLE.damage[index].targetSlot = recipient->slot;
    }
    for (i = 0; i < 2; i++) {
        if (!redirected && BATTLE.damage[index].target == BATTLE.sides[i].player) {
            switch (BATTLE.sides[i].id) {
            case AMAZONESS_SWORDS_WOMAN:
            case METAL_FIEND_TOKEN:
                if (!((SLOT(BATTLE.sides[i].player, BATTLE.sides[i].slot).flags >> 6) & 1)) {
                    redirected = 1;
                    if (source->player != BATTLE.sides[i].player) {
                        BATTLE.damage[index].targetSlot = source->slot;
                    } else {
                        BATTLE.damage[index].targetSlot = 5;
                    }
                    BATTLE.damage[index].target ^= 1;
                }
                break;
            }
        }
    }
    if (redirected) {
        return;
    }
    if (!Ov002_SlotHasEffect(BATTLE.damage[index].target, PLAYER_EFFECTS, DIMENSION_WALL)) {
        return;
    }
    /* Original bug: i is 2 here, so the player read takes the first damage amount. */
    if (source->player != BATTLE.sides[i].player) {
        BATTLE.damage[index].targetSlot = source->slot;
    } else {
        BATTLE.damage[index].targetSlot = 5;
    }
    BATTLE.damage[index].target ^= 1;
}
