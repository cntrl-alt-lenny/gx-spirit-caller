#include "../game/cps.h"

extern void try_fill_record(CpsSocket *a0);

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
    if (ctx->record != 0) {
        goto ret0;
    }
    if (connection->state != 4) {
        goto retm1;
    }
    if (ctx->state != 9) {
        goto ret0;
    }
retm1:
    return -1;
ret0:
    return 0;
}
