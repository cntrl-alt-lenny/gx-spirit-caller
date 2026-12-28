#pragma thumb on
#include "ov004_aoss.h"

typedef struct {
    int unk0;
    void *alloc;
    void *free;
    int useDhcp;
    u32 address;
    u32 netmask;
    u32 gateway;
} SocketConfig;

extern SocketConfig gOv004_AossSocketConfig;
extern int gOwnIpAddress;       /* the address in use, 0 until the start */
extern int SOC_Startup(SocketConfig *config);
extern void OS_Sleep(u32 delay);

/* Starts the socket library with a fixed address and waits until it is up. */
int Ov004_StartAossSockets(u32 address, u32 netmask, u32 gateway) {
    gOv004_AossSocketConfig.address = Ov004_AossHtonl(address);
    gOv004_AossSocketConfig.netmask = Ov004_AossHtonl(netmask);
    gOv004_AossSocketConfig.gateway = Ov004_AossHtonl(gateway);
    if (SOC_Startup(&gOv004_AossSocketConfig) < 0) {
        return -1;
    }
    while (gOwnIpAddress == 0) {
        OS_Sleep(100);
    }
    return 0;
}
