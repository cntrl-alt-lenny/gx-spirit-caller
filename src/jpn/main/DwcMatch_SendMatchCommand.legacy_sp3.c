#include <nitro/mi.h>
#include <nitro/os_format.h>
#include <nitro/os_time.h>

#include "../game/dwc_match.h"

extern int DwcMatch_SendBuddyCommand(void *gpConnection, int command, int profileId,
                                     char *message);
extern void MI_CpuCopyBytes(const void *source, void *destination, int size); /* copies bytes */
extern char gDwcMatchNumberFormat[]; /* "%u" */
extern char gDwcMatchNextNumberFormat[]; /* "/%u" */

/* Sends a match command through the server list or as a buddy message, and keeps the ones that
 * may have to be sent again. */
int DwcMatch_SendMatchCommand(unsigned char command, int profileId, int address, int port,
                              const int *values, int count) {
    char message[0x200];
    char number[0x10];
    int result;
    int length = 0;
    int i;
    DwcMatchWork *work;

    if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY ||
        ((DWC_MATCH->matchType == DWC_MATCH_JOIN || DWC_MATCH->relaxFriendChecks != 0) &&
         command == DWC_CMD_CONNECT_DIRECT)) {
        result = DwcMatch_SendServerCommand(command, address, port, values, count);
    } else {
        if (values != 0 && count != 0) {
            length = OS_SNPrintf(message, sizeof(message), gDwcMatchNumberFormat, values[0]);
            for (i = 1; i < count; i++) {
                int added = OS_SNPrintf(number, sizeof(number), gDwcMatchNextNumberFormat, values[i]);
                MI_CpuCopyBytes(number, message + length, added);
                length += added;
            }
        }
        message[length] = 0;
        result = DwcMatch_SendBuddyCommand(DWC_MATCH->gpConnection, command, profileId, message);
    }
    if (command == DWC_CMD_RESERVE_OK || command == DWC_CMD_CONNECT_DIRECT ||
        command == DWC_CMD_PEER_ENTRY || command == DWC_CMD_PEER_ENTRY_ACK) {
        DWC_MATCH->resend.command = command;
        DWC_MATCH->resend.port = port;
        DWC_MATCH->resend.address = address;
        DWC_MATCH->resend.profileId = profileId;
        DWC_MATCH->resend.count = count;
        work = DWC_MATCH;
        work->resend.tick = OS_GetTick();
        if (values != 0 && count != 0) {
            int *saved = DWC_MATCH->resend.values;
            Copy32(values, saved, count * sizeof(int));
        }
    }
    return result;
}
