#include "../game/sound_commands.h"
#include <nitro/snd.h>

extern void RequestCommandProc(void);

int SND_AllocCommand(int flags) {
    SndCommand *r;

    if (IsCommandAvailable() == 0) {
        return 0;
    }
    r = AllocCommand();
    if (r != 0) {
        return (int)r;
    }
    if ((flags & 1) == 0) {
        return 0;
    }
    if (SND_CountWaitingCommand() > 0) {
        flags = 0;
        while (SND_RecvCommandReply(flags) != 0) {
        }
        r = AllocCommand();
        if (r != 0) {
            return (int)r;
        }
    } else {
        SND_FlushCommand(1);
    }
    RequestCommandProc();
    flags = 1;
    do {
        SND_RecvCommandReply(flags);
        r = AllocCommand();
    } while (r == 0);
    return (int)r;
}
