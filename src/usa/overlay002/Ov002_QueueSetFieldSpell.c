#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

extern void Ov002_QueueCommand(u16 command, u16 a1, u16 a2, u16 a3);
extern int Ov002_IsFieldSpell(int arg0);
extern int Card_HasSameName(int first, int second);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);

void Ov002_QueueSetFieldSpell(int cardId) {
    int player, j, i;
    Ov002_QueueCommand(DUEL_CMD_SET_FIELD_SPELL, cardId, 1, 0);
    if (Ov002_IsFieldSpell(0x10f4) == 0) {
        return;
    }
    if (Card_HasSameName(cardId, 0x10f4) != 0) {
        return;
    }
    for (i = 0; i < 2; i++) {
        player = data_ov002_022cf08c.turnPlayer ^ i;
        for (j = 5; j <= 10; j++) {
            if (data_ov002_022cf08c.players[player & 1].slots[j].card.id == 0x13f7 &&
                    data_ov002_022cf08c.players[player & 1].slots[j].active != 0 &&
                    !((data_ov002_022cf08c.players[player & 1].slots[j].flags >> 6) & 1)) {
                Ov002_DestroySlotByCardId(player, j, 0, 0);
            }
        }
    }
}
