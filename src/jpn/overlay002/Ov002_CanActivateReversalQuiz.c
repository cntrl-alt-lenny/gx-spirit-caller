/* Ov002_CanActivateReversalQuiz: gate on cf09c[player]!=0, then unless self's
 * +2 "kind" field (bits6-11) == 0x23, run a guard chain through
 * Ov002_CountHandExceptSource / Ov002_CountFieldCardsIncludingBattle / Ov002_GoesToGraveByOwnerAndKind. */
#include "ov002_core.h"

typedef struct {
    char _pad0[2];
    u16 player : 1;
    u16 _pad1 : 5;
    u16 kind : 6;
    u16 _pad2 : 4;
} SelfBits;

extern int Ov002_CountHandExceptSource(struct Ov002Self *self, int player);
extern int Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_GoesToGraveByOwnerAndKind(int bit0, int k);

int Ov002_CanActivateReversalQuiz(struct Ov002Self *self) {
    SelfBits *b = (SelfBits *)self;
    int idx = b->player & 1;
    if (*(int *)((char *)data_ov002_022cf09c + idx * 0x868) == 0)
        return 0;
    if (b->kind == 0x23)
        goto ret1;
    if (Ov002_CountHandExceptSource(self, b->player) == 0) {
        if (Ov002_CountFieldCardsIncludingBattle(b->player) == 0)
            goto ret1;
    }
    if (Ov002_GoesToGraveByOwnerAndKind(b->player, 1) == 0)
        return 0;
ret1:
    return 1;
}
