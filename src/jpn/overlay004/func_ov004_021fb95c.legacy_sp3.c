#include "ov004_wifi.h"

extern const char data_ov004_0220b0f4[];
extern const char data_ov004_0220b10c[];
extern const char data_ov004_0220b124[];
extern unsigned short WM_GetDispersionBeaconPeriod(void);

int func_ov004_021fb95c(int mode, u16 groupId, u16 channel) {
    if (data_ov004_02293a08->state != 1) {
        func_02093b08();
    }

    data_ov004_02293a08->recvBufferSize = 0x180;
    data_ov004_02293a08->sendBufferSize = 0xe0;
    if (data_ov004_02293a04 != 0) {
        data_ov004_02293a04(0x8000000, data_ov004_0220b0f4, data_ov004_02293a08->recvBufferSize);
    }
    if (data_ov004_02293a04 != 0) {
        data_ov004_02293a04(0x8000000, data_ov004_0220b10c, data_ov004_02293a08->sendBufferSize);
    }

    data_ov004_02293a08->mode = mode;
    func_ov004_021fc9d0(3);
    data_ov004_02293a08->parentParam.tgid = groupId;
    data_ov004_02293a08->parentParam.channel = channel;
    data_ov004_02293a08->parentParam.beaconPeriod = WM_GetDispersionBeaconPeriod();
    data_ov004_02293a08->parentParam.parentMaxSize = 0xd0;
    data_ov004_02293a08->parentParam.childMaxSize = 0x44;
    data_ov004_02293a08->parentParam.maxEntry = 2;
    data_ov004_02293a08->parentParam.continuousFlag = 0;
    data_ov004_02293a08->parentParam.multiBootFlag = 0;
    data_ov004_02293a08->parentParam.entryFlag = 1;
    data_ov004_02293a08->parentParam.keySharingFlag = mode == 2 ? 1 : 0;

    if (mode == 0 || mode == 2 || mode == 4) {
        return func_ov004_021fc960();
    }
    if (data_ov004_02293a04 != 0) {
        data_ov004_02293a04(0x8000000, data_ov004_0220b124, mode);
    }
    return 0;
}
