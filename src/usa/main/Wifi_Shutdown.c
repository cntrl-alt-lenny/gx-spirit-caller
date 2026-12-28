/* Logs out, closes the connection and frees the session with all its memory. */

struct WifiSession;                 /* game/wifi_session.h */

extern int Wifi_LogOut(struct WifiSession *session);
extern void Wifi_CloseConnection(void *session);
extern void Wifi_FreeFriendList(struct WifiSession *session);
extern void Wifi_FreeSessionBuffer(struct WifiSession *session);
extern void Wifi_FreeBlock(struct WifiSession *session, void *block);
extern void Wifi_SetSession(struct WifiSession *session);
extern void Link_SetKind(int v);

void Wifi_Shutdown(struct WifiSession *session)
{
    if (session == 0)
        return;
    Wifi_LogOut(session);
    Wifi_CloseConnection(session);
    Wifi_FreeFriendList(session);
    Wifi_FreeSessionBuffer(session);
    Wifi_FreeBlock(session, session);
    Wifi_SetSession(0);
    Link_SetKind(0);
}
