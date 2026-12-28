#include <nitro/mi.h>
#include "../game/dwc_http.h"

struct CpsSocket;
extern void CPS_SocRegister(struct CpsSocket *socket);

void DwcHttp_RegisterSocket(DwcHttp *http) {
    MI_CpuFill8(&http->socket, 0, sizeof(http->socket));
    http->socket.lowRecvBufSize = DWC_HTTP_RECV_SOCKET_SIZE;
    http->socket.lowRecvBuf = http->lowRecvBuf;
    http->socket.lowSendBufSize = DWC_HTTP_SEND_SOCKET_SIZE;
    http->socket.lowSendBuf = http->lowSendBuf;
    CPS_SocRegister((struct CpsSocket *)&http->socket);
}
