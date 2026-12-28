/* gWh_StateNames (44 bytes = 11 pointers). */

extern char gWhStateName_Stop;
extern char gWhStateNameIdle;
extern char gWhStateNameScanning;
extern char gWhStateNameBusy;
extern char gWhStateNameConnected;
extern char gWhStateNameDataSharing;
extern char gWhStateNameKeySharing;
extern char gWhSysStateMeasureChannelName;
extern char gWhSysStateConnectFailName;
extern char gWhSysStateErrorName;
extern char gWhStateNameFatal;

void *gWh_StateNames[11] = {
    &gWhStateName_Stop,
    &gWhStateNameIdle,
    &gWhStateNameScanning,
    &gWhStateNameBusy,
    &gWhStateNameConnected,
    &gWhStateNameDataSharing,
    &gWhStateNameKeySharing,
    &gWhSysStateMeasureChannelName,
    &gWhSysStateConnectFailName,
    &gWhSysStateErrorName,
    &gWhStateNameFatal,
};
