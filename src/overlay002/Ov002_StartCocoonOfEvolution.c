#include "game/ov002_turn_view.h"
#include "game/ov002_player.h"
#include "game/ov002_queue.h"

int Ov002_StartCocoonOfEvolution(void) {
    Ov002_QueueSetPlayerFlag(data_ov002_022d016c.selectedPlayer, PLAYER_SUMMON_USED_BIT, 1);
    return 1;
}
