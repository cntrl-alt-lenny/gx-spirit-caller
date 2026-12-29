#include "../game/gs_sockets.h"
#include "../game/server_browser.h"

int Gs_SendBuffer(int sock, const void *buf, int len, int flags) {
    return Gs_CheckSocketResult(SOC_SendBuffer(sock, buf, len, flags), -1);
}
