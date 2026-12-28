#include "ov004_wifi.h"

extern const char gOv004_WhRecvSizeText[];
extern const char gOv004_WhSendSizeText[];
extern const char gOv004_WhUnknownModeText[];
extern u16 WM_GetDispersionBeaconPeriod(void);

int Ov004_OpenWhParent(int mode, u16 groupId, u16 channel) {
    if (gOv004_WhWork->phase != 1) {
        OS_HaltForever();
    }

    gOv004_WhWork->incomingBytes = 0x180;
    gOv004_WhWork->outgoingBytes = 0xe0;
    if (gOv004_WhTrace != 0) {
        gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhRecvSizeText, gOv004_WhWork->incomingBytes);
    }
    if (gOv004_WhTrace != 0) {
        gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhSendSizeText, gOv004_WhWork->outgoingBytes);
    }

    gOv004_WhWork->linkMode = mode;
    Ov004_SetWhState(RADIO_WAITING);
    gOv004_WhWork->host.groupId = groupId;
    gOv004_WhWork->host.channel = channel;
    gOv004_WhWork->host.beaconInterval = WM_GetDispersionBeaconPeriod();
    gOv004_WhWork->host.parentPacketSize = 0xd0;
    gOv004_WhWork->host.childPacketSize = 0x44;
    gOv004_WhWork->host.maxChildren = 2;
    gOv004_WhWork->host.unk16 = 0;
    gOv004_WhWork->host.unk12 = 0;
    gOv004_WhWork->host.openToChildren = 1;
    gOv004_WhWork->host.sharesKeys = mode == HOST_WITH_KEYS ? 1 : 0;

    if (mode == 0 || mode == HOST_WITH_KEYS || mode == HOST_WITH_PACKETS) {
        return Ov004_SetWhParentParam();
    }
    if (gOv004_WhTrace != 0) {
        gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhUnknownModeText, mode);
    }
    return 0;
}
