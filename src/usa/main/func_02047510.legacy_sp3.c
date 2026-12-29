/* func_02047510: set up everything the online part needs, in the caller's memory: the session and
 * its parts for login, friends, match and transfers. The game name and its secret key are copied,
 * 255 characters at most. */
#include "../game/dwc_session.h"
#include "game/friend.h"

enum { DEFAULT_BUFFER_SIZE = 0x2000, TEXT_SIZE = 0x100 };

extern char data_0219e448[];        /* the game name */
extern char data_0219e548[];        /* the secret key */

extern void Dwc_ClearError(void);
extern void Dwc_HandlePing(struct Gt2Connection *connection, int latency);
extern void Dwc_HandlePeerDisconnect(struct Gt2Connection *connection, int reason);       /* a connection has closed */
extern void Dwc_HandleReceived(struct Gt2Connection *connection, void *data, int size, int isReliable);
extern void Dwc_OnLoginDone(int error, int profileId, int unused);
extern void Dwc_ClearConnections(void);
extern void DwcLogin_InitLogin(DwcLoginWork *login, DwcUserData *userData, GpConnection **gp,
                               int productId, unsigned int gameCode, unsigned short *playerName,
                               DwcLoginCallback callback, int arg);
extern void DwcFriends_InitWork(DwcFriendsWork *work, GpConnection **gp, unsigned short *playerName,
                          DwcRecord *friends, int friendCount);
extern void DwcMatch_HandleOutgoingConnection(struct Gt2Connection *connection, int result, void *message, int size);
extern void DwcMatch_InitWork(void *memory, void *gpConnection, void **socket,
                              void *connectionCallbacks, const char *gameName,
                              const char *secretKey, const DwcRecord *friendList, int friendCount);
extern void DwcData_InitTransfers(void *transfers);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int n);
extern int Runtime_GetStringLength(const char *s);

void func_02047510(DwcSession *session, DwcUserData *userData, int productId,
                   const char *gameName, const char *secretKey, int sendBufferSize,
                   int receiveBufferSize, DwcRecord *friends, int friendCount) {
    unsigned int length;

    gDwcControl = session;
    Dwc_ClearError();
    gDwcControl->socket = 0;
    gDwcControl->callbacks.connected = DwcMatch_HandleOutgoingConnection;
    gDwcControl->callbacks.received = Dwc_HandleReceived;
    gDwcControl->callbacks.closed = Dwc_HandlePeerDisconnect;
    gDwcControl->callbacks.ping = Dwc_HandlePing;
    gDwcControl->sendBufferSize = sendBufferSize ? sendBufferSize : DEFAULT_BUFFER_SIZE;
    gDwcControl->receiveBufferSize = receiveBufferSize ? receiveBufferSize : DEFAULT_BUFFER_SIZE;
    gDwcControl->gp = 0;
    gDwcControl->userData = userData;
    gDwcControl->state = DWC_SESSION_IDLE;
    gDwcControl->previousState = DWC_SESSION_IDLE;
    gDwcControl->playerId = 0;
    gDwcControl->isClosing = 0;
    gDwcControl->profileId = 0;
    gDwcControl->gameName = data_0219e448;
    gDwcControl->secretKey = data_0219e548;
    gDwcControl->loginCallback = 0;
    gDwcControl->loginArg = 0;
    gDwcControl->updateCallback = 0;
    gDwcControl->updateArg = 0;
    gDwcControl->matchCallback = 0;
    gDwcControl->matchArg = 0;
    gDwcControl->friendMatchCallback = 0;
    gDwcControl->friendMatchArg = 0;
    gDwcControl->closedCallback = 0;
    gDwcControl->closedArg = 0;

    Dwc_ClearConnections();
    DwcLogin_InitLogin(&gDwcControl->login, userData, &gDwcControl->gp, productId,
                       userData->gameCode, gDwcControl->playerName, Dwc_OnLoginDone, 0);
    DwcFriends_InitWork(&gDwcControl->friends, &gDwcControl->gp, gDwcControl->playerName, friends,
                  friendCount);
    DwcMatch_InitWork(&gDwcControl->match, &gDwcControl->gp, &gDwcControl->socket,
                      &gDwcControl->callbacks, data_0219e448, data_0219e548,
                      friends, friendCount);
    DwcData_InitTransfers(gDwcControl->transfers);

    length = (unsigned int)Runtime_GetStringLength(gameName) >= TEXT_SIZE ? TEXT_SIZE - 1
                                                                : Runtime_GetStringLength(gameName);
    MI_CpuCopyBytes(gameName, data_0219e448, length);
    data_0219e448[length] = 0;
    length = (unsigned int)Runtime_GetStringLength(secretKey) >= TEXT_SIZE ? TEXT_SIZE - 1
                                                                 : Runtime_GetStringLength(secretKey);
    MI_CpuCopyBytes(secretKey, data_0219e548, length);
    data_0219e548[length] = 0;
}
