#include <nitro/os_time.h>

#include "../game/dwc_match.h"

/* Sends a drop-a-player command and notes the time. DWC_CMD_DROP_PEER carries the player to
 * drop. */
int DwcMatch_SendTimedPeerCommand(int profileId, unsigned char command) {
    int value;
    int count;

    if (command == DWC_CMD_DROP_PEER) {
        value = DWC_MATCH->subjectProfileId;
        count = 1;
    } else {
        count = 0;
    }
    if (DwcMatch_CheckCommandResult(
            DwcMatch_SendMatchCommand(command, profileId, 0, 0, &value, count)) != 0) {
        return 0;
    }
    {
        DwcMatchWork *work = DWC_MATCH;
        work->commandTick = OS_GetTick();
    }
    return 1;
}
