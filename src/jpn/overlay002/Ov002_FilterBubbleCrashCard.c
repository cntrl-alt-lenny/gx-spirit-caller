#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_selection.h"

int Ov002_FilterBubbleCrashCard(int player,int area, int index) {
    u16 excluded;
    if (player == DUEL.requestPlayer) {
        if (area == HAND) {
            return PICK_TARGET_MASK;
        }
        area = area + index;
        if (area <= FIELD_SLOT) {
            if (SLOT(player, area).card.id == 0) {
                return 0;
            }
            excluded = DUEL.requestValues[1];
            if (excluded == (u16)((u8)player | ((u8)area << 8))) {
                return 0;
            }
            if (Ov002_IsUnaffectedByTrap(player, area, player != (excluded & 0xff)) != 0) {
                return 0;
            }
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
