/* Moves received bytes into the current SSL record, or starts a new one, without waiting. A
 * complete record is processed. */
#include "../game/secure_session.h"
#include "../game/cps.h"

void try_fill_record(CpsSocket *socket) {
    CpsSsl *ssl = socket->ssl;
    int count;
    u8 *p;
    int complete;

    if (ssl->record == NULL) {
        if (socket->receiveLength < SSL_RECORD_HEADER_SIZE) {
            return;
        }
        p = CPSi_TcpReadRaw(&count, socket);
        count = (p[3] << 8) + p[4] + SSL_RECORD_HEADER_SIZE;
        if ((u32)count > 0x4805) {
            ssl->state = CPS_SSL_FAILED;
            return;
        }
        ssl->record = gCpsAlloc(count);
        if (ssl->record == NULL) {
            ssl->state = CPS_SSL_FAILED;
            return;
        }
        ssl->recordLength = count;
        ssl->recordPosition = 0;
        ssl->hasData = 0;
    } else {
        if (socket->receiveLength == 0) {
            return;
        }
    }
    p = CPSi_TcpReadRaw(&count, socket);
    if ((u32)count >= ssl->recordLength - ssl->recordPosition) {
        count = ssl->recordLength - ssl->recordPosition;
        complete = 1;
    } else {
        complete = 0;
    }
    MI_CpuCopyBytes(p, ssl->record + ssl->recordPosition, count);
    CPSi_SocConsumeRaw(count, socket);
    if (complete) {
        parse_record_in_buf(ssl, ssl->record);
        if (ssl->hasData == 0) {
            ssl->record = NULL;
        }
    } else {
        ssl->recordPosition = ssl->recordPosition + count;
    }
}
