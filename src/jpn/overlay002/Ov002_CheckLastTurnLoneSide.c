#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountMonsters(int player);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_CheckLastTurnLoneSide(int player) {
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, LAST_TURN) == 0) {
        goto done;
    }
    if (Ov002_CountMonsters(player) == 0) {
        goto done;
    }
    if (Ov002_CountMonsters(1 - player) != 0) {
        goto done;
    }
    Ov002_QueueShowCardEffect(player, LAST_TURN);
    Ov002_AddPlayerEffect(player, LAST_TURN, 5, 0);
    return 0;
done:
    return 1;
}
