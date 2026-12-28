#include "../game/ov002_duel.h"
#include "game/ov002_core.h"

extern int gOv002_DuelInfo[];
extern int Ov002_IsSlotProhibited(int a, int b);
extern int Ov002_IsSlotTargetedBySlot(int a, int b, unsigned int c, unsigned int d);
extern int Ov002_CheckSlotActivationProhibition(int a, int n, int arg2);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *ctx);
extern int Ov002_GetSlotRelationKind(Ov002CardStats *ctx, int side, int slot, int other, int index);
void Ov002_BuildSlotRelations(int a, int b, u16 out[2][11]) {
    Ov002CardStats first;
    Ov002CardStats other;
    int i, j;
    Ov002Slot *row;
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 10; j++) out[i][j] = 0;
    }
    if (b > 10) return;
    if (gOv002_Duel.players[a & 1].slots[b].card.id == 0) return;
    if (b < 5 && Ov002_IsSlotProhibited(a,b) != 0) {
        out[a][b] = 7;
    } else if (gOv002_Duel.players[a & 1].slots[b].active != 0) {
        if ((gOv002_Duel.players[a & 1].slots[b].flags >> 6) & 1) out[a][b] = 7;
    } else if (a == gOv002_DuelInfo[1] && b >= 5 && Ov002_CheckSlotActivationProhibition(a,b,0) != 0) {
        out[a][b] = 7;
    }
    Ov002_ComputeCardStats(a,b,&first);
    for (i = 0; i < 2; i++, out++) {
        row = gOv002_Duel.players[i & 1].slots;
        for (j = 0; j <= 10; j++, row++) {
            if (row->card.id != 0) {
                Ov002_ComputeCardStats(i,j,&other);
                if (out[0][j] == 0) out[0][j] = Ov002_GetSlotRelationKind(&other,i,j,a,b);
                if (out[0][j] == 0) out[0][j] = Ov002_GetSlotRelationKind(&first,a,b,i,j);
                if (Ov002_IsSlotTargetedBySlot(i,j,a,b) != 0) out[0][j] |= 0x100;
            }
        }
    }
}
