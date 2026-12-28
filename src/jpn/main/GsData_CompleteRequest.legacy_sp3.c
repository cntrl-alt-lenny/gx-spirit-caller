#include "../game/datagrams.h"

/* Calls the function of a request, if it has one, and removes the request. */
void GsData_CompleteRequest(int index, int result, int modified, char *data, int size) {
    GsDataRequest *request;

    if (index < 0) {
        return;
    }
    if (index >= DArray_GetCount(gGsDataRequests)) {
        return;
    }
    request = DArray_GetItem(gGsDataRequests, index);
    if (request->callback.auth != 0) {
        switch (request->type) {
        case DATA_REQUEST_AUTH:
            request->callback.auth(request->localId, request->profileId, result, data,
                                   request->user);
            break;
        case DATA_REQUEST_GET:
            request->callback.get(request->localId, request->profileId, request->unk0c,
                                  request->unk10, result, modified, data, size, request->user);
            break;
        case DATA_REQUEST_SET:
            request->callback.set(request->localId, request->profileId, request->unk0c,
                                  request->unk10, result, modified, request->user);
            break;
        case DATA_REQUEST_PROFILE_ID:
            request->callback.profileId(request->localId, request->profileId, result,
                                        request->user);
            break;
        }
    }
    DArray_DeleteItem(gGsDataRequests, index);
}
