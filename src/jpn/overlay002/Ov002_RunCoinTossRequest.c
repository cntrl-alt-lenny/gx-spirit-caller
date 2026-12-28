#include "../game/ov002_turn.h"

enum { SECOND_COIN_TOSS = 0x150f };

extern int Ov002_AskYesNo(int text);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_GetDuelRecord(int id);
extern void Ov002_SetDuelRecord(int id, int value);
extern void Ov002_UpdateDuelRecordMax(int id, int value);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueShowActiveCardEffects(int player, int cardId);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

/* The first reply packs one bit per toss. The second counts predictions that matched. */
int Ov002_RunCoinTossRequest(void) {
    int packed = DUEL.requestValues[1];
    int player = DUEL.requestPlayer;
    int count = packed & 255;
    int prediction = (packed >> 8) & 255;
    int slot = DUEL.requestValues[0];
    int i;
    switch (DUEL.requestState) {
    case 0:
        DUEL.replyValues[0] = 0;
        DUEL.replyValues[1] = 0;
        for (i = 0; i < count; i++) {
            int toss = Ov002_Random(2);
            DUEL.replyValues[0] = toss + (DUEL.replyValues[0] << 1);
            DUEL.replyValues[1] += toss == prediction ? 1 : 0;
        }
        Ov002_QueueCommand((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_COIN_TOSSES, slot,
                ((u8)count | ((u8)prediction << 8)), DUEL.replyValues[0]);
        DUEL.requestState++;
        return 0;
    case 1:
        if (Ov002_CountActiveCardsOf(player, SECOND_COIN_TOSS, -1) &&
                !Ov002_SlotHasEffect(player, PLAYER_EFFECTS, SECOND_COIN_TOSS)) {
            if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
                DUEL.dialogResult = DUEL.replyValues[1] <= count / 2 ? 1 : 0;
            } else {
                Ov002_AskYesNo(0x11f);
            }
            DUEL.requestState++;
            return 0;
        }
        break;
    case 2:
        if (DUEL.dialogResult) {
            Ov002_QueueShowActiveCardEffects(player, SECOND_COIN_TOSS);
            Ov002_AddPlayerEffect(player, SECOND_COIN_TOSS, 1, 0);
            DUEL.requestState = 0;
            return 0;
        }
        break;
    }
    if (player == DUEL_INFO.localPlayer) {
        if (DUEL.replyValues[1] > count / 2) {
            Ov002_AddToDuelRecord(0x33, 1);
            Ov002_UpdateDuelRecordMax(0x34, Ov002_GetDuelRecord(0x33));
        } else {
            Ov002_SetDuelRecord(0x33, 0);
        }
    }
    return 1;
}
