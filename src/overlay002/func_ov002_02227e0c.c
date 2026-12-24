#include "game/ov002_duel.h"

struct Self { u16 a; u16 player:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce288;
extern char data_ov002_022cf17c[];

extern int Card_IsMonster(int x);
extern void func_ov002_021ae400(int a, int b);
extern int Ov002_CountMonstersInDeck(int idx);
extern int func_ov002_021c988c(int player, int kind, int extra);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_QueueShowTargetAtDeckTop(int arg0);
extern void Ov002_QueueSendCardId(int arg0, int arg1);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern void func_ov002_0226b054(int arg0);
int func_ov002_02227e0c(struct Self *self) {
    int player;
    Ov002Player *side;
    int id;
    int state = data_ov002_022ce288.state;
    switch(state) {
    case 128:
        if (*(int *)(data_ov002_022cf17c + (self->player & 1) * 0x868) == 0) return 0;
        if (*(int *)(data_ov002_022cf17c + (self->player & 1) * 0x868) == Ov002_CountMonstersInDeck(self->player)) return 100;
        return 126;
    case 126:
        func_ov002_021e2b3c();
        return 125;
    case 125:
        player = self->player;
        if (*(int *)(data_ov002_022cf17c + (player & 1) * 0x868) != 0) {
            side = &data_ov002_022cf16c.players[player & 1];
            id = side->deck[0].id;
            Ov002_QueueSendCardId(player, id);
            if (func_ov002_021c988c(player, 13, 0) == 0) Ov002_QueueFlipDeckTopDisplay(player);
            Ov002_QueueShowTargetAtDeckTop(player);
            if (Card_IsMonster(id) == 0) {
                Ov002_AddDeckCardToHand(player, side->deck);
                return 124;
            }
            Ov002_SendDeckTopToGrave(player, 1, 0);
            return 125;
        }
        return 124;
    case 124:
        func_ov002_021e2c5c();
        return 0;
    case 100:
        func_ov002_021ae400(self->player, 13);
        return 99;
    case 99:
        func_ov002_0226b054(1 - self->player);
        return 98;
    case 98:
        Ov002_QueueDeckShuffle(self->player);
        return 0;
    }
    return 0;
}
