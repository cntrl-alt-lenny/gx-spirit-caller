/* Mb_RestartRosterUpdate: all players but the parent are to be sent again. */
#include "../game/download_play.h"

void Mb_RestartRosterUpdate(void) {
    data_021a9770.current->sentPlayers = 1;
    data_021a9770.version = data_021a9770.current->version;
    data_021a9770.state = MB_INFO_ROSTER;
}
