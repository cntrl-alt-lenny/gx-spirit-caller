#include "../game/wifi_session.h"

/* A connection was closed. */
extern void Wifi_OnConnectionClosed(int a, int b, int c, int d, int e, int arg);
extern void Wifi_HandlePingResult(int latency, int playerId);
extern void Wifi_ForwardReceivedData(int playerId, void *data, int size); /* data was received */
extern void Wifi_HandlePlayerTimeout(int playerId);                       /* a player timed out */
extern void Wifi_OnDataSent(int size, int playerId);             /* data was sent */
extern void Wifi_HandleLoginResult(int error, int profileId, int arg);  /* the end of the login */
extern int Dwc_SetClosedCallback(DwcClosedCallback callback, int arg);    /* when a connection is closed */
extern int Dwc_StartLogin(unsigned short *playerName, int unused, DwcLoginCallback callback,
                          int arg);
extern void Dwc_InitSession(DwcSession *dwc, DwcUserData *userData, int productId,
                          const char *gameName, const char *secretKey, int sendBufferSize,
                          int receiveBufferSize, DwcRecord *friends, int friendCount);
extern int DwcData_SetPlayerTimeout(int playerId, int timeout);
extern int DwcData_SetPingCallback(int pingCallback);
extern int DwcData_SetTimeoutCallback(int callback);
extern int DwcData_SetReceiveCallback(int callback);
extern int DwcData_SetSendCallback(int callback);

/* Starts the library's session and the login, with the functions that pass its events on. */
int Wifi_StartLogin(WifiSession *session) {
    WifiPlayer *player = &session->player;
    int i;
    int result;

    Dwc_InitSession(&session->dwc, &player->userData, session->productId, session->gameName,
                  session->secretKey, session->sendBufferSize, session->receiveBufferSize,
                  player->friends, session->friendCount);
    Dwc_SetClosedCallback(Wifi_OnConnectionClosed, (int)session);
    DwcData_SetReceiveCallback((int)Wifi_ForwardReceivedData);
    DwcData_SetTimeoutCallback((int)Wifi_HandlePlayerTimeout);
    for (i = 0; i < (int)session->maxPlayers; i++) {
        DwcData_SetPlayerTimeout((unsigned char)i, 0);
    }
    DwcData_SetSendCallback((int)Wifi_OnDataSent);
    DwcData_SetPingCallback((int)Wifi_HandlePingResult);
    session->flags &= ~SESSION_FRIENDS_CHANGED;
    result = Dwc_StartLogin(player->playerName, 0, Wifi_HandleLoginResult, (int)session);
    session->flags |= SESSION_UPDATE_ENABLED;
    return result;
}
