/* How many received bytes wait to be read. With none it returns 0 if more can still come or there is
 * no socket, and -1 if the connection is not open. */
#include "game/secure_session.h"
#include "game/cps.h"

int CPS_SocGetLength(void) {
    CpsSocket *socket = gOsThreadInfo.current->socket;
    int length;

    if (socket != 0) {
        if (socket->useSsl != 0) {
            return CPSi_SslGetLength(socket);
        }
        length = socket->receiveLength;
        if (length != 0 || socket->state == CPS_STATE_ESTABLISHED ||
            socket->state == CPS_STATE_DATAGRAM || socket->state == CPS_STATE_PING) {
            return length;
        }
        return -1;
    }
    return 0;
}
