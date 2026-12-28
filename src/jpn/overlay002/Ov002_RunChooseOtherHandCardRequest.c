#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

enum { FENGSHENG_MIRROR = 0x1509, TRAP_DUSTSHOOT = 0x1546, NEO_SPACIAN_AQUA_DOLPHIN = 0x1a70 };

extern void Ov002_ShowPrompt(int player, int text);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern void Ov002_QueueCommand(unsigned short command, unsigned short a, unsigned short b,
        unsigned short c);
extern void Ov002_QueueShowTargetCopy(int player, int area, int copy);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterOtherHandCard(int player, int area, int unusedIndex);
extern int Ov002_FilterFengshengMirrorSpirit(int player, int area, int index);
extern int Ov002_FilterOtherHandMonster(int player, int area, int index);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);

int Ov002_RunChooseOtherHandCardRequest(int player, int effectId, int reveal) {
    int (*filter)(int, int, int) = Ov002_FilterOtherHandCard;
    int opponent;
    Ov002CardWord *card;
    switch (effectId) {
    case FENGSHENG_MIRROR:
        filter = Ov002_FilterFengshengMirrorSpirit;
        break;
    case 0x14ab:
    case TRAP_DUSTSHOOT:
    case NEO_SPACIAN_AQUA_DOLPHIN:
        filter = Ov002_FilterOtherHandMonster;
        break;
    }
    switch (DUEL.requestState) {
    case 0:
        if (DUEL.players[(1 - player) & 1].handCount == 0) {
            DUEL.replyValues[0] = 0xffff;
        }
        Ov002_ShowPrompt(player, 0xf4);
        DUEL.requestState++;
        return 0;
    case 1:
        if (reveal) {
            Ov002_QueueSetHandOpen(1 - player, 1);
        }
        DUEL.requestState++;
        return 0;
    case 2:
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            if (reveal) {
                Ov002_AiPickTarget(player, effectId, filter);
            } else {
                opponent = 1 - player;
                Ov002_QueueCommand(
                        (opponent ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CYCLE_HAND_HIGHLIGHT, 0, 0,
                        0);
                DUEL.replyValues[0] = Ov002_Random(DUEL.players[opponent & 1].handCount);
                DUEL.requestState = 4;
                return 0;
            }
        } else {
            Ov002_StartKind7LocalSelection(filter);
        }
        DUEL.requestState++;
        return 0;
    case 3:
        if (!Ov002_IsTargetPicked()) {
            DUEL.requestState = 0;
            return 0;
        }
        DUEL.replyValues[0] = DUEL.selectedIndex;
        DUEL.requestState++;
        return 0;
    case 4:
        opponent = 1 - player;
        card = &DUEL.players[opponent & 1].hand[DUEL.replyValues[0]];
        Ov002_QueueShowTargetCopy(opponent, HAND, COPY_AT(card));
        DUEL.requestState++;
        return 0;
    case 5:
        if (reveal) {
            Ov002_QueueSetHandOpen(1 - player, 0);
        }
        DUEL.requestState++;
        return 0;
    }
    return 1;
}
