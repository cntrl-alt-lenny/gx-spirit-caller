#include "../game/datagrams.h"

/* `callback` hears of consoles that want to connect; with null nobody can. */
void Gt2_SetConnectionListener(Gt2Socket *socket, Gt2ConnectAttemptCallback callback) {
    Gt2_SetIncomingCallback(socket, callback);
}
