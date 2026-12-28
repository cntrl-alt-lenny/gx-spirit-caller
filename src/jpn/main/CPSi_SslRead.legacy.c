/* Waits for application data. Returns the unread part of the current record and stores its size in
 * *length; NULL and a size of 0 on failure. */
#include "../game/cps.h"

u8 *CPSi_SslRead(int *length, CpsSocket *socket) {
    CpsSsl *ssl = socket->ssl;

    if (ssl->record != NULL && ssl->hasData == 0) {
        if (tcp_read_raw_nbytes(ssl->record + ssl->recordPosition,
                ssl->recordLength - ssl->recordPosition, socket) != 0) {
            gCpsFree(ssl->record);
            ssl->record = NULL;
            *length = 0;
            return NULL;
        }
        parse_record_in_buf(ssl, ssl->record);
        if (ssl->hasData == 0) {
            ssl->record = NULL;
        }
    }

    while (ssl->record == NULL) {
        int state = parse_record(socket);

        if (state == CPS_SSL_FAILED) {
            *length = 0;
            return NULL;
        }
    }

    *length = ssl->recordLength - ssl->recordPosition;
    return ssl->record + ssl->recordPosition;
}
