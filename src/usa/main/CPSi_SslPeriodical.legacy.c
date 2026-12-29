/* Drops cached sessions whose tick is more than 957 old, and closes connections that wait for
 * data with the handshake unfinished more than 239 ticks after the SYN. `now` is
 * OS_GetTick() >> 16. */
#include "../game/secure_session.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include "../game/cps.h"

void CPSi_SslPeriodical(int now) {
    int i;
    CpsSslSession *session;
    OSThread *thread;
    int irq = OS_DisableIrq();

    for (i = 0, session = gSslSessionCache; i < CPS_SSL_SESSION_COUNT; i++, session++) {
        if (session->used && now - (int)session->tick > 957) {
            session->used = 0;
        }
    }
    OS_RestoreIrq(irq);
    for (thread = gOsThreadInfo.list; thread != NULL; thread = thread->nextInList) {
        CpsSocket *socket = thread->socket;

        if (socket && socket->thread && socket->useSsl &&
            socket->state == CPS_STATE_ESTABLISHED && socket->ssl->state < CPS_SSL_ESTABLISHED &&
            now - (int)socket->connectTick > 239 && socket->wait == CPS_WAIT_STREAM) {
            socket->state = CPS_STATE_CLOSED;
            socket->wait = CPS_WAIT_NONE;
            OS_WakeupThreadDirect(socket->thread);
        }
    }
}
