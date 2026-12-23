typedef struct Obj {
    int f0;
    int pad4;
    int f8;
    int fc;
    int f10;
} Obj;

extern int SND_GetChannelStatus(void);
extern int SND_GetCurrentCommandTag(void);
extern void SND_FlushCommand(int a);
extern int SND_WaitForCommandProc(int a);

int func_0208735c(Obj *o)
{
    int t;
    int r;
    if (o->f8 == 0) {
        r = (1 << o->f0) & SND_GetChannelStatus();
        if (r == 0) {
            return r;
        }
        t = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        return SND_WaitForCommandProc(t);
    }
    if (o->fc == 0) {
        SND_WaitForCommandProc(o->f10);
        o->fc = 1;
    }
    do {
        r = (1 << o->f0) & SND_GetChannelStatus();
    } while (r != 0);
    return r;
}
