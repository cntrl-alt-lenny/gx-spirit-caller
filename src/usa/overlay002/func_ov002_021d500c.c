#include "../game/ov002_duel.h"

typedef struct { char pad[0xd40]; u32 count; } Work;
extern Work data_ov002_022d008c;
extern int Ov002_IsControlChangeBlocked(int self, int arg1);
extern int Ov002_GetSlotController(int self, int idx, int mode);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_IsTrapMonster(int a0, int a1);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueMoveSlot(int source, int destination);
int func_ov002_021d500c(int self, int slot) {
    int other;
    int target;
    if (Ov002_IsControlChangeBlocked(self, slot) != 0) return 0;
    if (data_ov002_022cf08c.players[self & 1].slots[slot].card.id != 0) {
        other = Ov002_GetSlotController(self, slot, 0);
        if (other != self) {
            target = Ov002_FindFreeMonsterZone(other);
            if (Ov002_IsTrapMonster(self, slot) != 0) {
                if (Ov002_FindFreeSpellZone(1 - self) < 0) target = -1;
            }
            if (target == -1) {
                Ov002_DestroySlotByCardId(self, slot, 1, 0);
            } else {
                if (++data_ov002_022d008c.count >= 10) {
                    data_ov002_022d008c.count = 0;
                    Ov002_DestroySlotByCardId(self, slot, 0, 0);
                } else {
                    Ov002_QueueMoveSlot((u16)((u8)self | ((u8)slot << 8)), (u16)((u8)other | ((u8)target << 8)));
                }
            }
            return 1;
        }
    }
    return 0;
}
