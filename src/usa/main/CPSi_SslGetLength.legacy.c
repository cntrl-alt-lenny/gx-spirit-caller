#include "../game/secure_session.h"
#include "../game/cps.h"

int CPSi_SslGetLength(CpsSocket *connection) {
    CpsSsl *ctx = connection->ssl;
    if (ctx->record == 0 || ctx->hasData == 0) {
        try_fill_record(connection);
    }
    if (ctx->record != 0) {
        if (ctx->hasData != 0) {
            return ctx->recordLength - ctx->recordPosition;
        }
    }
    if (ctx->record == 0 &&
        (connection->state != CPS_STATE_ESTABLISHED || ctx->state == CPS_SSL_FAILED)) {
        return -1;
    }
    return 0;
}
