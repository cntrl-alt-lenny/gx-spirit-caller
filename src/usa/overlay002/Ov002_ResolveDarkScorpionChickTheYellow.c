#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 rest:15; char pad[8]; u16 mode; };
struct State { char pad[0x5a8]; int state; int result; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
/* Table handler: the second argument is passed on, though the callee ignores it. */
extern int Ov002_ResolveReturnTargetToHand(void *effect, int arg);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
extern void Ov002_QueueCommand(unsigned short command, unsigned short a1, unsigned short a2,
        unsigned short a3);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);
int Ov002_ResolveDarkScorpionChickTheYellow(struct Self *self, int arg) {
    switch (self->mode) {
    case 1:
        return Ov002_ResolveReturnTargetToHand(self, arg);
    case 2:
        switch (data_ov002_022ce1a8.state) {
        case 0x80:
            if (data_ov002_022cf08c.players[(1 - self->player) & 1].deckCount == 0) return 0;
            if (data_ov002_022cd664[self->player] == 0)
                Ov002_OpenCardList(self->player, 5, self->id, 0);
            return 0x7f;
        case 0x7f:
            if (data_ov002_022cf08c.players[(1 - self->player) & 1].deckCount < 2) return 0;
            if (data_ov002_022cd664[self->player] == 1)
                data_ov002_022cf08c.dialogResult = 1;
            else
                Ov002_AskFromFourOptions(0x126, 0x1b6, 0x1b7, 0, 0, 15);
            return 0x7e;
        case 0x7e:
            data_ov002_022ce1a8.result = data_ov002_022cf08c.dialogResult;
            Ov002_RequestShowSelection(1 - self->player, self->id, data_ov002_022cf08c.dialogResult + 3);
            return 0x7d;
        case 0x7d:
            if (data_ov002_022ce1a8.result != 0) {
                u32 player = 1 - self->player;
                u32 playerBit = player ? DUEL_CMD_PLAYER_BIT : 0;
                Ov002CardWord *card = data_ov002_022cf08c.players[player & 1].deck;
                Ov002_QueueCommand((u16)(DUEL_CMD_REORDER_DECK_CARD | playerBit), DECK,
                        (u16)(card->index * 2 + card->player), 1);
            }
            return 0;
        }
    }
    return 0;
}
