#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

/* Table handler: the second argument is passed on, though the callee ignores it. */
extern int Ov002_ResolveReturnTargetToHand(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);

/* targets[2] is the option chosen: 1 returns the target to the hand. 2 is for the opponent's
 * top deck card: a player of type 0 sees it in a list. On a non-zero reply, command 87 is queued
 * for that card; the computer always replies 1. EFFECTS.targetIndex keeps the reply. */
int Ov002_ResolveDarkScorpionChickTheYellow(Ov002Effect *effect, Ov002Effect *previous) {
    switch (effect->targets[2]) {
    case 1:
        return Ov002_ResolveReturnTargetToHand(effect, previous);
    case 2:
        switch (EFFECTS.resolveResult) {
        case 0x80:
            if (DUEL.players[(1 - effect->player) & 1].deckCount == 0) {
                return 0;
            }
            if (PLAYER_TYPE[effect->player] == 0) {
                Ov002_OpenCardList(effect->player, 5, effect->id, 0);
            }
            return 0x7f;
        case 0x7f:
            if (DUEL.players[(1 - effect->player) & 1].deckCount < 2) {
                return 0;
            }
            if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
                DUEL.dialogResult = 1;
            } else {
                Ov002_AskFromFourOptions(0x126, 0x1b6, 0x1b7, 0, 0, 15);
            }
            return 0x7e;
        case 0x7e:
            EFFECTS.targetIndex = DUEL.dialogResult;
            Ov002_RequestShowSelection(
                    1 - effect->player, effect->id, DUEL.dialogResult + 3);
            return 0x7d;
        case 0x7d:
            if (EFFECTS.targetIndex != 0) {
                u32 player = 1 - effect->player;
                u32 playerBit = player ? DUEL_CMD_PLAYER_BIT : 0;
                Ov002CardWord *card = DUEL.players[player & 1].deck;
                Ov002_QueueCommand((u16)(DUEL_CMD_REORDER_DECK_CARD | playerBit), DECK,
                        (u16)(card->index * 2 + card->player), 1);
            }
            return 0;
        }
    }
    return 0;
}
