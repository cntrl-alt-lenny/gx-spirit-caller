#include "../game/network_packets.h"
#include "../game/secure_session.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef int OSIntrMode;
#include "../game/cps.h"

void CPSi_TcpListenRaw(CpsSocket *self) {
    OSIntrMode old;

    self->sendSequence = get_seqno();
    self->state = CPS_STATE_LISTEN;
    old = OS_DisableIrq();
    self->wait = CPS_WAIT_OPEN;
    OS_SleepThread(0);
    OS_RestoreIrq(old);
}
