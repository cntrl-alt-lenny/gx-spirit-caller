#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue_moves.h"

int Ov002_ResolveMagicalMallet(Ov002Effect *self) {
    int player = self->player;
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        gOv002_Chain.resolveValue = 0;
        gOv002_Chain.resolveValue2 = 0;
        player = self->player;
        if (!gOv002_Duel.players[player & 1].handCount) {
            return 0;
        }
        Ov002_ShowPrompt(player, 0x1f);
        return 0x7f;
    case 0x7f:
        if (!gOv002_Duel.players[player & 1].handCount) {
            return 0x7d;
        }
        if (gOv002_PlayerTypes[player] == 1) {
            Ov002_AiPickTarget(player, self->id, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
        }
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked()) {
            int index = gOv002_Duel.selectedIndex;
            if (player != gOv002_Duel.players[self->player & 1].hand[index].player) {
                gOv002_Chain.resolveValue2 = 1;
            }
            gOv002_Chain.resolveValue++;
            Ov002_QueueMoveCopyHandToDeck(self->player, index, 1);
            return 0x7f;
        }
        return gOv002_Chain.resolveValue ? 0x7d : 0x80;
    case 0x7d:
        Ov002_QueueDeckShuffle(player);
        if (gOv002_Chain.resolveValue2) {
            Ov002_QueueDeckShuffle(1 - player);
        }
        return 0x7c;
    case 0x7c:
        Ov002_QueueEffectDraw(player, gOv002_Chain.resolveValue);
        return 0;
    }
    return 0;
}
