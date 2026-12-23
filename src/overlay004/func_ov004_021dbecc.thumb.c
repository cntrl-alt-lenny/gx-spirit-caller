#pragma thumb on
#include "ov004_aoss.h"
/* Starts the socket library with a fixed address and waits until it is up. */
typedef struct {
    int unk0;
    void *alloc;
    void *free;
    int useDhcp;
    u32 address;
    u32 netmask;
    u32 gateway;
} SocketConfig;
extern SocketConfig data_ov004_0220a2a0;
extern int data_0219ef1c;       /* the address in use, 0 until the start */
extern int func_0206e7bc(SocketConfig *config);
extern void func_02091768(u32 milliseconds);
int func_ov004_021dbecc(u32 address, u32 netmask, u32 gateway) {
    data_ov004_0220a2a0.address = func_ov004_021dbd84(address);
    data_ov004_0220a2a0.netmask = func_ov004_021dbd84(netmask);
    data_ov004_0220a2a0.gateway = func_ov004_021dbd84(gateway);
    if (func_0206e7bc(&data_ov004_0220a2a0) < 0) return -1;
    while (data_0219ef1c == 0)
        func_02091768(100);
    return 0;
}
