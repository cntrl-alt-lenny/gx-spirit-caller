/* Ov002_AddToHand: per-player id lookup. arg1's low-16-bit word packs a
 * 13-bit id (bits0-12) and a flag at bit13. id==0 -> return 0. Else query
 * Card_IsToken(id); a nonzero result returns directly. Else re-read id and
 * query Card_GetFrame(id); if that's 3, forward (bit13, arg1) to
 * Ov002_AddToExtraDeck (void, no explicit return value on this path).
 * Otherwise copy arg1's raw record word into the row's event-count-indexed
 * slot via Ov002_CopyCardWord, bump the per-player event counter, and
 * return it. */
#include "ov002_core.h"

struct Rec3754 { unsigned int id : 13; unsigned int flag13 : 1; };

extern int Card_IsToken(int id);
extern int Card_GetFrame(int id);
extern void Ov002_AddToExtraDeck(int arg0, int arg1);

int Ov002_AddToHand(int arg0, struct Rec3754 *arg1) {
    int off = (arg0 & 1) * 0x868;
    char *row = data_ov002_022cf08c + off;
    int *cntp = (int *)(data_ov002_022cf098 + off);
    int *dst = (int *)(row + 0x120) + *cntp;
    unsigned int id = arg1->id;

    if (id == 0)
        return id;

    {
        int r = Card_IsToken(id);
        if (r != 0)
            return r;
    }

    if (Card_GetFrame(arg1->id) == 3) {
        Ov002_AddToExtraDeck(arg1->flag13, (int)arg1);
    } else {
        Ov002_CopyCardWord(dst, (const int *)arg1);
        *cntp = *cntp + 1;
        return *cntp;
    }
}
