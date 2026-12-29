#include <game/sockets.h>
#include <nitro/mi.h>

/* What CPS_Startup is given. */
typedef struct CpsSettings {
    int mode; /* 1 when the address is set by hand, 0 with DHCP */
    void *(*alloc)(unsigned int size);
    void (*free)(void *block);
    void (*notify)(void); /* 0x0c */
    int (*linkIsOn)(void);
    unsigned long long seed; /* 0x14: of the random numbers; 0 takes the tick count */
    void *receiveBuffer;
    unsigned int receiveBufferSize; /* 0x20 */
    unsigned int mss;
    int requestedIpAddress; /* 0x28: asked of the DHCP server */
    int pollSleepTime;
} CpsSettings;

extern CpsSettings gSOCLi_CpsSettings;
extern int gSoclPollSleepTime, gSoclSavedIpAddress, gSOCLi_DhcpState;
extern int SOCL_LinkIsOn(void);
extern void SOCLi_DhcpTimeout(void);
extern void SOCLi_SetMyIP(void);
extern void SOCLi_TrashSocket(void);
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
