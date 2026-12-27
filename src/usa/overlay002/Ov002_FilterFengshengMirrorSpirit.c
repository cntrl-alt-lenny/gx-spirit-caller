#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern int Card_IsSpirit(int id);

int Ov002_FilterFengshengMirrorSpirit(int player, int area, int index) {
    if (player == TURN.requestPlayer) {
        goto fail;
    }
    if (area != HAND) {
        goto fail;
    }
    {
        int id = DUEL.players[player & 1].hand[index].id;
        if (Card_IsSpirit(id) != 0) {
            return PICK_TARGET_MASK;
        }
    }
fail:
    return 0;
}
