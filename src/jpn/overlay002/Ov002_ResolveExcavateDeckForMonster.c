#include "game/ov002_choice_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Self { u16 a; u16 player:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;
extern char data_ov002_022cf09c[];

extern int Card_IsMonster(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_CountMonstersInDeck(int idx);
extern int func_ov002_021c97ac(int player, int area, int index);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_QueueShowTargetAtDeckTop(int player);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void func_ov002_0226af64(int player);
int Ov002_ResolveExcavateDeckForMonster(struct Self *self) {
    int player;
    Ov002Player *side;
    int id;
    int state = data_ov002_022ce1a8.state;
    switch(state) {
    case 128:
        if (*(int *)(data_ov002_022cf09c + (self->player & 1) * 0x868) == 0) return 0;
        if (*(int *)(data_ov002_022cf09c + (self->player & 1) * 0x868) == Ov002_CountMonstersInDeck(self->player)) return 100;
        return 126;
    case 126:
        func_ov002_021e2a4c();
        return 125;
    case 125:
        player = self->player;
        if (*(int *)(data_ov002_022cf09c + (player & 1) * 0x868) != 0) {
            side = &data_ov002_022cf08c.players[player & 1];
            id = side->deck[0].id;
            Ov002_QueueSendCardId(player, id);
            if (func_ov002_021c97ac(player, DECK, 0) == 0) Ov002_QueueFlipDeckTopDisplay(player);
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
        func_ov002_021e2b6c();
        return 0;
    case 100:
        Ov002_ShowPrompt(self->player, MSG_NO_DECK_TARGET);
        return 99;
    case 99:
        func_ov002_0226af64(1 - self->player);
        return 98;
    case 98:
        Ov002_QueueDeckShuffle(self->player);
        return 0;
    }
    return 0;
}
