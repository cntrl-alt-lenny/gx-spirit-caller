/* Ov002_CanActivateEndPhaseGraveRemoval: if self->kind==5, gate on
 * Ov002_CanRemoveFromGrave(self->b0, self->b0)!=0 and on the player-cf0a0
 * count (indexed by self->b0) being nonzero; returns 1 whenever kind!=5
 * or both gates pass, 0 if either gate fails. */
#include "ov002_core.h"
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern char gOv002_Duel_GraveCount[];

struct Ov002SelfBitKind {
    unsigned short f_0;
    unsigned short b0 : 1;
    unsigned short _pad1 : 5;
    unsigned short kind : 6;
    unsigned short _pad2 : 4;
};

int Ov002_CanActivateEndPhaseGraveRemoval(struct Ov002SelfBitKind *self) {
    if (self->kind == 5) {
        if (Ov002_CanRemoveFromGrave(self->b0, self->b0) == 0) {
            return 0;
        }
        if (*(int *)(gOv002_Duel_GraveCount + (self->b0 & 1) * 0x868) == 0) {
            return 0;
        }
    }
    return 1;
}
