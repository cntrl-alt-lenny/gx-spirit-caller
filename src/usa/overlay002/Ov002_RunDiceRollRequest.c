#include "../game/ov002_turn.h"

enum { DICE_RE_ROLL = 0x16a5 };

extern int Card_IsArchfiend(int id);
extern int Ov002_AskYesNo(int text);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int Ov002_MatchesArchfiendDieRoll(int id, int roll);
extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_RunDiceRollRequest(void) {
    int player = DUEL.requestPlayer;
    int count = DUEL.requestValues[1] + 1;
    int slotOrId = DUEL.requestValues[0];
    int i;
    int reroll;
    switch (DUEL.requestState) {
    case 0:
        for (i = 0; i < count; i++) {
            DUEL.replyValues[i] = Ov002_Random(6) + 1;
            Ov002_QueueCommand((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_DIE_ROLL,
                    slotOrId, DUEL.replyValues[i], 0);
        }
        DUEL.requestState++;
        return 0;
    case 1:
        if (Ov002_SlotHasEffectKind(player, PLAYER_EFFECTS, DICE_RE_ROLL, 1) &&
                !Ov002_SlotHasEffectKind(player, PLAYER_EFFECTS, DICE_RE_ROLL, 2)) {
            if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
                reroll = DUEL.replyValues[0] <= 3 ? 1 : 0;
                if (slotOrId <= FIELD_SLOT) {
                    slotOrId = Ov002_GetSlotCardId(player, slotOrId);
                    if (Card_IsArchfiend(slotOrId)) {
                        reroll = Ov002_MatchesArchfiendDieRoll(slotOrId, DUEL.replyValues[0]) == 0
                                         ? 1
                                         : 0;
                    }
                }
                DUEL.dialogResult = reroll;
            } else {
                Ov002_AskYesNo(0x120);
            }
            DUEL.requestState++;
            return 0;
        }
        return 1;
    case 2:
        if (!DUEL.dialogResult) {
            return 1;
        }
        Ov002_QueueShowCardEffect(player, DICE_RE_ROLL);
        Ov002_AddPlayerEffect(player, DICE_RE_ROLL, 2, 0);
        DUEL.requestState = 0;
        return 0;
    }
    return 0;
}
