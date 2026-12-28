#include "../game/buddy_service.h"

extern char gGpiInvalidProfileError[], gGpiDeleteBuddyTag[], gGpiSessionKeyTag[], gGpiDeleteProfileIdKey[];
extern char gGpiBuddyFinalKey[], gGpiBuddyIndexAssertText[], gGpiBuddyFileName[], gGpiNumBuddiesAssertText[];
extern int Gpi_ShiftBuddyIndex(GpConnection **connection, GpProfile *profile, void *arg);

/* Sends the request that deletes a buddy and forgets what is stored about them as one. */
int Gpi_DeleteBuddy(GpConnection **connection, int profileId) {
    int index;
    GpConnection *c = *connection;
    GpProfile *profile[2];      /* two words, for the stack */

    if (!Gpi_FindProfile(connection, profileId, &profile[0])) {
        Gpi_SetErrorString(connection, gGpiInvalidProfileError);
        return GP_INVALID_CALL;
    }
    Gpi_AppendString(connection, &c->outputBuffer, gGpiDeleteBuddyTag);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiSessionKeyTag);
    Gpi_AppendInt(connection, &c->outputBuffer, c->sessionKey);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiDeleteProfileIdKey);
    Gpi_AppendInt(connection, &c->outputBuffer, profile[0]->profileId);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiBuddyFinalKey);
    if (profile[0]->buddy != 0) {
        index = profile[0]->buddy->index;
        if (index < 0) {
            Assert_Fail(gGpiBuddyIndexAssertText, gGpiBuddyFileName, 0, 0x1fd);
        }
        GsMem_Free(profile[0]->buddy->statusString);
        profile[0]->buddy->statusString = 0;
        GsMem_Free(profile[0]->buddy->locationString);
        profile[0]->buddy->locationString = 0;
        GsMem_Free(profile[0]->buddy);
        profile[0]->buddy = 0;
        if (Gpi_IsProfileUnused(profile[0])) {
            Gpi_RemoveProfile(connection, profile[0]);
        }
        c->profileList.numBuddies--;
        /* The original reads the count again. */
        if (*(volatile int *)&c->profileList.numBuddies < 0) {
            Assert_Fail(gGpiNumBuddiesAssertText, gGpiBuddyFileName, 0, 0x204);
        }
        Gpi_VisitProfiles(connection, Gpi_ShiftBuddyIndex, (void *)index);
    }
    return GP_NO_ERROR;
}
