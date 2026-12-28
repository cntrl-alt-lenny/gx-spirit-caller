#include "../game/datagrams.h"

/* Sets the function that hears of consoles that want to connect. */
void Gt2_SetIncomingCallback(Gt2Socket *socket, Gt2ConnectAttemptCallback callback) {
    socket->connectAttempt = callback;
}
