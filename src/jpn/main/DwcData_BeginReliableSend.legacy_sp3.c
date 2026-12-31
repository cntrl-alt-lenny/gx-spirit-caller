#include "../game/dwc_data.h"
#include "../game/dwc_match.h"

/* Starts sending a message to a player reliably: the header, then the first piece of the body if
 * there is room for the whole piece. DwcData_UpdateTransfers sends the rest. Returns 0 if it cannot be
 * started. */
int DwcData_BeginReliableSend(int type, int playerId, void *data, int size) {
    DwcDataPlayer *player;
    char header[8];
    int piece;
    int total;
    void (*callback)(int, int);

    player = DwcData_GetPlayerSlot(playerId);
    if (DwcData_CanSendMessage(playerId, type) == 0) {
        return 0;
    }
    player->sendState = 1;
    player->sendData = data;
    player->sentLength = 0;
    player->sendLength = size;
    DwcData_WriteMessageHeader(header, type, size);
    DwcData_SendToPlayer(playerId, header, sizeof(header), 1);
    piece = gDwcDataWork->sendChunk;
    if (size <= piece) {
        piece = size;
    }
    if (piece > DwcData_GetSendSpace(playerId)) {
        return 1;
    }
    DwcData_SendToPlayer(playerId, data, piece, 1);
    player->sentLength += piece;
    total = player->sendLength;
    if (player->sentLength == total) {
        player->sendState = 0;
        player->sendData = 0;
        player->sentLength = 0;
        player->sendLength = 0;
        callback = gDwcDataWork->sendCallback;
        if (callback != 0 && type == DWC_MESSAGE_GAME) {
            callback(total, playerId);
        }
    }
    return 1;
}
