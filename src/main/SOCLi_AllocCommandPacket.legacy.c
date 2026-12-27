/* SOCLi_AllocCommandPacket: out-param query OS_ReceiveMessage(&tbl, &out, a0); return out on
 * success else 0. Legacy 1.2/sp2p3. */
#include <nitro/os_sync.h>

extern char data_0219ed20[];

int SOCLi_AllocCommandPacket(int wait) {
    int local;

    if (OS_ReceiveMessage(data_0219ed20, &local, wait)) {
        return local;
    }
    return 0;
}
