#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern int Ov002_FilterHandDiscardOrSend(int player, int area, int index);
extern int func_ov002_021ae690(int text);
extern void Ov002_DiscardHandCard(int, int, int);
extern void Ov002_DiscardHandCardForHandLimit(int, int);
extern void func_ov002_021d792c(int, int);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void func_ov002_021d7b50(int, int);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void Ov002_StartKind9CardSelection(int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AiPickTarget(int player, int policy, int (*filter)(int, int, int));
extern int Ov002_StartScreenCommand(int command, int args, int, int);

int Ov002_RunHandDiscardOrSendRequest(int side, int count, int flags) {
    int asCost;
    u32 i;
    int hasChoice = 0;
    i = 0;
    int monstersOnly = flags & 1;
    int opposingEffect = flags & 2;
    int spellsOnly = flags & 8;
    asCost = flags & 16;
    int send = flags & 32;
    int handLimit = flags & 128;
    if (i < DUEL.players[side & 1].handCount) {
        do {
            if (Ov002_FilterHandDiscardOrSend(side, HAND, i)) {
                hasChoice = 1;
                break;
            }
            i++;
        } while (i < DUEL.players[side & 1].handCount);
    }
    switch (DUEL.requestState) {
    case 0:
        if (!hasChoice) {
            return 1;
        }
        func_ov002_021e2a4c();
        DUEL.replyValues[1] = count;
        DUEL.requestState++;
    case 1:
        if (PLAYER_TYPE[side] == 0) {
            if (send) {
                func_ov002_021ae690(0x3d);
            } else if (spellsOnly) {
                func_ov002_021ae690(0x14);
            } else if (monstersOnly) {
                func_ov002_021ae690(0x29);
            } else {
                func_ov002_021ae690(0xeb);
            }
        }
        DUEL.requestState++;
        return 0;
    case 2:
        if (!DUEL.replyValues[1] || !hasChoice) {
            func_ov002_021e2b6c();
            return 1;
        }
        if (PLAYER_TYPE[side] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(side, (!asCost && !handLimit) + 2, Ov002_FilterHandDiscardOrSend);
        } else {
            u32 index = DUEL.players[side & 1].handCount - 1;
            if (index >= DUEL.selectedIndex - 1) {
                index = DUEL.selectedIndex - 1;
            }
            Ov002_StartScreenCommand(SCREEN_POINT_TO_SLOT, side, HAND, index);
            Ov002_StartKind9CardSelection((int)Ov002_FilterHandDiscardOrSend);
        }
        DUEL.requestState++;
        return 0;
    case 3:
        if (Ov002_IsTargetPicked()) {
            DUEL.replyValues[2] = DUEL.selectedIndex;
            DUEL.requestState++;
            return 0;
        }
        DUEL.requestState -= 2;
        return 0;
    case 4:
        if (send) {
            int selected = DUEL.replyValues[2];
            if (asCost) {
                func_ov002_021d7b50(side, selected);
            } else {
                Ov002_SendHandCardToGrave(side, &DUEL.players[side & 1].hand[selected],
                        opposingEffect != 0);
            }
        } else {
            int selected = DUEL.replyValues[2];
            if (handLimit) {
                Ov002_DiscardHandCardForHandLimit(side, selected);
            } else if (asCost) {
                func_ov002_021d792c(side, selected);
            } else {
                Ov002_DiscardHandCard(side, selected, opposingEffect);
            }
        }
        DUEL.replyValues[1]--;
        DUEL.requestState -= 2;
        return 0;
    }
    return 0;
}
