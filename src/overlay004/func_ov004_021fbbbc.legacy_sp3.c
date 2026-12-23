#include "ov004_wifi.h"

extern const char data_ov004_0220b354[];
extern const char data_ov004_0220b36c[];
extern const char data_ov004_0220b384[];
extern unsigned short WM_GetDispersionBeaconPeriod(void);

int func_ov004_021fbbbc(int mode, u16 groupId, u16 channel) {
    if (data_ov004_02293c68->state != 1) {
        func_02093bfc();
    }

    data_ov004_02293c68->recvBufferSize = 0x180;
    data_ov004_02293c68->sendBufferSize = 0xe0;
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b354, data_ov004_02293c68->recvBufferSize);
    }
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b36c, data_ov004_02293c68->sendBufferSize);
    }

    data_ov004_02293c68->mode = mode;
    func_ov004_021fcc30(3);
    data_ov004_02293c68->parentParam.tgid = groupId;
    data_ov004_02293c68->parentParam.channel = channel;
    data_ov004_02293c68->parentParam.beaconPeriod = WM_GetDispersionBeaconPeriod();
    data_ov004_02293c68->parentParam.parentMaxSize = 0xd0;
    data_ov004_02293c68->parentParam.childMaxSize = 0x44;
    data_ov004_02293c68->parentParam.maxEntry = 2;
    data_ov004_02293c68->parentParam.continuousFlag = 0;
    data_ov004_02293c68->parentParam.multiBootFlag = 0;
    data_ov004_02293c68->parentParam.entryFlag = 1;
    data_ov004_02293c68->parentParam.keySharingFlag = mode == 2 ? 1 : 0;

    if (mode == 0 || mode == 2 || mode == 4) {
        return func_ov004_021fcbc0();
    }
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b384, mode);
    }
    return 0;
}
