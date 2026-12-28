/* MB_DisconnectChild: asks the library to disconnect a child and forgets what is known about it,
 * also when that request fails. */
#include "../game/download_play.h"
#include <nitro/mi.h>

void MB_DisconnectChild(unsigned int child) {
    int index;
    int game;
    int slot;
    unsigned int bit;

    WM_Disconnect(Mb_HandleParentWirelessEvent, child);
    if (child == 0) {
        return;
    }
    if (child >= 16) {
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
        slot = (unsigned char)game;
        MB_GAME(slot).joinedAids &= ~(1 << child);
        MB_GAME(slot).changedAids |= 1 << child;
        gMbWork->childGames[child - 1] = MB_NO_GAME;
        MB_GAME(slot).downloadingAids &= ~(1 << child);
    }
    bit = 1 << child;
    if (gMbWork->acceptedAids & bit) {
        gMbWork->acceptedCount -= 1;
        gMbWork->acceptedAids &= ~bit;
    }
    gMbWork->childStates[index] = MB_CHILD_NONE;
}
