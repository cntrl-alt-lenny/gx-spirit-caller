#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Node {
    unsigned short f0;
    unsigned short side:1; unsigned short :15;
    unsigned short :2; unsigned short blocked:1; unsigned short :13;
    unsigned short f6;
    unsigned short previous;
};
struct State { char pad[0x5a8]; int state; };

extern struct State data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_QueueShowTargetCopy(int player, int area, int copy);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern int Ov002_GetOpponentHandAction(int a0, int a1);
extern void func_ov002_02259204(int filter);
extern int Ov002_IsTargetPicked(void);
int Ov002_ResolveTheInexperiencedSpy(struct Node *self) {
    int side;
    int blocked = self->blocked;
    int previous = self->previous & 1;
    if (blocked) return 0;
    side = self->side;
    if (previous == side) return 0;
    if (data_ov002_022cf08c.players[(1-side)&1].handCount == 0) return 0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        Ov002_ShowPrompt(side, 0xf4);
        func_ov002_02259204((int)Ov002_GetOpponentHandAction);
        return 0x7f;
    case 0x7f:
        if (Ov002_IsTargetPicked() == 0) return 0x80;
        {
            int side2 = data_ov002_022cf08c.selectedPlayer;
            Ov002CardWord *keys = data_ov002_022cf08c.players[side2&1].hand;
            int index = data_ov002_022cf08c.selectedIndex;
            Ov002_QueueShowTargetCopy(side2, HAND, keys[index].index*2+keys[index].player);
            Ov002_QueueSendCardId(side2, keys[index].id);
            Ov002_QueueShowHandCard(side2, keys[index].index*2+keys[index].player);
        }
        return 0;
    }
    return 0;
}
