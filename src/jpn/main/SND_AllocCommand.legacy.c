#include <nitro/snd.h>

extern int IsCommandAvailable(void);
extern SndCommand *AllocCommand(void);
extern int SND_CountWaitingCommand(void);
extern SndCommand *SND_RecvCommandReply(int x);
extern void RequestCommandProc(void);

int SND_AllocCommand(int a) {
    SndCommand *r;

    if (IsCommandAvailable() == 0) {
        return 0;
    }
    r = AllocCommand();
    if (r != 0) {
        return (int)r;
    }
    if ((a & 1) == 0) {
        return 0;
    }
    if (SND_CountWaitingCommand() > 0) {
        a = 0;
        while (SND_RecvCommandReply(a) != 0) {
        }
        r = AllocCommand();
        if (r != 0) {
            return (int)r;
        }
    } else {
        SND_FlushCommand(1);
    }
    RequestCommandProc();
    a = 1;
    do {
        SND_RecvCommandReply(a);
        r = AllocCommand();
    } while (r == 0);
    return (int)r;
}
