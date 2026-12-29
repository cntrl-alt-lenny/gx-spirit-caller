#include "../game/ov002_chain.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

int Ov002_StartDestinyHeroDasher(Ov002Effect *effect, Ov002Effect *previous) {
    unsigned int i;
    int handIndex, count;
    switch (EFFECTS.startState) {
    case 0:
        if (Ov002_CanActivateSummonFromHandList(effect, previous) == 0) {
            return -1;
        }
        if (gOv002_PlayerTypes[effect->player] == 1) {
            gOv002_Duel.dialogResult = Ov002_AiAnswerEffectPrompt(effect);
        } else {
            Ov002_AskYesNoAboutCard(MSG_ACTIVATE, effect->copy);
        }
        EFFECTS.startState++;
        return 0;
    case 1:
        if (gOv002_Duel.dialogResult == 0) {
            return -1;
        }
        Ov002_QueueCardActivation(effect->player, effect->slot, effect->copy);
        count = 0;
        i = 0;
        if (i < gOv002_Duel.players[effect->player & 1].handCount) {
            do {
                if (Ov002_CountListableCards(effect->player, effect->id, i) != 0) {
                    handIndex = i;
                    count++;
                }
                i++;
            } while (i < gOv002_Duel.players[effect->player & 1].handCount);
        }
        if (count == 0) {
            return -1;
        }
        if (count == 1) {
            effect->targets[0] = COPY(DUEL.players[effect->player & 1].hand[handIndex]);
            EFFECTS.startState = 4;
            return 0;
        }
        EFFECTS.startState++;
        return 0;
    case 2:
        Ov002_ShowPrompt(effect->player, MSG_SUMMON_FROM_HAND);
        if (gOv002_PlayerTypes[effect->player] == 1) {
            Ov002_AiPickTarget(effect->player, effect->id, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
        }
        EFFECTS.startState++;
        return 0;
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            effect->targets[0] =
                    COPY(DUEL.players[DUEL.selectedPlayer & 1].hand[DUEL.selectedIndex]);
            EFFECTS.startState++;
            return 0;
        }
        EFFECTS.startState--;
        return 0;
    case 4:
        Ov002_QueueShowHandCard(effect->player, effect->targets[0]);
        Ov002_QueueAddPlayerEffect(effect->player, effect->id, 5, effect->copy);
        return 1;
    }
    return 0;
}
