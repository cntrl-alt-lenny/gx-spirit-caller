/* Ov002_CanActivateDesCroaking: 1 if arg0's kind (bits 6..11 of +2) is 35; else 1 iff the
 * Ov002_CountFaceUpCardsOf query (keyed on the player flag, 0x1918) returns 3. */
#include "ov002_core.h"
extern int Ov002_CountFaceUpCardsOf(int player, int id);
struct S0220b094 { u16 b0 : 1; u16 pad : 5; u16 k : 6; };
struct Ov002Effect;
int Ov002_CanActivateDesCroaking(struct Ov002Effect *arg0) {
    struct S0220b094 *s = (struct S0220b094 *)((char *)arg0 + 2);
    if (s->k == 35) return 1;
    return Ov002_CountFaceUpCardsOf(s->b0, 0x1918) == 3;
}
