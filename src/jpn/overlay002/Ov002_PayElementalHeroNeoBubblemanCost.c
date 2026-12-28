#include "game/ov002_choice_ids.h"
#include "../game/ov002_summon.h"

enum { METAMORPHOSIS = 0x15a3 };

extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_FindInHandById(int player, int cardId);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern int Ov002_SendSlotToGraveByCardId(int p, int slot, int q, unsigned short v);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterRequiredSummonMonster(int player, int area, int index);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);

int Ov002_PayElementalHeroNeoBubblemanCost(void) {
    switch (SUMMON.phase) {
    case 0:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, SUMMON.card, Ov002_FilterRequiredSummonMonster);
        } else {
            Ov002_ShowPrompt(SUMMON.player, MSG_SEND_TO_GRAVE);
            Ov002_StartKind7LocalSelection(Ov002_FilterRequiredSummonMonster);
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1: {
        int offset, area, player, handIndex;
        if (Ov002_IsTargetPicked() == 0) {
            return -1;
        }
        player = TURN.selectedPlayer;
        area = TURN.selectedArea;
        offset = TURN.selectedIndex;
        handIndex = Ov002_FindInHandById(SUMMON.player, METAMORPHOSIS);
        Ov002_BeginEventGroup();
        Ov002_SendSlotToGraveByCardId(player, area + offset, 0, 0);
        Ov002_SendHandCardToGrave(
                SUMMON.player, &DUEL.players[SUMMON.player & 1].hand[handIndex], 0);
        Ov002_EndEventGroup();
        gOv002_Summon_Phase.phase++;
        return 0;
    }
    case 2:
        return 1;
    }
    return 0;
}
