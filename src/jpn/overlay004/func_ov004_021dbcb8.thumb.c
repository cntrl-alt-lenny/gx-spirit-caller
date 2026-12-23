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
extern SocketConfig data_ov004_0220a040;
extern int data_0219ee3c;       /* the address in use, 0 until the start */
extern int func_0206e748(SocketConfig *config);
extern void func_02091680(u32 milliseconds);
int func_ov004_021dbcb8(u32 address, u32 netmask, u32 gateway) {
    data_ov004_0220a040.address = func_ov004_021dbb70(address);
    data_ov004_0220a040.netmask = func_ov004_021dbb70(netmask);
    data_ov004_0220a040.gateway = func_ov004_021dbb70(gateway);
    if (func_0206e748(&data_ov004_0220a040) < 0) return -1;
    while (data_0219ee3c == 0)
        func_02091680(100);
    return 0;
}
