#include <nitro/snd.h>

typedef struct Obj {
    int f0;
    int pad4;
    int f8;
    int fc;
    int f10;
} Obj;

extern int SND_GetChannelStatus(void);

void Snd_WaitForChannelStop(Obj *o)
{
    if (o->f8 == 0) {
        int tag;
        if (!((1 << o->f0) & SND_GetChannelStatus())) {
            return;
        }
        tag = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(tag);
        return;
    }
    if (o->fc == 0) {
        SND_WaitForCommandProc(o->f10);
        o->fc = 1;
    }
    while ((1 << o->f0) & SND_GetChannelStatus()) {}
}
