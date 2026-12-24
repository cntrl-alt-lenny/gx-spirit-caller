#include "ov004_wifi.h"

extern const char gOv004_WhRecvSizeText[];
extern const char gOv004_WhSendSizeText[];
extern const char gOv004_WhUnknownModeText[];
extern u16 WM_GetDispersionBeaconPeriod(void);

int Ov004_OpenWhParent(int mode, u16 groupId, u16 channel) {
    if (gOv004_WhWork->phase != 1) {
        func_02093b08();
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
    Ov004_SetWhState(3);
    gOv004_WhWork->host.groupNumber = groupId;
    gOv004_WhWork->host.radioChannel = channel;
    gOv004_WhWork->host.announceInterval = WM_GetDispersionBeaconPeriod();
    gOv004_WhWork->host.groupBytes = 0xd0;
    gOv004_WhWork->host.replyBytes = 0x44;
    gOv004_WhWork->host.unk10 = 2;
    gOv004_WhWork->host.unk16 = 0;
    gOv004_WhWork->host.unk12 = 0;
    gOv004_WhWork->host.unk0e = 1;
    gOv004_WhWork->host.includeKeys = mode == 2 ? 1 : 0;

    if (mode == 0 || mode == 2 || mode == 4) {
        return Ov004_SetWhParentParam();
    }
    if (gOv004_WhTrace != 0) {
        gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhUnknownModeText, mode);
    }
    return 0;
}
