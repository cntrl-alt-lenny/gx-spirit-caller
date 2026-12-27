#include "../game/ov002_turn.h"

extern int Ov002_StartSelectedSummon(int normalOrSet, int special, int options);

int Ov002_StartExtraDeckSummon(int player, int unusedCardId, int copy) {
    TURN.selectedPlayer = player;
    TURN.selectedCopy = copy;
    Ov002_StartSelectedSummon(1, 1, 0);
    return 1;
}
