#include "../game/ov002_duel.h"

struct Obj { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];

extern int func_ov002_021f4994(struct Obj *, int);
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_022106c4(int a, int b, int c);
extern void Ov002_AiPickTarget(int, int, int (*)(int,int,int));
extern void func_ov002_02259204(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowHandCard(int arg0, int arg1);
extern void Ov002_QueueMoveCopyHandToDeck(int,int,int);
int func_ov002_021f853c(struct Obj *self, int arg) {
    switch (data_ov002_022ce1a8.step) {
    default: {
        int result = func_ov002_021f4994(self, arg);
        if (result != 1) return result;
        data_ov002_022ce1a8.step = 10;
        return 0;
    }
    case 10:
        func_ov002_021ae320(self->side, 0x4c);
        if (data_ov002_022cd664[self->side] == 1)
            Ov002_AiPickTarget(self->side, 2, func_ov002_022106c4);
        else
            func_ov002_02259204((int)func_ov002_022106c4);
        data_ov002_022ce1a8.step++;
        return 0;
    case 11:
        if (Ov002_IsTargetPicked() != 0) {
            int side = data_ov002_022cf08c.selectedPlayer;
            int index = data_ov002_022cf08c.selectedIndex;
            Ov002Player *player = &data_ov002_022cf08c.players[side & 1];
            Ov002CardWord *card = &player->hand[index];
            Ov002_QueueShowHandCard(side, card->index * 2 + card->player);
            Ov002_QueueMoveCopyHandToDeck(side, index, 0);
            return 1;
        }
        data_ov002_022ce1a8.step--;
        return 0;
    }
}
