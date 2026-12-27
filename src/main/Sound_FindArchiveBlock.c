/* Sound_FindArchiveBlock - bit-flag fast path via NNS_SndArcGetFileAddress, else iterate list until f14==a0 */

#include <nnsys/fnd.h>
#include <nnsys/snd_arc.h>

extern int   data_0219c494;

void *Sound_FindArchiveBlock(int a0)
{
    void *e;
    void *list;

    if (!(a0 & 0x8000000)) {
        void *r = NNS_SndArcGetFileAddress(a0);
        if (r)
            return (char *)r - 0x20;
    }

    list = &data_0219c494;
    e = 0;
    while ((e = NNS_FndGetNextListObject(list, e)) != 0 &&
           *(int *)((char *)e + 0x14) != a0)
        ;
    return e;
}
