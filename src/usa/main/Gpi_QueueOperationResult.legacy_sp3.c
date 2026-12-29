#include <runtime/string.h>
#include "../game/buddy_service.h"

extern char gGpiInvalidOperationTypeAssertText[], gGpiOperationFileName[], gGpiOperationOutOfMemoryText[];
extern char gGpiOperationConnectionAssertText[], gGpiOperationConnectionValueAssertText[], gGpiOperationAssertText[];

#define ALLOCATE_REPLY(reply, size) { \
    reply = GsMem_Alloc(size); \
    if (!reply) { \
        Gpi_SetErrorString(connection, gGpiOperationOutOfMemoryText); \
        return GP_OUT_OF_MEMORY; \
    } \
}
#define QUEUE_REPLY(reply) { \
    result = Gpi_QueueCallback(connection, callback, reply, operation, CALLBACK_PLAIN); \
    if (result) { \
        return result; \
    } \
}
/* The original clears these small answers byte by byte. */
#define CLEAR_4_BYTES(bytes) { \
    (bytes)[0] = 0; \
    (bytes)[1] = 0; \
    (bytes)[2] = 0; \
    (bytes)[3] = 0; \
}

/* For an operation that failed: queues an answer with its result for the game. The answer's type
 * follows the operation type; every search gets a GpProfileSearchReply. A login that failed with
 * error 0x201 also gets a profile id. */
int Gpi_QueueOperationResult(GpConnection **connection, GpOperation *operation) {
    GpConnection *c = *connection;
    GpCallback callback;
    int result;

    if (!connection) {
        Assert_Fail(gGpiOperationConnectionAssertText, gGpiOperationFileName, 0, 0x22);
    }
    if (!*connection) {
        Assert_Fail(gGpiOperationConnectionValueAssertText, gGpiOperationFileName, 0, 0x23);
    }
    if (!operation) {
        Assert_Fail(gGpiOperationAssertText, gGpiOperationFileName, 0, 0x24);
    }
    callback = operation->callback;
    if (callback.function) {
        switch (operation->type) {
        case OPERATION_LOGIN: {
            GpLoginReply *reply;

            ALLOCATE_REPLY(reply, sizeof(GpLoginReply))
            memset(reply, 0, sizeof(GpLoginReply));
            reply->result = operation->result;
            /* This error comes with a profile id: see Gpi_HandleLoginReply. */
            if (c->errorCode == 0x201) {
                reply->profileId = c->profileId;
                c->profileId = 0;
            }
            QUEUE_REPLY(reply)
            break;
        }
        case OPERATION_NEW_PROFILE: {
            GpNewProfileReply *reply;

            ALLOCATE_REPLY(reply, sizeof(GpNewProfileReply))
            CLEAR_4_BYTES((char *)reply)
            CLEAR_4_BYTES((char *)reply + 4)
            reply->result = operation->result;
            QUEUE_REPLY(reply)
            break;
        }
        case OPERATION_GET_PROFILE: {
            GpProfileReply *reply;

            ALLOCATE_REPLY(reply, sizeof(GpProfileReply))
            memset(reply, 0, sizeof(GpProfileReply));
            reply->result = operation->result;
            QUEUE_REPLY(reply)
            break;
        }
        case OPERATION_SEARCH: {
            GpProfileSearchReply *reply;

            ALLOCATE_REPLY(reply, sizeof(GpProfileSearchReply))
            __builtin__clear(reply, sizeof(GpProfileSearchReply));
            reply->result = operation->result;
            reply->matches = 0;
            QUEUE_REPLY(reply)
            break;
        }
        case OPERATION_4: {
            int *reply;

            ALLOCATE_REPLY(reply, sizeof(int))
            CLEAR_4_BYTES((char *)reply)
            *reply = operation->result;
            QUEUE_REPLY(reply)
            break;
        }
        default:
            Assert_Fail(gGpiInvalidOperationTypeAssertText, gGpiOperationFileName, 0, 0x6b);
            break;
        }
    }
    return GP_NO_ERROR;
}
