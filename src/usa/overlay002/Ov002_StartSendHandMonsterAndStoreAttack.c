#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_selection.h"

extern int Card_GetAttack(int id);

int Ov002_StartSendHandMonsterAndStoreAttack(Ov002Effect *effect) {
    switch (EFFECTS.startState) {
    case 0:
        Ov002_ShowPrompt(effect->player, MSG_SEND_TO_GRAVE);
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(effect->player, 2, Ov002_FilterHandMonsterByTargetAttack);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_FilterHandMonsterByTargetAttack);
        }
        EFFECTS.startState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            int player = DUEL.selectedPlayer;
            int handIndex = DUEL.selectedIndex;
            Ov002_SendHandCardAsCost(player, handIndex);
            effect->targets[2] = Card_GetAttack(DUEL.players[(u32)player & 1].hand[handIndex].id);
            return 1;
        }
        EFFECTS.startState--;
        return 0;
    }
    return 0;
}
