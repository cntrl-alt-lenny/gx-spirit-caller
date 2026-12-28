#include "../game/wifi_session.h"

extern void OS_HaltForever(void);
extern int Link_GetLocalPlayerId(void);
extern void *Wifi_Alloc(int size, int align);
extern void func_02034154(void *block);
extern void Wifi_ClearLinkReady(int error, int errorCode, int errorType);

extern char gWifiGameName[];            /* the game name */
extern char data_020fe398[];            /* the secret key */

#define GAME_CODE 0x4159584a            /* "AYXJ" */

/* This game's session: 60 friends, matches of two, and an empty message to keep them alive. */
int Wifi_SetUpGameSession(LinkTask *task) {
    int result;
    LinkPacket *keepAlive;

    result = Wifi_InitSession(Wifi_GetSession(), 60, Wifi_Alloc, func_02034154);
    if (result < 0) {
        OS_HaltForever();
        return -1;
    }

    Wifi_SetSocketBufferSizes(Wifi_GetSession(), 0, 0);
    Wifi_SetGameCode(Wifi_GetSession(), GAME_CODE);
    Wifi_SetServiceParameters(Wifi_GetSession(), 10767, gWifiGameName, data_020fe398);
    Wifi_SetErrorCallback(Wifi_GetSession(), Wifi_ClearLinkReady);
    Wifi_GetSession()->timeout = 30000;

    keepAlive = &task->keepAlive;
    task->keepAlive.id = Link_GetLocalPlayerId() << LINK_SENDER_SHIFT;
    keepAlive->pos = 0;
    keepAlive->size = 0;
    keepAlive->flags = LINK_PACKET_FIRST | LINK_PACKET_LAST;
    Wifi_SetKeepAlive(Wifi_GetSession(), sizeof(LinkPacket), keepAlive);

    if (Wifi_AllocReceiveBuffers(Wifi_GetSession(), 2, LINK_BUFFER_SIZE) >= 0) {
        return 0;
    }

    OS_HaltForever();
    return -1;
}
