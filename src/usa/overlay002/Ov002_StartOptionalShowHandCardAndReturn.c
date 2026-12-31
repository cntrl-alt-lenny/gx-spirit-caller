#include "../game/ov002_chain_state.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartOptionalShowHandCardAndReturn(Ov002Effect *self, Ov002Effect *arg) {
    switch (gOv002_Chain.startState) {
    default: {
        int result = Ov002_StartOptionalActivation(self, arg);
        if (result != 1) {
            return result;
        }
        gOv002_Chain.startState = 10;
        return 0;
    }
    case 10:
        Ov002_ShowPrompt(self->player, MSG_MONSTER_TO_DECK);
        if (gOv002_PlayerTypes[self->player] == 1) {
            Ov002_AiPickTarget(self->player, 2, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
        }
        gOv002_Chain.startState++;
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
        gOv002_Chain.startState--;
        return 0;
    }
}
