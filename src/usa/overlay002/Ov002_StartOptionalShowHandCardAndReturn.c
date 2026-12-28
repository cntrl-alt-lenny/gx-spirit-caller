#include "../game/ov002_effect.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct State { char pad[0x5b4]; int step; };
extern struct State gOv002_Chain;
extern int gOv002_PlayerTypes[];

extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int flag);
int Ov002_StartOptionalShowHandCardAndReturn(Ov002Effect *self, Ov002Effect *arg) {
    switch (gOv002_Chain.step) {
    default: {
        int result = Ov002_StartOptionalActivation(self, arg);
        if (result != 1) return result;
        gOv002_Chain.step = 10;
        return 0;
    }
    case 10:
        Ov002_ShowPrompt(self->player, MSG_MONSTER_TO_DECK);
        if (gOv002_PlayerTypes[self->player] == 1)
            Ov002_AiPickTarget(self->player, 2, Ov002_GetOwnListableHandAction);
        else
            Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
        gOv002_Chain.step++;
        return 0;
    case 11:
        if (Ov002_IsTargetPicked() != 0) {
            int side = gOv002_Duel.selectedPlayer;
            int index = gOv002_Duel.selectedIndex;
            Ov002Player *player = &gOv002_Duel.players[side & 1];
            Ov002CardWord *card = &player->hand[index];
            Ov002_QueueShowHandCard(side, card->index * 2 + card->player);
            Ov002_QueueMoveCopyHandToDeck(side, index, 0);
            return 1;
        }
        gOv002_Chain.step--;
        return 0;
    }
}
