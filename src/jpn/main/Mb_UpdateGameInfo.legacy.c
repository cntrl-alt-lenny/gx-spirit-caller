#include "../game/download_play.h"

/* Try one fragment or one roster update if a game is available. Neither checks the send result. */
void Mb_UpdateGameInfo(int gameGroup, unsigned short groupId, unsigned char flags) {
    int selected;

    for (;;) {
        switch (gMbGameInfoSendStatus.state) {
        case 0:
        case MB_INFO_IDLE:
            selected = Mb_SelectGameInfo();
            if (selected == 0) {
                return;
            }
            break;
        case MB_INFO_SELECTED:
            Mb_StartGameInfoFragments();
            break;
        case MB_INFO_FRAGMENTS:
            Mb_SendGameInfoFragment(gameGroup, groupId, flags);
            return;
        case MB_INFO_FRAGMENTS_SENT:
            Mb_RestartRosterUpdate();
            break;
        case MB_INFO_ROSTER:
            Mb_SendGameInfoUpdate(gameGroup, groupId, flags);
            return;
        case 6:
        default:
            break;
        }
    }
}
