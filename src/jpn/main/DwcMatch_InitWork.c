#include <nitro/mi.h>

#include "../game/dwc_match.h"

extern void DwcMatch_SetWork(void *work); /* sets what DwcMatch_GetWork returns */
extern void DwcMatch_ClearSearchKeys(void);

/* Sets up the matchmaking work area (sizeof(DwcMatchWork) bytes at `memory`). */
void DwcMatch_InitWork(void *memory, void *gpConnection, void **socket,
                       void *connectionCallbacks, const char *gameName, const char *secretKey,
                       const DwcRecord *friendList, int friendCount) {
    DwcMatch_SetWork(memory);
    DWC_MATCH->gpConnection = gpConnection;
    DWC_MATCH->socket = socket;
    DWC_MATCH->connectionCallbacks = connectionCallbacks;
    DWC_MATCH->report = 0;
    DWC_MATCH->publicAddress = 0;
    DWC_MATCH->publicPort = 0;
    DWC_MATCH->browser = 0;
    DwcMatch_SetState(DWC_STATE_NONE);
    DWC_MATCH->unk0f = 0;
    DWC_MATCH->unk19 = 0;
    DWC_MATCH->unk1af = 0;
    DWC_MATCH->unk1b6 = 0;
    DWC_MATCH->friendMask = 0;
    DWC_MATCH->ownProfileId = 0;
    DWC_MATCH->gameName = gameName;
    DWC_MATCH->secretKey = secretKey;
    DWC_MATCH->friendList = friendList;
    DWC_MATCH->friendCount = friendCount;
    MI_CpuFill8(DWC_MATCH->listedFriends, 0, sizeof(DWC_MATCH->listedFriends));
    DWC_MATCH->listedFriendCount = 0;
    DWC_MATCH->matchedCallback = 0;
    DWC_MATCH->matchedArg = 0;
    DWC_MATCH->evaluateCallback = 0;
    DWC_MATCH->evaluateArg = 0;
    DWC_MATCH->closedCallback = 0;
    DWC_MATCH->closedArg = 0;
    DwcMatch_ClearSearchKeys();
    gDwcMatchOnce.isEnabled = 0;
    gDwcMatchOnce.isDone = 0;
    gDwcMatchOnce.unk2 = 0;
    DwcMatch_ResetMatch(0);
}
