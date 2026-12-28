#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Ov002_ScanPlayerBackRowEffects(int player, int arg1);

int Ov002_EndPhaseDestinyBoard(int turnPlayer) {
    return Ov002_ScanPlayerBackRowEffects(1 - turnPlayer, DESTINY_BOARD);
}
