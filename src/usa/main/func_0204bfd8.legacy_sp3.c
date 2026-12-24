/* func_0204bfd8: 3 guards on DwcMatch_GetWork()'s current fields (each a
 * fresh call, never cached -- matches the documented convention in
 * func_0204ff98.legacy_sp3.c / func_020500a4.legacy_sp3.c), then on
 * success gathers 5 more DwcMatch_GetWork() pointers, computes a
 * halfword + word lookup, and dispatches to func_0204ea5c. Final 2
 * calls clear the guard fields back to 0.
 */
#include "../game/match_record.h"

extern int func_0204ea5c(int a, int b, int c, int d, void *e, int f);

int func_0204bfd8(void) {
    int result = 0;
    int local8 = 0;

    if (DwcMatch_GetWork()->unk17 == 0) goto exit;
    if (DwcMatch_GetWork()->unk20 == 0) goto exit;

    {
        MatchRecord *p1 = DwcMatch_GetWork();
        MatchRecord *p2 = DwcMatch_GetWork();
        if (p1->unk20 == p2->unk1f8) goto exit;
    }

    {
        MatchRecord *p1 = DwcMatch_GetWork();
        MatchRecord *p2 = DwcMatch_GetWork();
        MatchRecord *p3 = DwcMatch_GetWork();
        char *p4 = (char *)DwcMatch_GetWork();
        MatchRecord *p5 = DwcMatch_GetWork();
        int idx1 = p5->count + 1;
        int idx2 = p3->count + 1;
        unsigned short v1 = *(unsigned short *)(p4 + (idx1 << 1) + 0xa4);
        int v2 = *(int *)((char *)p2 + (idx2 << 2) + 0x24);
        result = func_0204ea5c(0xc, p1->unk20, v2, v1, &local8, 1);
    }

    DwcMatch_GetWork()->unk17 = 0;
    DwcMatch_GetWork()->unk20 = 0;

exit:
    return result;
}
