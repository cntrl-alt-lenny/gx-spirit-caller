#include "nitro/snd.h"

/* SND_WaitForCommandProc: handshake sequence -- bail early if a0's ready-check ever
 * trips, otherwise busy-wait signalling 0, recheck, run RequestCommandProc,
 * recheck, then busy-wait signalling 1 until the ready-check trips.
 */

extern int SND_IsFinishedCommandTag(unsigned int a0);
extern SndCommand *SND_RecvCommandReply(int a);
extern void RequestCommandProc(void);

void SND_WaitForCommandProc(int tag) {
    if (SND_IsFinishedCommandTag(tag) != 0) {
        return;
    }
    while (SND_RecvCommandReply(0) != 0) {
    }
    if (SND_IsFinishedCommandTag(tag) != 0) {
        return;
    }
    RequestCommandProc();
    if (SND_IsFinishedCommandTag(tag) != 0) {
        return;
    }
    do {
        SND_RecvCommandReply(1);
    } while (SND_IsFinishedCommandTag(tag) == 0);
}
