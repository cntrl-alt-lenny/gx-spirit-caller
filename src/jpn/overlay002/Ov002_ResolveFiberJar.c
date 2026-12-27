#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 value:6; u16 :4; } Card021c1e44;
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_QueueCommand(u16 command, u16 a1, u16 a2, u16 a3);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, int flag);
extern int Ov002_ReturnSlotsToDeck(int a, int b);
extern int Ov002_QueueMoveCardFromSlotToDeckInBattle(Card021c1e44 *card, int idx);
extern int Ov002_DrawCards(int player, int count);
extern void Ov002_QueueDeckShuffle(int player);
int Ov002_ResolveFiberJar(Card021c1e44 *self) {
    int i;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        Ov002_ReturnSlotsToDeck((int)self, -1);
        if ((self->value) == 0x15) {
            Ov002_QueueMoveCardFromSlotToDeckInBattle(self, 0);
            Ov002_QueueMoveCardFromSlotToDeckInBattle(self, 1);
        }
        return 0x7f;
    case 0x7f:
        for (i=0; i<2; i++)
            Ov002_QueueCommand(
                    (u16)(((data_ov002_022cf08c.turnPlayer ^ i) ? DUEL_CMD_PLAYER_BIT : 0) |
                    DUEL_CMD_RETURN_GRAVE_TO_DECK), 1, 0, 0);
        return 0x7e;
    case 0x7e:
        { int side = data_ov002_022cf08c.turnPlayer;
        if (data_ov002_022cf08c.players[side & 1].handCount == 0) return 0x7d;
        Ov002_QueueMoveCopyHandToDeck(side, 0, 1); }
        return 0x7e;
    case 0x7d:
        { int side = 1-data_ov002_022cf08c.turnPlayer;
        if (data_ov002_022cf08c.players[side & 1].handCount == 0) return 0x7c;
        Ov002_QueueMoveCopyHandToDeck(side, 0, 1); }
        return 0x7d;
    case 0x7c:
        for (i=0; i<2; i++) Ov002_QueueDeckShuffle(data_ov002_022cf08c.turnPlayer ^ i);
        return 0x7b;
    case 0x7b:
        for (i=0; i<2; i++) Ov002_DrawCards(data_ov002_022cf08c.turnPlayer ^ i, 5);
        return 0;
    default: return 0;
    }
}
