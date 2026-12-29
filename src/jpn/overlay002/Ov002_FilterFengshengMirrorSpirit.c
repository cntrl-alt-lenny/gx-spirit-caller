#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_selection.h"

extern int Card_IsSpirit(int id);

int Ov002_FilterFengshengMirrorSpirit(int player, int area, int index) {
    if (player != TURN.requestPlayer && area == HAND) {
        int id = DUEL.players[player & 1].hand[index].id;
        if (Card_IsSpirit(id) != 0) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
