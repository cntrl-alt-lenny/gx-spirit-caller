#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Self { unsigned short a; unsigned short player:1; unsigned short flags:15; };

extern int Ov002_GetFittingSlots(void *effect);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_RemoveSlotsFromPlay(int a, int b, int c);
extern int Card_HasSameName(int first, int second);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_QueueRemoveFromPlayByHandCopy(int player, void *card, int flag);
extern void Ov002_QueueRemoveFromPlayByDeckId(int arg0,int arg1,int arg2,int arg3);
extern int Card_IsToken(int id);
extern int Card_IsFusion(int id);
extern void Ov002_QueueWait(int threshold);
extern void Ov002_QueueDeckShuffle(int player);
int Ov002_ResolveChainDisappearance(struct Self *self) {
    int i, side;
    int j;
    int flag = 0;
    int player = 1 - self->player;
    int mask = Ov002_GetFittingSlots(self);
    Ov002Player *p;
    func_ov002_021e2a4c();
    Ov002_RemoveSlotsFromPlay((int)self, mask, 0);
    p = &data_ov002_022cf08c.players[player & 1];
    for (side = 0; side < 2; side++) {
        int s = data_ov002_022cf08c.turnPlayer ^ side;
        int bit = s * 16;
        Ov002Slot *slot = data_ov002_022cf08c.players[s & 1].slots;
        for (i = 0; i <= 10; bit++, slot++, i++) {
            if (mask & (1 << bit)) {
                int id = slot->card.id;
                for (j = p->handCount - 1; j >= 0; j--) {
                    if (Card_HasSameName(p->hand[j].id, id)) {
                        void *card = Ov002_GetCardWord(player, HAND, j);
                        Ov002_QueueRemoveFromPlayByHandCopy(player, card, player != self->player ? 1 : 0);
                    }
                }
                Ov002_QueueRemoveFromPlayByDeckId(player, id, 1, player != self->player ? 1 : 0);
                if (Card_IsToken(id) == 0) {
                    if (Card_IsFusion(id) == 0) flag = 1;
                }
            }
        }
    }
    func_ov002_021e2b6c();
    if (flag) {
        Ov002_QueueWait(15);
        Ov002_QueueDeckShuffle(player);
    }
    return 0;
}
