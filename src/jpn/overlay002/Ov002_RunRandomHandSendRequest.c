#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern unsigned int Ov002_Random(unsigned int upperBound);
extern void Ov002_QueueCommand(unsigned short command, unsigned short, unsigned short,
        unsigned short);
extern void Ov002_DiscardHandCard(int, int, int);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void Ov002_QueueShowTargetCopy(int player, int area, int copy);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);

int Ov002_RunRandomHandSendRequest(int side, int opposingEffect, int count, int discard) {
    int index;
    Ov002CardWord *card;
    switch (DUEL.requestState) {
    case 0:
        DUEL.replyValues[1] = count;
        if (count == 0 || DUEL.players[side & 1].handCount == 0) {
            return 1;
        }
        func_ov002_021e2a4c();
        DUEL.requestState++;
        return 0;
    case 1:
        if (DUEL.replyValues[1] && DUEL.players[side & 1].handCount) {
            index = Ov002_Random(DUEL.players[side & 1].handCount);
            Ov002_QueueCommand(
                    (side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CYCLE_HAND_HIGHLIGHT, 0, 0, 0);
            card = &DUEL.players[side & 1].hand[index];
            Ov002_QueueShowTargetCopy(side, HAND, COPY_AT(card));
            if (discard) {
                Ov002_DiscardHandCard(side, index, opposingEffect);
            } else {
                Ov002_SendHandCardToGrave(side, card, opposingEffect != 0);
            }
            DUEL.replyValues[0] = COPY_AT(card);
            DUEL.replyValues[1]--;
            return 0;
        }
        DUEL.requestState++;
        return 0;
    case 2:
        func_ov002_021e2b6c();
        return 1;
    }
    return 1;
}
