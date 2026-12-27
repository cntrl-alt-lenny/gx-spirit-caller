#include "../game/ov002_duel.h"

struct Node;
struct node;
struct Ov002Self { u16 id; u16 side:1; u16 rest:15; };

extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int func_ov002_021d5918(struct Ov002Self *arg0, int arg1,
                               int arg2, u16 arg3, u16 arg4, u16 arg5);
extern int Ov002_GetSlotType(int player, int slot);
int Ov002_ResolveMagiciansUnite(struct Ov002Self *self) {
    int side, i, slot;
    int pair;
    Ov002Player *p;
    if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
        pair = Ov002_GetTargetSlot((struct node *)self, 0);
        side = (u8)pair;
        slot = (u8)((int)(u16)pair >> 8);
        if (Ov002_EffectStillFitsSlot((int)self, side, slot) != 0) {
            func_ov002_021d5918(self, side, slot, self->id, 2, 1);
            for (i = 0; i <= 4; i++) {
                if (i != slot) {
                    p = &data_ov002_022cf08c.players[self->side & 1];
                    if (p->slots[i].card.id != 0 && p->slots[i].active != 0 && p->slots[i].value == 0) {
                        if (Ov002_GetSlotType(self->side, i) == 0x12) {
                            func_ov002_021d5918(self, self->side, i, self->id, 2, 0);
                        }
                    }
                }
            }
        }
    }
    return 0;
}
