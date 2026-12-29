#include "../game/cps_data.h"
#include "../game/data_strings.h"

/* Sends an Ethernet frame by radio. `data` is put behind the first `size` bytes, unless it is there
 * already. The source address gives way to the 6 bytes that go before the type in a wireless
 * frame. */
#include "../game/cps.h"

extern int WCM_SendDCFData(void *address, void *src, int size);

void send_packet(void *frame, int size, void *data, int dataSize) {
    if ((u8 *)frame + size != data) {
        MI_CpuCopyBytes(data, (u8 *)frame + size, dataSize);
    }
    MI_CpuCopyBytes(gLlcSnapIpHeader, (u8 *)frame + CPS_MAC_SIZE, 6);
    gCpsSendFailed = (WCM_SendDCFData(frame, (u8 *)frame + CPS_MAC_SIZE, size + dataSize - 6) < 0) ? 1 : 0;
}
