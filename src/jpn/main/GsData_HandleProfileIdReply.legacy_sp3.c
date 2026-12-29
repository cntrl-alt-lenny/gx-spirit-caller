#include "../game/gs_data.h"
#include <runtime/stdio.h>

#include "../game/datagrams.h"

extern char gGsDataLidKey[];        /* "lid" */
extern char gGsDataGetPidrKey[];        /* "getpidr" */

/* The reply to a request for a profile id: the id, or a number below 1 if there is none. */
void GsData_HandleProfileIdReply(void *reply, int unused1) {
    int profileId = atol(GsData_GetReplyField(reply, gGsDataGetPidrKey));
    int localId = atol(GsData_GetReplyField(reply, gGsDataLidKey));
    int index = GsData_FindRequest(DATA_REQUEST_PROFILE_ID, localId, 0);
    GsDataRequest *request;

    if (index == -1) {
        return;
    }

    request = DArray_GetItem(gGsDataRequests, index);
    request->profileId = profileId;
    GsData_CompleteRequest(index, profileId > 0, 0, 0, 0);
}
