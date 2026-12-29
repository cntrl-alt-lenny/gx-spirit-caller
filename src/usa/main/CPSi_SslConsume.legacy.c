/* CPSi_SslConsume: consume n bytes of the record that is being read, or when n
 * reaches the end, free the record. */
#include "../game/secure_session.h"
#include "../game/cps.h"

void CPSi_SslConsume(unsigned int n, CpsSocket *socket) {
    CpsSsl *ssl = socket->ssl;
    if (n >= ssl->recordLength - ssl->recordPosition) {
        if (ssl->record != 0) {
            gCpsFree(ssl->record);
        }
        ssl->record = 0;
    } else {
        ssl->recordPosition = ssl->recordPosition + n;
    }
}
