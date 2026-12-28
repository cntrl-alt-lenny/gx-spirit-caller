/* gWhEventNames (108 bytes = 27 pointers). */

extern char gWhEventNameParentStart;
extern char gWhEventNameNotAvailable;
extern char gWhEventName_BeaconSent;
extern char gWhEventNameScanStart;
extern char gWhEventName_ParentNotFound;
extern char gWhEventNameParentFound;
extern char gWhEventNameConnectStart;
extern char gWhEventNameConnected;
extern char gWhEventNameBeaconLost;
extern char gWhEventDisconnectedName;
extern char gWhEventNameMpStart;
extern char gWhEventNameMpEndInd;
extern char gWhEventMpIndName;
extern char gWhEventNameMpackInd;
extern char gWhEventNameDcfStart;
extern char gWhEventNameDcfInd;
extern char gWhEventNameBeaconRecv;
extern char gWhEventNameDisassociate;
extern char gWhEventName_Reassociate;
extern char gWhEventNameAuthenticate;
extern char gWhEventNamePortSend;
extern char gWhEventPortRecvName;
extern char gWhEventFifoErrorName;
extern char gWhEventNameInformation;
extern char gWhEventNameUnknown;
extern char gWhEventName_PortInit;
extern char gWhEventNameDisconnectedFromMyself;

void *gWhEventNames[27] = {
    &gWhEventNameParentStart,
    &gWhEventNameNotAvailable,
    &gWhEventName_BeaconSent,
    &gWhEventNameScanStart,
    &gWhEventName_ParentNotFound,
    &gWhEventNameParentFound,
    &gWhEventNameConnectStart,
    &gWhEventNameConnected,
    &gWhEventNameBeaconLost,
    &gWhEventDisconnectedName,
    &gWhEventNameMpStart,
    &gWhEventNameMpEndInd,
    &gWhEventMpIndName,
    &gWhEventNameMpackInd,
    &gWhEventNameDcfStart,
    &gWhEventNameDcfInd,
    &gWhEventNameBeaconRecv,
    &gWhEventNameDisassociate,
    &gWhEventName_Reassociate,
    &gWhEventNameAuthenticate,
    &gWhEventNamePortSend,
    &gWhEventPortRecvName,
    &gWhEventFifoErrorName,
    &gWhEventNameInformation,
    &gWhEventNameUnknown,
    &gWhEventName_PortInit,
    &gWhEventNameDisconnectedFromMyself,
};
