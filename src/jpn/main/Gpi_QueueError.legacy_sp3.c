#include "../game/buddy_service.h"

/* The answer for GP_CALLBACK_ERROR. */
typedef struct {
    int result;
    int errorCode;
    char *errorMessage;
    int fatal;
} ErrorReply;

extern char gGpiConnectionAssertText[], gGpiCallbackFileName[], gGpiAssertResultNotNoError[], gGpiFatalValueAssertText[];

/* Queues the call that tells the game of an error, if it has given a function for that. */
void Gpi_QueueError(GpConnection **connection, int result, int fatal) {
    GpConnection *c = *connection;
    GpCallback callback;
    ErrorReply *reply;

    if (c == 0) {
        Assert_Fail(gGpiConnectionAssertText, gGpiCallbackFileName, 0, 0x23);
    }
    if (result == GP_NO_ERROR) {
        Assert_Fail(gGpiAssertResultNotNoError, gGpiCallbackFileName, 0, 0x24);
    }
    if (fatal != GP_FATAL && fatal != GP_NON_FATAL) {
        Assert_Fail(gGpiFatalValueAssertText, gGpiCallbackFileName, 0, 0x25);
    }
    if (fatal == GP_FATAL) {
        c->hadFatalError = 1;
    }
    callback = c->callbacks[GP_CALLBACK_ERROR];
    if (callback.function == 0) {
        return;
    }
    reply = GsMem_Alloc(sizeof(ErrorReply));
    if (reply != 0) {
        reply->result = result;
        reply->fatal = fatal;
        reply->errorCode = c->errorCode;
        reply->errorMessage = c->errorMessage;
    }
    Gpi_QueueCallback(connection, callback, reply, 0, CALLBACK_ERROR);
}
