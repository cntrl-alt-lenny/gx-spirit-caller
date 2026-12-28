#include "../game/ov002_summon.h"
#include "../game/ov002_prompt.h"

enum { SCREEN_PICK_TRIBUTE = 0x28, SCREEN_CANCEL_TRIBUTES = 0x29 };
enum { ASK_ONE = 10, CHOOSE_ONE, RECORD_ONE };
enum { ASK_TWO = 20, CHOOSE_TWO, RECORD_TWO, DOUBLE_FOR_TWO };
enum { ASK_THREE = 30, CHOOSE_THREE, RECORD_THREE, DOUBLE_FOR_THREE };

extern int Ov002_AskYesNo(int text);
extern int Ov002_CountsAsTwoTributes(int summoner, int id, int player, int slot);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterSummonTribute(int player, int area, int index);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);

extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);

/* A double tribute stores the same location twice. Cancelling a pick restarts that group. */
int Ov002_ChooseSummonTributes(void) {
    switch (SUMMON.phase) {
    case 0:
        switch (Ov002_GetHandCardLevel(SUMMON.player, SUMMON.copy)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            SUMMON.count = 0;
            return 1;
        case 5:
        case 6:
            if (SUMMON.option == 1) {
                SUMMON.count = 0;
                return 1;
            }
            SUMMON.phase = ASK_ONE;
            return 0;
        default:
            if (SUMMON.option == 2) {
                SUMMON.count = 0;
                return 1;
            }
            SUMMON.phase = ASK_TWO;
            return 0;
        }
    case ASK_THREE:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 1;
        } else {
            char prompt[256];
            Ov002_FormatDialogNumber(prompt, (const char *)2, 3);
            Ov002_AskYesNo((int)prompt);
        }
        SUMMON.count = 0;
        SUMMON.phase++;
        return 0;
    case CHOOSE_THREE:
        if (DUEL.dialogResult == 0) {
            return -1;
        }
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, 1, Ov002_FilterSummonTribute);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_FilterSummonTribute);
        }
        SUMMON.phase++;
        return 0;
    case RECORD_THREE:
        if (Ov002_IsTargetPicked() != 0) {
            int player = DUEL.selectedPlayer;
            int slot = DUEL.selectedArea + DUEL.selectedIndex;
            Ov002_StartScreenCommand(
                    SCREEN_PICK_TRIBUTE, player, slot, COPY(SLOT(player, slot).card));
            SUMMON.list[SUMMON.count] = (u8)player | ((u8)slot << 8);
            if (++SUMMON.count < 3) {
                if (Ov002_CountsAsTwoTributes(SUMMON.player, SUMMON.card, player, slot) != 0) {
                    if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
                        DUEL.dialogResult = 1;
                    } else {
                        Ov002_AskYesNo(0x124);
                    }
                    SUMMON.phase++;
                } else {
                    SUMMON.phase--;
                }
                return 0;
            }
            return 1;
        }
        Ov002_StartScreenCommand(SCREEN_CANCEL_TRIBUTES, 0, 0, 0);
        SUMMON.phase = ASK_THREE;
        return 0;
    case DOUBLE_FOR_THREE:
        if (DUEL.dialogResult != 0) {
            int count = SUMMON.count;
            SUMMON.list[count] = SUMMON.list[count - 1];
            if (++SUMMON.count >= 3) {
                return 1;
            }
        }
        DUEL.dialogResult = 1;
        SUMMON.phase -= 2;
        return 0;
    case ASK_TWO:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 1;
        } else {
            char prompt[256];
            Ov002_FormatDialogNumber(prompt, (const char *)2, 2);
            Ov002_AskYesNo((int)prompt);
        }
        SUMMON.count = 0;
        SUMMON.phase++;
        return 0;
    case CHOOSE_TWO:
        if (DUEL.dialogResult == 0) {
            return -1;
        }
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, 1, Ov002_FilterSummonTribute);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_FilterSummonTribute);
        }
        SUMMON.phase++;
        return 0;
    case RECORD_TWO:
        if (Ov002_IsTargetPicked() != 0) {
            int player = DUEL.selectedPlayer;
            int slot = DUEL.selectedArea + DUEL.selectedIndex;
            Ov002_StartScreenCommand(
                    SCREEN_PICK_TRIBUTE, player, slot, COPY(SLOT(player, slot).card));
            SUMMON.list[SUMMON.count] = (u8)player | ((u8)slot << 8);
            if (++SUMMON.count < 2) {
                if (Ov002_CountsAsTwoTributes(SUMMON.player, SUMMON.card, player, slot) != 0) {
                    if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
                        DUEL.dialogResult = 1;
                    } else {
                        Ov002_AskYesNo(0x124);
                    }
                    SUMMON.phase++;
                } else {
                    SUMMON.phase--;
                }
                return 0;
            }
            return 1;
        }
        Ov002_StartScreenCommand(SCREEN_CANCEL_TRIBUTES, 0, 0, 0);
        SUMMON.phase = ASK_TWO;
        return 0;
    case DOUBLE_FOR_TWO:
        if (DUEL.dialogResult != 0) {
            int count = SUMMON.count;
            SUMMON.list[count] = SUMMON.list[count - 1];
            if (++SUMMON.count >= 2) {
                return 1;
            }
        }
        DUEL.dialogResult = 1;
        SUMMON.phase -= 2;
        return 0;
    case ASK_ONE:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 1;
        } else {
            Ov002_AskYesNo(1);
        }
        SUMMON.phase++;
        return 0;
    case CHOOSE_ONE:
        if (DUEL.dialogResult == 0) {
            return -1;
        }
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, 1, Ov002_FilterSummonTribute);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_FilterSummonTribute);
        }
        SUMMON.phase++;
        return 0;
    case RECORD_ONE:
        if (Ov002_IsTargetPicked() != 0) {
            int player = DUEL.selectedPlayer;
            int slot = DUEL.selectedArea + DUEL.selectedIndex;
            Ov002_StartScreenCommand(
                    SCREEN_PICK_TRIBUTE, player, slot, COPY(SLOT(player, slot).card));
            SUMMON.count = 1;
            SUMMON.list[0] = (u8)player | ((u8)slot << 8);
            return 1;
        }
        Ov002_StartScreenCommand(SCREEN_CANCEL_TRIBUTES, 0, 0, 0);
        SUMMON.phase = ASK_ONE;
        return 0;
    }
    return -1;
}
