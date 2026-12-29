#include "../game/buddy_service.h"
#include "../game/sockets.h"
#include <nitro/cps_soc.h>
#include <nitro/mi.h>
#include <nitro/os_sync.h>
#include <nitro/os_time.h>
#include "../game/cps_addresses.h"
#include "../game/dwc_http.h"

/* Runtime_GetStringLength  the length of a text */

#define DWC_HTTP_DEFAULT_TIMEOUT 60000
#define DWC_HTTP_ROOT_CA_COUNT 11

struct CpsSslPublicKey; /* game/cps.h */
extern struct CpsSslPublicKey *gDwcHttpRootKeys[]; /* public keys of the root authorities of https */
extern void Cps_FlushSocketWrite(void);
extern void CPS_SetSsl(int enabled);
extern void CPS_SetRootCa(struct CpsSslPublicKey **rootCas, int count);
/* MI_CpuCopyBytes  copies bytes */
extern unsigned long long _ll_udiv(unsigned long long a, unsigned long long b);

/* The request thread: connects, sends http->request and collects the reply in http->reply until
 * the body is as long as the header said, the connection ends or the buffer is full (the rest is
 * dropped). Leaves the outcome in http->result. */
void DwcHttp_RunRequestThread(DwcHttp *http) {
    int timeout = http->params.timeout;
    DwcHttpSocket *socket;
    DwcHttpSsl *ssl;
    DwcHttpBuffer *reply;
    int address;
    const char *request;
    int count;
    unsigned long long start;
    int copySize;
    unsigned char *src;
    int headerParsed;

    socket = &http->socket;
    ssl = &http->ssl;
    reply = &http->reply;
    headerParsed = 0;
    if (timeout <= 0) {
        timeout = DWC_HTTP_DEFAULT_TIMEOUT;
    }
    DwcHttp_RegisterSocket(http);
    address = DwcHttp_ResolveHost(http);
    if (address == 0) {
        http->result = DWC_HTTP_ERROR_RESOLVE;
        return;
    }
    CPS_SocUse();
    if (http->secure == 1) {
        MI_CpuFill8(ssl, 0, sizeof(*ssl));
        ssl->filterErrors = DwcHttp_ClearErrorBit15;
        ssl->serverName = http->host;
        socket->ssl = ssl;
        CPS_SetRootCa(gDwcHttpRootKeys, DWC_HTTP_ROOT_CA_COUNT);
        CPS_SetSsl(1);
    }
    Cps_SetSocketEndpoints(0, http->port, address);
    if (CPS_TcpConnect() != 0) {
        http->result = DWC_HTTP_ERROR_CONNECT;
        CPS_SocRelease();
        CPS_SocUnRegister();
        return;
    }
    request = http->request.buffer;
    count = (int)CPS_SocWrite((unsigned char *)request, Runtime_GetStringLength(request));
    if (count <= 0) {
        http->result = DWC_HTTP_ERROR_SEND;
    } else {
        Cps_FlushSocketWrite();
        if (DwcHttp_SleepUnlessCancelled(http) == 0) {
            http->result = DWC_HTTP_STOPPED;
        } else {
            reply->cur = reply->buffer;
            reply->end = reply->buffer + reply->size;
            start = OS_GetTick();
            for (;;) {
                if (gOwnIpAddress == 0) {
                    http->result = DWC_HTTP_ERROR_SEND;
                    goto closeSocket;
                }
                count = CPS_SocGetLength();
                if (count < 0) {
                    break;
                }
                if (count > 0) {
                    start = OS_GetTick();
                    src = CPS_SocRead(&count);
                    if (src == 0) {
                        break;
                    }
                    /* One byte stays free for the terminator. */
                    copySize = count < reply->end - 1 - reply->cur ? count :
                               reply->end - 1 - reply->cur;
                    MI_CpuCopyBytes(src, reply->cur, copySize);
                    reply->cur += copySize;
                    *reply->cur = 0;
                    if (headerParsed == 1) {
                        OS_LockMutex(&http->lengthMutex);
                        http->bodyLength += copySize;
                        OS_UnlockMutex(&http->lengthMutex);
                    } else {
                        headerParsed = DwcHttp_ParseHeaderLengths(http);
                    }
                    if ((unsigned int)count > (unsigned int)copySize) {
                        CPS_SocConsume(count);
                        break;
                    }
                    CPS_SocConsume(copySize);
                }
                if (http->contentLength >= 0 && http->bodyLength >= http->contentLength) {
                    break;
                }
                /* Milliseconds since the last data: 64 clocks a tick, 33514 clocks a ms. */
                if (_ll_udiv((OS_GetTick() - start) << 6, 33514) >
                    (unsigned long long)(long long)timeout) {
                    http->result = DWC_HTTP_ERROR_TIMEOUT;
                    goto closeSocket;
                }
                if (DwcHttp_SleepUnlessCancelled(http) == 0) {
                    http->result = DWC_HTTP_STOPPED;
                    goto closeSocket;
                }
            }
            CPS_TcpShutdown();
            CPS_TcpClose();
            CPS_SocRelease();
            CPS_SocUnRegister();
            http->result = DWC_HTTP_DONE;
            return;
        }
    }
closeSocket:
    CPS_TcpShutdown();
    CPS_TcpClose();
    CPS_SocRelease();
    CPS_SocUnRegister();
}
