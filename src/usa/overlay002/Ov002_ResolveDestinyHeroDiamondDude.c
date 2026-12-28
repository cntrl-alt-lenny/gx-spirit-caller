#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

struct Obj { u16 a; u16 b : 1; u16 pad : 15; };

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_IsCardVisible(int player, int area, int index);
extern int Ov002_GoesToGrave(int copy);
extern void Ov002_QueueCommand(u16 command, u16 b, u16 c, u16 d);
extern void Ov002_QueueShowTargetAtDeckTop(int player);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
int Ov002_ResolveDestinyHeroDiamondDude(struct Obj *p) {
    int id, n;
    if (gOv002_Duel.players[p->b & 1].deckCount) {
        Ov002CardWord *v = gOv002_Duel.players[p->b & 1].deck;
        id = v->id;
        n = v->index * 2 + v->player;
        if (Ov002_IsCardVisible(p->b, DECK, 0) == 0) Ov002_QueueFlipDeckTopDisplay(p->b);
        Ov002_QueueShowTargetAtDeckTop(p->b);
        if (Card_GetType(id) == 22 && Card_GetIcon(id) == 0) {
            Ov002_SendDeckTopToGrave(p->b, 1, 1);
            if (Ov002_GoesToGrave(n)) Ov002_AddPlayerEffect(p->b, p->a, 0x21, (u16)n);
        } else {
            Ov002_QueueCommand((u16)((p->b ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REORDER_DECK_CARD),
                    DECK, (u16)n, 1);
        }
    }
    return 0;
}
