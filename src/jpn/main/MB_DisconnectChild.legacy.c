#include "../game/download_play.h"
#include <nitro/mi.h>

/* Clear the local record even if the disconnect request fails. */
void MB_DisconnectChild(unsigned int child) {
    int index;
    int game;
    int gameIndex;
    unsigned int childBit;

    WM_Disconnect(Mb_HandleParentWirelessEvent, child);
    if (child == 0) {
        return;
    }
    if (child >= MB_CHILD_COUNT + 1) {
        return;
    }
    index = child - 1;
    gMbWork->unk148a[index] = 0;
    MI_CpuFill8(&gMbWork->gameIds[index], 0, sizeof(gMbWork->gameIds[0]));
    MI_CpuFill8(&gMbWork->children[index], 0, sizeof(MbPlayer));
    Mb_ClearChildPieces(child);
    gMbWork->childRequests[index] = MB_REQUEST_NONE;
    game = gMbWork->childGames[index];
    if (game != MB_NO_GAME) {
        gameIndex = (unsigned char)game;
        MB_GAME(gameIndex).joinedAids &= ~(1 << child);
        MB_GAME(gameIndex).changedAids |= 1 << child;
        gMbWork->childGames[child - 1] = MB_NO_GAME;
        MB_GAME(gameIndex).downloadingAids &= ~(1 << child);
    }
    childBit = 1 << child;
    if (gMbWork->acceptedAids & childBit) {
        gMbWork->acceptedCount -= 1;
        gMbWork->acceptedAids &= ~childBit;
    }
    gMbWork->childStates[index] = MB_CHILD_NONE;
}
