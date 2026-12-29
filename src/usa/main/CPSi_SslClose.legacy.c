#include "../game/secure_session.h"
#include "../game/cps.h"

void CPSi_SslClose(CpsSocket *socket) {
    CpsSsl *ssl = socket->ssl;
    ssl->state = CPS_SSL_NONE;
    if (ssl->record != 0) {
        gCpsFree(ssl->record);
    }
    ssl->record = 0;
}
