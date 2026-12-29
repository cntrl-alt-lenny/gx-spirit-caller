#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"

int Ov002_EndPhaseDestinyBoard(int turnPlayer) {
    return Ov002_ScanPlayerBackRowEffects(1 - turnPlayer, DESTINY_BOARD);
}
