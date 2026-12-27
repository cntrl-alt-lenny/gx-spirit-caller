#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

struct Obj { u16 id; u16 side:1; u16 rest:15; u16 pad[2]; u16 values[4]; u16 count; };
struct State { char pad[0x5a8]; int state; int index; };
extern struct State data_ov002_022ce1a8;

extern unsigned int Card_GetLevel(int id);
extern int Card_GetFrame(int id);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int func_ov002_021c97ac(int player, int area, int index);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueCommand(u16 command, u16 a1, u16 a2, u16 a3);
extern void Ov002_QueueShowTargetAtDeckTop(int player);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveEnchantingFittingRoom(struct Obj *self) {
    int i;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        for (i=0; i<4; i++) {
            if (i >= data_ov002_022cf08c.players[self->side & 1].deckCount) break;
            self->values[i] = data_ov002_022cf08c.players[self->side & 1].deck[i].index * 2 + data_ov002_022cf08c.players[self->side & 1].deck[i].player;
        }
        self->count = Ov002_CanSpecialSummon(self->side);
        data_ov002_022ce1a8.index = 0;
        func_ov002_021e2a4c();
        return 0x7f;
    case 0x7f:
        i = data_ov002_022ce1a8.index;
        if (i == 4) return 0x64;
        if (data_ov002_022cf08c.players[self->side & 1].deckCount == 0) return 0x64;
        Ov002_QueueCommand((u16)((self->side ? DUEL_CMD_PLAYER_BIT : 0) |
                DUEL_CMD_REORDER_DECK_CARD), DECK, self->values[i], 0);
        return 0x7e;
    case 0x7e:
        if (func_ov002_021c97ac(self->side, DECK,
                0) == 0) Ov002_QueueFlipDeckTopDisplay(self->side);
        Ov002_QueueShowTargetAtDeckTop(self->side);
        if (Card_GetFrame(data_ov002_022cf08c.players[self->side & 1].deck[0].id) == 0 && (int)Card_GetLevel(data_ov002_022cf08c.players[self->side & 1].deck[0].id) <= 3) {
            if (self->count != 0 && Ov002_CountFreeMonsterZones(self->side) != 0) {
                func_ov002_0227acc8(self->side, data_ov002_022cf08c.players[self->side & 1].deck, 1, self->id << 16);
            } else {
                Ov002_SendDeckTopToGrave(self->side, 1, 0);
            }
        } else {
            if (func_ov002_021c97ac(self->side, DECK,
                    0) == 0) Ov002_QueueFlipDeckTopDisplay(self->side);
        }
        data_ov002_022ce1a8.index++;
        return 0x7f;
    case 0x64:
        func_ov002_021e2b6c();
        Ov002_QueueDeckShuffle(self->side);
        return 0;
    default: return 0;
    }
}
