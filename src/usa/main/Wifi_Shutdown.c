/* Logs out, closes the connection and frees the session with all its memory. */

#include "../game/wifi_link.h"

struct WifiSession;                 /* game/wifi_session.h */

void Wifi_Shutdown(struct WifiSession *session)
{
    if (session == 0) {
        return;
    }
    Wifi_LogOut(session);
    Wifi_CloseConnection(session);
    Wifi_FreeFriendList(session);
    Wifi_FreeSessionBuffer(session);
    Wifi_FreeBlock(session, session);
    Wifi_SetSession(0);
    Link_SetKind(0);
}
