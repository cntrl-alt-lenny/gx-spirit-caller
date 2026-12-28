#include "game/ov002_choice_ids.h"
#include "../game/ov002_turn.h"

/* Interior label for the request and reply arrays. */
extern struct {
    char pad0[0xa0];
    u16 values[8];
    u16 reply[8];
} gOv002_DuelRequestAndReply;
#define REQUEST gOv002_DuelRequestAndReply
extern u16 gOv002_RequestReplyValues[];

extern int Ov002_FilterRequestedTribute(int player, int area, int index);
extern int Ov002_CountSlotsPassingTest(int (*test)(int, int, int));
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_TributeOwnSlots(int player, int mask);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
extern int Ov002_StartScreenCommand(int command, int args, int, int);

/* The filter reads the excluded location and type directly. A zero count just returns a pick. */
int Ov002_RunTributeChoiceRequest(int player, int excludedLocation, int count) {
    count = (u8)count;
    switch (TURN.requestState) {
    case 0:
        REQUEST.values[3] = count;
        REQUEST.reply[2] = 0;
        REQUEST.reply[1] = 0;
        if (Ov002_CountSlotsPassingTest(Ov002_FilterRequestedTribute) == 0) {
            return 1;
        }
        Ov002_ShowPrompt(player, MSG_CHOOSE_TRIBUTE);
        TURN.requestState++;
        return 0;
    case 1:
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(player, 1, Ov002_FilterRequestedTribute);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_FilterRequestedTribute);
        }
        TURN.requestState++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked() != 0) {
            /* Read these as signed words, as the original does before updating the masks. */
            int side = *(int *)&TURN.selectedPlayer;
            int slot = *(int *)&TURN.selectedArea + *(int *)&TURN.selectedIndex;
            gOv002_RequestReplyValues[side + 1] |= 1 << slot;
            if (count) {
                Ov002Slot *entry = &SLOT(side, slot);
                Ov002_StartScreenCommand(
                        0x28, side, slot, entry->card.player + (entry->card.index << 1));
            } else {
                int selectedSlot = TURN.selectedArea + TURN.selectedIndex;
                REQUEST.reply[0] = (u8)TURN.selectedPlayer | ((u8)selectedSlot << 8);
                return 1;
            }
            TURN.requestState++;
            return 0;
        }
        Ov002_StartScreenCommand(0x29, 0, 0, 0);
        TURN.requestState = 0;
        return 0;
    case 3:
        if (REQUEST.values[3] > 1) {
            REQUEST.values[3]--;
            TURN.requestState = 1;
            return 0;
        }
        Ov002_TributeOwnSlots(player, REQUEST.reply[1] | (REQUEST.reply[2] << 16));
        TURN.requestState++;
        return 0;
    }
    return 1;
}
