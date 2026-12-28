#include "../game/buddy_service.h"

extern char gGpiProfileOutOfMemoryText[];

/* Asks for a profile; the callback gets a GpProfileReply. With `useStored` 1, keepProfiles set and
 * a callback, the answer for a profile whose info is stored is queued without asking the server. */
int Gpi_RequestProfileInfo(GpConnection **connection, int profileId, int useStored, int wait,
                           GpCallbackFunction callback, void *user) {
    GpConnection *c = *connection;
    GpProfile *profile;
    GpOperation *operation = 0;
    GpCallback call;
    GpProfileReply *reply;
    int isStoredAllowed = useStored == 1;
    int result;
    int id;

    if (c->keepProfiles == 0) {
        isStoredAllowed = 0;
    }
    if (callback != 0 && isStoredAllowed != 0 &&
        Gpi_FindProfile(connection, profileId, &profile) != 0 && profile->info != 0) {
        reply = (GpProfileReply *)GsMem_Alloc(sizeof(GpProfileReply));
        if (reply == 0) {
            Gpi_SetErrorString(connection, gGpiProfileOutOfMemoryText);
            return GP_OUT_OF_MEMORY;
        }
        Gpi_CopyProfileInfo(profile->info, reply);
        reply->result = GP_NO_ERROR;
        reply->profileId = profileId;
        call.function = callback;
        call.user = user;
        result = Gpi_AddOperation(connection, OPERATION_GET_PROFILE, 0, &operation, 1, callback,
                                  user);
        if (result != 0) {
            return result;
        }
        id = operation->id;
        result = Gpi_QueueCallback(connection, call, reply, operation, CALLBACK_PLAIN);
        if (result != 0) {
            return result;
        }
        Gpi_RemoveOperation(connection, operation);
    } else {
        result = Gpi_AddOperation(connection, OPERATION_GET_PROFILE, 0, &operation, wait, callback,
                                  user);
        if (result != 0) {
            return result;
        }
        id = operation->id;
        result = Gpi_AppendProfileRequest(connection, profileId, id);
        if (result != 0) {
            return result;
        }
    }
    if (wait != 0) {
        result = Gpi_ProcessConnection(connection, id);
        if (result != 0) {
            return result;
        }
    }
    return GP_NO_ERROR;
}
