#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Obj { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];

extern int Ov002_StartOptionalActivation(struct Obj *effect, int previous);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void Ov002_AiPickTarget(int player, int policy, int (*filter)(int,int,int));
extern void func_ov002_02259204(int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern void Ov002_QueueMoveCopyHandToDeck(int player,int index,int flag);
int Ov002_StartOptionalShowHandCardAndReturn(struct Obj *self, int arg) {
    switch (data_ov002_022ce1a8.step) {
    default: {
        int result = Ov002_StartOptionalActivation(self, arg);
        if (result != 1) return result;
        data_ov002_022ce1a8.step = 10;
        return 0;
    }
    case 10:
        Ov002_ShowPrompt(self->side, MSG_MONSTER_TO_DECK);
        if (data_ov002_022cd664[self->side] == 1)
            Ov002_AiPickTarget(self->side, 2, Ov002_GetOwnListableHandAction);
        else
            func_ov002_02259204((int)Ov002_GetOwnListableHandAction);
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
