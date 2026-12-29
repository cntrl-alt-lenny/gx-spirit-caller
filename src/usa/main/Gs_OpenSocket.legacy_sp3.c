#include "../game/gs_sockets.h"
#include "../game/server_browser.h"

int Gs_OpenSocket(int family, int type, int protocol) {
    return Gs_CheckSocketResult(SOC_OpenSocket(family, type, protocol), -1);
}
