#include <runtime/string.h>
#include "../game/buddy_service.h"

typedef struct {
    int profileId;
    int status;
    char statusString[GP_STATUS_SIZE];
    char locationString[GP_STATUS_SIZE];
    unsigned int address;
    int port;
} GpBuddyStatus;    /* 0x210 bytes */

extern char gGpInvalidStatusError[], gGpInvalidIndexError[], gGpBuddyStatusAssertText[], gGpFileName[];

int Gp_GetBuddyStatus(GpConnection **connection, int index, GpBuddyStatus *out) {
    GpConnection *c;
    GpProfile *profile;
    GpBuddy *buddy;
    int count;

    if (connection == 0 || (c = *connection) == 0) {
        return GP_INVALID_CALL;
    }
    if (c->isIdle != 0) {
        memset(out, 0, sizeof(GpBuddyStatus));
        return GP_NO_ERROR;
    }
    if (out == 0) {
        Gpi_SetErrorString(connection, gGpInvalidStatusError);
        return GP_INVALID_CALL;
    }
    count = c->profileList.numBuddies;
    if (index < 0 || index >= count) {
        Gpi_SetErrorString(connection, gGpInvalidIndexError);
        return GP_INVALID_CALL;
    }
    profile = Gpi_FindBuddyByIndex(connection, index);
    if (profile == 0) {
        Gpi_SetErrorString(connection, gGpInvalidIndexError);
        return GP_INVALID_CALL;
    }
    buddy = profile->buddy;
    if (buddy == 0) {
        Assert_Fail(gGpBuddyStatusAssertText, gGpFileName, 0, 0x5cf);
    }
    out->profileId = profile->profileId;
    out->status = buddy->status;
    /* A bug of the original: a missing text is written to, instead of the one in `out`. */
    if (buddy->statusString == 0) {
        *buddy->statusString = 0;
    } else {
        Gpi_CopyString(out->statusString, buddy->statusString, GP_STATUS_SIZE);
    }
    if (buddy->locationString == 0) {
        *buddy->locationString = 0;
    } else {
        Gpi_CopyString(out->locationString, buddy->locationString, GP_STATUS_SIZE);
    }
    out->address = buddy->address;
    out->port = buddy->port;
    return GP_NO_ERROR;
}
