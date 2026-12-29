#include "../game/ov002_turn.h"
#include "../game/ov002_summon.h"

int Ov002_StartExtraDeckSummon(int player, int unusedCardId, int copy) {
    TURN.selectedPlayer = player;
    TURN.selectedCopy = copy;
    Ov002_StartSelectedSummon(1, 1, 0);
    return 1;
}
