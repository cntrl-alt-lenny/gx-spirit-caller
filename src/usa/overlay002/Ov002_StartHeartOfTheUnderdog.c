#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_event_detail.h"

extern int gOv002_PlayerTypes[];

extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_CanActivateEffect(Ov002Effect *effect, Ov002Effect *context);
extern int Card_GetFrame(int id);
extern int Ov002_FindInHand(int player, u32 copy);
extern int Ov002_AiAnswerEffectPrompt(Ov002Effect *effect);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueShowHandCard(int player, int copy);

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
