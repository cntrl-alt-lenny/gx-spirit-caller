#include "../game/ov002_duel.h"

extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern int Ov002_IsFieldSpell(int arg0);
extern int Card_HasSameName(int a, int b);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
void Ov002_QueueSetFieldSpell(int a)
{
    int player, j, i;
    Ov002_QueueCommand(0x14, a, 1, 0);
    if (Ov002_IsFieldSpell(0x10f4) == 0) return;
    if (Card_HasSameName(a, 0x10f4) != 0) return;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022cf08c.turnPlayer ^ i;
        for (j = 5; j <= 10; j++) {
            if (data_ov002_022cf08c.players[player & 1].slots[j].card.id == 0x13f7 && data_ov002_022cf08c.players[player & 1].slots[j].active != 0 && !((data_ov002_022cf08c.players[player & 1].slots[j].flags >> 6) & 1)) {
                Ov002_DestroySlotByCardId(player, j, 0, 0);
            }
        }
    }
}
