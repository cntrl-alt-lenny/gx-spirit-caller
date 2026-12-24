#include "../game/ov002_duel.h"

extern int Ov002_IsTrapMonster(int a0, int a1);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_IsControlChangeBlocked(int self, int arg1);

/* Callers pass a card id as the third argument; it is not used here. */
int Ov002_CanChangeControl(int self, int idx, int id) {
    if (data_ov002_022cf08c.players[self & 1].slots[idx].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[self & 1].slots[idx].active == 0) return 1;
    if (Ov002_IsControlChangeBlocked(self, idx) != 0) return 0;
    if (Ov002_IsTrapMonster(self, idx) != 0) {
        if (Ov002_FindFreeSpellZone(1 - self) < 0) return 0;
    }
    return 1;
}
