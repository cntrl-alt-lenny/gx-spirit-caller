/* CPS_SocGetLength: status of the connection held by gOsThreadInfo. */
#include "../game/secure_session.h"
#include "../game/cps.h"

int CPS_SocGetLength(void) {
    CpsSocket *c = gOsThreadInfo.current->socket;
    int r;

    if (c != 0) {
        if (c->useSsl != 0) {
            return CPSi_SslGetLength(c);
        }
        r = c->receiveLength;
        if (r != 0 || c->state == 4 || (unsigned char)(c->state + 246) <= 1) {
            return r;
        }
        return -1;
    }
    return 0;
}
