/* Ov002_CanActivateDivineWrath: guard chain on arg1 (null, IsValue12D3Or147E, then
 * if arg1's field5 (bits1-5 of +2) >= 5 requires Card_IsMonster AND
 * Card_IsEffectMonster on arg1->f0), plus field5==13 excluded, then tail-call
 * Ov002_CanActivateWithDiscardCost(self, arg1). */
#include "ov002_core.h"

extern int IsValue12D3Or147E(int card);
extern int Card_IsMonster(int id);
extern int Card_IsEffectMonster(int id);
extern int Ov002_CanActivateWithDiscardCost(int effect, int arg);

int Ov002_CanActivateDivineWrath(int self, struct Ov002Self *arg1) {
    unsigned int field5;

    if (arg1 == 0)
        return 0;
    if (IsValue12D3Or147E(*(unsigned short *)arg1) != 0)
        return 0;

    field5 = (unsigned)(*(unsigned short *)((char *)arg1 + 2) << 26) >> 27;
    if (field5 >= 5) {
        if (Card_IsMonster(*(unsigned short *)arg1) == 0)
            return 0;
        if (Card_IsEffectMonster(*(unsigned short *)arg1) == 0)
            return 0;
    }

    field5 = (unsigned)(*(unsigned short *)((char *)arg1 + 2) << 26) >> 27;
    if (field5 == 13)
        return 0;

    return Ov002_CanActivateWithDiscardCost(self, (int)arg1);
}
