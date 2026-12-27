#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 bit:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];

extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_QueueCommand(u16 command, u16 a1, u16 a2, u16 a3);
extern int Ov002_FindInHandById(int player, int arg1);
extern int Ov002_FindCopyByCardId(int a, u32 b);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern void Ov002_QueueSetLifePoints(int player, int lifePoints);
int Ov002_ResolveYuJoFriendship(struct Self *self) {
    int idx;
    int avg;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        Ov002_RequestCardPrompt(1 - self->bit, self->f0);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cf08c.replyValues[0] != 0) return 0x78;
        Ov002_QueueCommand((u16)((self->bit ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_FRIENDSHIP), 0, 0,
                0);
        return 0x7e;
    case 0x7e:
        if (Ov002_FindInHandById(self->bit, 0x167b) >= 0) {
            if (data_ov002_022cd664[self->bit] == 1) {
                data_ov002_022cf08c.dialogResult = 1;
            } else {
                Ov002_AskYesNoAboutCard(0x12b, Ov002_FindCopyByCardId(self->bit, 0x167b));
            }
            return 0x7d;
        } else {
            Ov002_ShowPrompt(self->bit, 0x12c);
            return 0;
        }
    case 0x7d:
        if (data_ov002_022cf08c.dialogResult == 0) return 0;
        idx = Ov002_FindInHandById(self->bit, 0x167b);
        Ov002_QueueShowHandCard(self->bit, data_ov002_022cf08c.players[self->bit & 1].hand[idx].index * 2 + data_ov002_022cf08c.players[self->bit & 1].hand[idx].player);
        return 0x78;
    case 0x78:
        Ov002_QueueCommand((u16)((self->bit ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_FRIENDSHIP), 1, 0,
                0);
        avg = (data_ov002_022cf08c.players[0].lifePoints + data_ov002_022cf08c.players[1].lifePoints + 1) >> 1;
        Ov002_QueueSetLifePoints(1 - self->bit, avg);
        Ov002_QueueSetLifePoints(self->bit, avg);
        return 0;
    default:
        return 0;
    }
}
