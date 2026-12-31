#include "../game/ov002_chain_state.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_slot_effects.h"

extern unsigned int Card_GetLevel(int id);
struct Ov002Effect;
int Ov002_ResolveAncientGearFactory(Ov002Effect *self, struct Ov002Effect *q) {
    switch (gOv002_Chain.resolveResult) {
    case 128:
        if (!Ov002_CanActivateEffect(self, q)) {
            return 0;
        }
        Ov002_ShowPrompt(self->player, 0x49);
        return 127;
    case 127:
        if (gOv002_PlayerTypes[self->player] == 1) {
            Ov002_AiPickTarget(self->player, self->id, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
        }
        return 126;
    case 126: {
        Ov002CardWord *key;
        if (!Ov002_IsTargetPicked()) {
            return 128;
        }
        key = gOv002_Duel.players[self->player & 1].hand;
        key += gOv002_Duel.selectedIndex;
        self->targets[0] = key->index * 2 + key->player;
        self->targets[1] = Ov002_GetHandCardLevel(self->player, self->targets[0]) * 2;
        Ov002_QueueShowHandCard(self->player, self->targets[0]);
        return 125;
    }
    case 125:
        Ov002_ShowPrompt(self->player, MSG_REMOVE_FROM_GRAVE);
        Ov002_BeginEventGroup();
        return 124;
    case 124:
        Ov002_OpenCardList(self->player, LIST_CHOOSE_ONE, self->id, self->targets[1] << 16);
        return 123;
    case 123:
        Ov002_QueueRemoveFromPlayByGraveCopy(self->player, Ov002_GetChosenListCard(), 0);
        self->targets[1] -= Card_GetLevel(((Ov002CardWord *)Ov002_GetChosenListCard())->id);
        return self->targets[1] ? 124 : 122;
    case 122:
        Ov002_QueueAddPlayerEffect(self->player, self->id, 1, self->targets[0]);
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
