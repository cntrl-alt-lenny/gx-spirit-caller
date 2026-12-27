#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Self { u16 id; u16 bit:1; u16 rest:15; };

extern int data_ov002_022cd664[];
extern struct { char pad[0x5a8]; int state; int step; } data_ov002_022ce1a8;
extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        int flags);
extern int func_ov002_021c97ac(int player, int area, int index);
extern void Ov002_QueueShowTargetAtDeckTop(int player);
extern void Ov002_QueueSetLifePoints(int player, int lifePoints);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);
int Ov002_ResolveReversalQuiz(struct Self *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (data_ov002_022cf08c.players[self->bit & 1].deckCount == 0) return 0;
        if (data_ov002_022cd664[self->bit] == 1)
            data_ov002_022cf08c.dialogResult = 0;
        else
            Ov002_AskFromFourOptions(0x104, 0x1b8, 0x1b9, 0x1ba, 0, 15);
        return 0x7f;
    case 0x7f:
        data_ov002_022ce1a8.step = data_ov002_022cf08c.dialogResult;
        Ov002_RequestShowSelection(1-self->bit, self->id, data_ov002_022cf08c.dialogResult);
        return 0x7e;
    case 0x7e:
        if (func_ov002_021c97ac(self->bit, DECK, 0) == 0) {
            Ov002_QueueFlipDeckTopDisplay(self->bit);
            Ov002_QueueShowTargetAtDeckTop(self->bit);
            Ov002_QueueFlipDeckTopDisplay(self->bit);
        }
        return 0x7d;
    case 0x7d: {
        int id = data_ov002_022cf08c.players[self->bit & 1].deck[0].id;
        switch (data_ov002_022ce1a8.step) {
        case 0: if (!Card_IsMonster(id)) return 0x64; break;
        case 1: if (Card_GetType(id) != 0x16) return 0x64; break;
        case 2: if (Card_GetType(id) != 0x17) return 0x64; break;
        }
        Ov002_QueueSetLifePoints(self->bit, data_ov002_022cf08c.players[(1-self->bit)&1].lifePoints);
        Ov002_QueueSetLifePoints(1-self->bit, data_ov002_022cf08c.players[self->bit&1].lifePoints);
        return 0x64;
    }
    case 0x64:
        Ov002_QueueDeckShuffle(self->bit);
        return 0;
    }
    return 0;
}
