/* Mb_RestartRosterUpdate: all players but the parent are to be sent again. */
#include "../game/download_play.h"

void Mb_RestartRosterUpdate(void) {
    gMbGameInfoSendStatus.current->sentPlayers = 1;
    gMbGameInfoSendStatus.version = gMbGameInfoSendStatus.current->version;
    gMbGameInfoSendStatus.state = MB_INFO_ROSTER;
}
