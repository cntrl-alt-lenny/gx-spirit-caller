#include "../game/wh_names.h"

/* gWh_StateNames (44 bytes = 11 pointers). */

char *gWh_StateNames[11] = {
    gWhStateName_Stop,
    gWhStateNameIdle,
    gWhStateNameScanning,
    gWhStateNameBusy,
    gWhStateNameConnected,
    gWhStateNameDataSharing,
    gWhStateNameKeySharing,
    gWhSysStateMeasureChannelName,
    gWhSysStateConnectFailName,
    gWhSysStateErrorName,
    gWhStateNameFatal,
};
