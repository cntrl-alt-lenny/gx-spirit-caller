#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"
extern char gGpiDisconnectedError[];
extern char gGpInvalidMessageError[];

int Gp_SendBuddyMessage(GpConnection **connection, int profileId, char *text) {
    GpConnection *state;

    if (connection == 0 || (state = *connection) == 0) {
        return GP_INVALID_CALL;
    }
    if (state->isIdle != 0) {
        return GP_NO_ERROR;
    }
    if (state->connectState == GPI_DISCONNECTED) {
        Gpi_SetErrorString(connection, gGpiDisconnectedError);
        return GP_INVALID_CALL;
    }
    if (text == 0) {
        Gpi_SetErrorString(connection, gGpInvalidMessageError);
        return GP_INVALID_CALL;
    }
    return Gpi_RouteBuddyMessage(connection, profileId, BUDDY_MESSAGE_TEXT, text);
}
