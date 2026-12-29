#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_event_detail.h"
#include "../game/card_data.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"

int Ov002_StartHeartOfTheUnderdog(Ov002Effect *self, Ov002Effect *previous) {
    u32 i;
    /* Walk the chain base alongside the separate event details label. */
    unsigned char *cursor;
    Ov002EventDetail *entry;
    switch (EFFECTS.startState) {
    case 0:
        Ov002_QueueSetSlotFlag(self->player, self->slot, 5, 0);
        if (Ov002_CanActivateEffect(self, previous) == 0) {
            return -1;
        }
        i = 0;
        cursor = (unsigned char *)&EFFECTS;
        if (i < EFFECTS.eventCount) {
            entry = gOv002_Chain_EventDetails;
            do {
                if (cursor[0x5dc] == EVENT_CARD_DRAWN && entry->draw.player == self->player &&
                        Card_GetFrame(gOv002_Duel.records[entry->draw.copy].id) == 0 &&
                        Ov002_FindInHand(self->player, entry->draw.copy) >= 0) {
                    self->targets[0] = entry->draw.copy;
                    EFFECTS.startState++;
                    return 0;
                }
                i++;
                cursor++;
                entry++;
            } while (i < EFFECTS.eventCount);
        }
        return -1;
    case 1:
        if (gOv002_PlayerTypes[self->player] == 1) {
            gOv002_Duel.dialogResult = Ov002_AiAnswerEffectPrompt(self);
        } else {
            Ov002_AskYesNoAboutCard(MSG_ACTIVATE, self->copy);
        }
        EFFECTS.startState++;
        return 0;
    case 2:
        if (gOv002_Duel.dialogResult == 0) {
            return -1;
        }
        Ov002_QueueCardActivation(self->player, self->slot, self->copy);
        Ov002_QueueShowHandCard(self->player, self->targets[0]);
        EFFECTS.startState++;
        return 0;
    default:
        return 1;
    }
}
