#include <nitro/cps_soc.h>
#include <nitro/mi.h>
#include <nitro/os_sync.h>
#include <nitro/os_time.h>
#include "../game/dwc_http.h"

#define DWC_HTTP_DEFAULT_TIMEOUT 60000
#define DWC_HTTP_ROOT_CA_COUNT 11

struct CpsSslPublicKey; /* game/cps.h */
extern struct CpsSslPublicKey *gDwcHttpRootKeys[]; /* public keys of the root authorities of https */
extern int gOwnIpAddress;
extern unsigned int DwcHttp_ClearErrorBit15(unsigned int errors, void *context, int certIndex);
extern int DwcHttp_ParseHeaderLengths(DwcHttp *http);
extern void Cps_FlushSocketWrite(void);
extern int CPS_SocGetLength(void);
extern unsigned int CPS_SocWrite(unsigned char *data, int size);
extern unsigned char *CPS_SocRead(int *length);
extern void CPS_TcpClose(void);
extern void CPS_TcpShutdown(void);
extern int CPS_TcpConnect(void);
extern void Cps_SetSocketEndpoints(int localPort, int port, int address);
extern void CPS_SetSsl(int enabled);
extern void CPS_SetRootCa(struct CpsSslPublicKey **rootCas, int count);
extern void MI_CpuCopyBytes(const void *src, void *dst, int size); /* copies bytes */
extern int Runtime_GetStringLength(const char *s);                         /* the length of a text */
extern unsigned long long _ll_udiv(unsigned long long a, unsigned long long b);

/* The request thread: connects, sends http->request and collects the reply in http->reply until
 * the body is as long as the header said, the connection ends or the buffer is full (the rest is
 * dropped). Leaves the outcome in http->result. */
void DwcHttp_RunRequestThread(DwcHttp *http) {
    int timeout = http->params.timeout;
    DwcHttpSocket *socket;
    DwcHttpSsl *ssl;
    DwcHttpBuffer *buf;
    int address;
    const char *request;
    int count;
    unsigned long long start;
    int n;
    unsigned char *src;
    int parsed;

    socket = &http->socket;
    ssl = &http->ssl;
    buf = &http->reply;
    parsed = 0;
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
            buf->cur = buf->buffer;
            buf->end = buf->buffer + buf->size;
            start = OS_GetTick();
            for (;;) {
                if (gOwnIpAddress == 0) {
                    http->result = DWC_HTTP_ERROR_SEND;
                    goto cleanup;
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
                    n = count < buf->end - 1 - buf->cur ? count : buf->end - 1 - buf->cur;
                    MI_CpuCopyBytes(src, buf->cur, n);
                    buf->cur += n;
                    *buf->cur = 0;
                    if (parsed == 1) {
                        OS_LockMutex(&http->lengthMutex);
                        http->bodyLength += n;
                        OS_UnlockMutex(&http->lengthMutex);
                    } else {
                        parsed = DwcHttp_ParseHeaderLengths(http);
                    }
                    if ((unsigned int)count > (unsigned int)n) {
                        CPS_SocConsume(count);
                        break;
                    }
                    CPS_SocConsume(n);
                }
                if (http->contentLength >= 0 && http->bodyLength >= http->contentLength) {
                    break;
                }
                /* Milliseconds since the last data: 64 clocks a tick, 33514 clocks a ms. */
                if (_ll_udiv((OS_GetTick() - start) << 6, 33514) >
                    (unsigned long long)(long long)timeout) {
                    http->result = DWC_HTTP_ERROR_TIMEOUT;
                    goto cleanup;
                }
                if (DwcHttp_SleepUnlessCancelled(http) == 0) {
                    http->result = DWC_HTTP_STOPPED;
                    goto cleanup;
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
cleanup:
    CPS_TcpShutdown();
    CPS_TcpClose();
    CPS_SocRelease();
    CPS_SocUnRegister();
}
