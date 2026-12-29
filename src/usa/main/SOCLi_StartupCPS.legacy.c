#include "../game/socket_service.h"
#include <game/sockets.h>
#include <nitro/mi.h>

extern void CPSi_RecvCallbackFunc(void *source, void *destination, unsigned char *packet,
                                  unsigned int size);
extern void CPS_SetThreadPriority(unsigned int priority);
extern void CPS_SetScavengerCallback(void *p);
extern void CPS_Startup(CpsSettings *p);
extern void WCM_SetRecvDCFCallback(void (*callback)(void *, void *, unsigned char *, unsigned int));

/* Allocate a receive buffer only when the caller has not supplied one. */
void SOCLi_StartupCPS(void) {
    CpsSettings *settings = &gSOCLi_CpsSettings;
    SoclConfig *config = gSoclConfig;
    int mtu, streamBufferSize;
    unsigned int priority;

    MI_CpuFill8(settings, 0, sizeof(CpsSettings));
    settings->alloc = config->alloc;
    settings->free = config->free;
    settings->linkIsOn = SOCL_LinkIsOn;
    settings->seed = 0;
    settings->pollSleepTime = gSoclPollSleepTime;
    if (config->receiveBufferSize) {
        settings->receiveBufferSize = config->receiveBufferSize;
    } else {
        settings->receiveBufferSize = 0x4000;
    }
    if (config->receiveBuffer) {
        settings->receiveBuffer = config->receiveBuffer;
    } else {
        settings->receiveBuffer = gSoclConfig->alloc(settings->receiveBufferSize);
    }
    mtu = config->unk30;
    streamBufferSize = config->streamRecvBufferSize;
    if (!mtu) {
        mtu = 576;
    }
    if (!streamBufferSize) {
        streamBufferSize = 4288;
    }
    settings->mss = mtu - 40; /* less the IP and TCP headers */
    gSoclSocketConfig.recvBufferSize = streamBufferSize;
    gSoclSocketConfig.consumeLimit = streamBufferSize / 2;
    gOwnIpAddress = 0;
    if (config->useDhcp) {
        gSOCLi_DhcpState = 1;
        settings->mode = 0;
        settings->notify = SOCLi_DhcpTimeout;
        settings->requestedIpAddress = gSoclSavedIpAddress;
    } else {
        gSOCLi_DhcpState = 0;
        settings->mode = 1;
        settings->notify = SOCLi_SetMyIP;
    }
    priority = config->unk2c; /* the thread priority */
    if (!priority) {
        priority = 11;
    }
    CPS_SetThreadPriority(priority);
    WCM_SetRecvDCFCallback(CPSi_RecvCallbackFunc);
    CPS_SetScavengerCallback(SOCLi_TrashSocket);
    CPS_Startup(settings);
}
