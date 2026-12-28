#include "../game/server_browser.h"

/* Sends to the list server. If that fails, connects again and tries once more. */
int GsServerList_SendWithReconnect(GsServerList *list, void *data, int len) {
    int result;
    int retry = 1;

    do {
        retry -= 1;
        result = Gs_SendBuffer(list->socket, data, len, 0);
        if (result > 0) {
            break;
        }
        if (retry < 0) {
            break;
        }
        GsServerList_Disconnect(list);
        {
            int error = GsServerList_SendListRequest(list, 0, 0, GS_OPTION_NO_SERVERS, 0);

            if (error != 0) {
                GsServerList_NotifyAndDisconnect(list);
                return error;
            }
        }
    } while (retry >= 0);
    return (result <= 0) ? GS_LIST_CONNECTION_ERROR : GS_LIST_OK;
}
