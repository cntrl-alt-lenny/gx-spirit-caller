#include "game/sound_commands.h"
#include "nitro/snd.h"

extern void RequestCommandProc(void);

/* Waits until the sound processor has done the commands up to this tag. Takes back finished lists
 * meanwhile, and sends it a word if that is not enough. */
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
        SND_RecvCommandReply(SND_COMMAND_WAIT);
    } while (SND_IsFinishedCommandTag(tag) == 0);
}
