#include "../game/wh_names.h"

/* gWhEventNames (108 bytes = 27 pointers). */

char *gWhEventNames[27] = {
    gWhEventNameParentStart,
    gWhEventNameNotAvailable,
    gWhEventName_BeaconSent,
    gWhEventNameScanStart,
    gWhEventName_ParentNotFound,
    gWhEventNameParentFound,
    gWhEventNameConnectStart,
    gWhEventNameConnected,
    gWhEventNameBeaconLost,
    gWhEventDisconnectedName,
    gWhEventNameMpStart,
    gWhEventNameMpEndInd,
    gWhEventMpIndName,
    gWhEventNameMpackInd,
    gWhEventNameDcfStart,
    gWhEventNameDcfInd,
    gWhEventNameBeaconRecv,
    gWhEventNameDisassociate,
    gWhEventName_Reassociate,
    gWhEventNameAuthenticate,
    gWhEventNamePortSend,
    gWhEventPortRecvName,
    gWhEventFifoErrorName,
    gWhEventNameInformation,
    gWhEventNameUnknown,
    gWhEventName_PortInit,
    gWhEventNameDisconnectedFromMyself,
};
