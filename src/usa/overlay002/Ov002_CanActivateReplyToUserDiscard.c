/* Ov002_CanActivateReplyToUserDiscard: guard chain — self's field9 (bits6-14 of +4) must
 * pass Ov002_GoesToGrave; arg1 non-null; arg1->b0 != self->b0; then
 * either Card_IsMonster(arg1->f0) holds or arg1's field2 (bits12-13 of +2)
 * is 0; finally forward arg1 to Ov002_GetDiscardSides and test bit0 of its
 * result as a signed >0 compare. */
#include "ov002_core.h"

extern int Ov002_GoesToGrave(int arg0);
extern int Card_IsMonster(int id);
extern int Ov002_GetDiscardSides(void *arg1);

int Ov002_CanActivateReplyToUserDiscard(struct Ov002Self *self, struct Ov002Self *arg1) {
    int field9 = (unsigned)(*(unsigned short *)((char *)self + 4) << 17) >> 23;

    if (Ov002_GoesToGrave(field9) == 0)
        return 0;
    if (arg1 == 0)
        return 0;
    if (arg1->b0 == self->b0)
        return 0;
    if (Card_IsMonster(*(unsigned short *)arg1) == 0) {
        int field2 = (unsigned)(*(unsigned short *)((char *)arg1 + 2) << 18) >> 30;
        if (field2 != 0)
            return 0;
    }
    return (Ov002_GetDiscardSides(arg1) & 1) > 0;
}
