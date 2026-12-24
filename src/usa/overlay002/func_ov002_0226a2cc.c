#include "../game/ov002_duel.h"

extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_IsTrapMonster(int a0, int a1);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueMoveSlot(unsigned short arg0, unsigned short arg1);
int func_ov002_0226a2cc(int a, int b) {
    int result;
    int other;
    if (data_ov002_022cf08c.requestState == 0) {
        result = Ov002_FindFreeMonsterZone(a);
        other = 1 - a;
        if (Ov002_IsTrapMonster(other, b) != 0) {
            if (Ov002_FindFreeSpellZone(a) < 0) result = -1;
        }
        if (result == -1) {
            Ov002_DestroySlotByCardId(other, b, 1, 0);
        } else {
            Ov002_QueueMoveSlot((unsigned char)other | ((unsigned char)b << 8), (unsigned char)a | ((unsigned char)result << 8));
        }
        data_ov002_022cf08c.replyValues[0] = result;
        data_ov002_022cf08c.requestState++;
        return 0;
    }
    return 1;
}
