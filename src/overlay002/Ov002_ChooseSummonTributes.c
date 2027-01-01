#include "game/ov002_summon.h"
#include "game/ov002_prompt.h"
#include "game/ov002_ai_targets.h"
#include "game/ov002_card_search.h"
#include "game/ov002_dialog_text.h"
#include "game/ov002_field_selection.h"
#include "game/ov002_summon_materials.h"
#include "game/ov002_summon_rules.h"

enum { SCREEN_PICK_TRIBUTE = 0x28, SCREEN_CANCEL_TRIBUTES = 0x29 };
enum { ASK_ONE = 10, CHOOSE_ONE, RECORD_ONE };
enum { ASK_TWO = 20, CHOOSE_TWO, RECORD_TWO, DOUBLE_FOR_TWO };
enum { ASK_THREE = 30, CHOOSE_THREE, RECORD_THREE, DOUBLE_FOR_THREE };

/* Chooses the tributes for SUMMON.card into SUMMON.list: 1 when done, -1 when the player declines.
 * Phase 0 takes the group for the Level: none, one or two; the group for three is set by a caller.
 * Each group asks, chooses, records, and asks whether a monster counts as two. A double tribute
 * stores the same place twice. Cancelling a pick restarts that group. */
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
