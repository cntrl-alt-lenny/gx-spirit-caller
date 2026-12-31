/* For the second row of a line, the row before it is compared with what is shown. The European
 * version compares the second row itself. */
#include "game/ov002_result_digit.h"
#include "../game/ov002_strings.h"
#include "../game/ov002_rewards.h"
#include "../game/scene2d.h"
#include "../game/story_events.h"
#include <nitro/mi.h>
#include <runtime/stdio.h>
#include <nitro/g2.h>

/* Only the first character is copied. The array of "../game/ov002_zero_digits.h" changes the loads. */
extern const Ov002ResultDigit gOv002_ResultZeroDigits;

#define SPIRIT ((gSave.looks & LOOKS_SPIRIT) >> 20)

/* Draws one line of the bonus list into its row of the 16-row ring, unless that row already shows
   it. Returns the rows it took: 2 when it draws an experience line or a wide label, else 1, and 0
   for the spirit experience line without a spirit. */
int Ov002_DrawResultRow(Ov002Rewards *rewards, int row, int line) {
    int used = 1;
    int palette;
    char *dst;
    Ov002ResultDigit digit;
    char rateText[256];
    char amountText[256];

    if (line == RESULT_SPIRIT_EXP && SPIRIT == 0) {
        return 0;
    }
    if (line & RESULT_CONTINUATION) {
        row = (row - 1) & 15;
        line &= 0x7fff;
    }
    row &= 15;
    if (line != rewards->rows[row + RESULT_CACHE_START]) {
        rewards->rows[row + RESULT_CACHE_START] = line;
        dst = (char *)G2S_GetBG2CharPtr() + 0x40 + row * 0x680;
        Text_InitArea(&gTextState, 26, 2);
        MIi_CpuClearFast(0, dst, 0x680);
        if (line == RESULT_PLAYER_EXP && SPIRIT == 4) {
            int rate, bonus;
            rate = gSave.spiritStates[3].level * 4 + 102;
            bonus = Duel_GetBaseResultAmount(gSharedState.opponentLevel);
            sprintf(rateText, gOv002_ResultRateFormat, GameText_Get(line + 0x838), bonus, rate);
            Text_DrawWithOutline(&gTextState, rateText, dst, 1, 2, 12);
        } else if (line == RESULT_POINTS && SPIRIT == 1) {
            sprintf(amountText, gOv002_ResultRateFormat, GameText_Get(line + 0x838), rewards->total,
                    gSave.spiritStates[0].level * 4 + 102);
            Text_DrawWithOutline(&gTextState, amountText, dst, 1, 2, 12);
        } else {
            switch (line) {
            case RESULT_PLAYER_EXP:
                Text_DrawWithOutline(&gTextState, GameText_Get(line + 0x838), dst, 1, 2, 12);
                break;
            case RESULT_SPIRIT_EXP:
                Text_DrawWithOutline(&gTextState, GameText_Get(0x8b7), dst, 1, 2, 12);
                break;
            default:
                Text_DrawWithOutline(&gTextState, GameText_Get(line + 0x837), dst, 1, 2, 12);
                break;
            }
        }
        palette = 0;
        if (line == RESULT_PLAYER_EXP || line == RESULT_SPIRIT_EXP) {
            palette = 3;
        } else if (line == 3 || line == RESULT_POINTS) {
            palette = 4;
        } else if (Ov002_IsNewDuelBonus(line - 4)) {
            palette = 2;
        }
        if (!Text_IsFinished(&gTextState) || (u32)gTextState.x >= 182 || line == RESULT_PLAYER_EXP ||
                line == RESULT_SPIRIT_EXP) {
            Text_WriteMap(&gTextState, (unsigned short *)((char *)G2S_GetBG2ScrPtr() + row * 128),
                    row * 52 + 2, palette);
            row = (row + 1) & 15;
            rewards->rows[row + RESULT_CACHE_START] = line | RESULT_CONTINUATION;
            dst = (char *)G2S_GetBG2CharPtr() + 0x40 + row * 0x680;
            MIi_CpuClearFast(0, dst, 0x680);
            if (!Text_IsFinished(&gTextState)) {
                Text_DrawWithOutline(&gTextState, gTextState.rest, dst, 1, 2, 12);
            }
            used++;
        }
        int value = Ov002_GetResultAmount(rewards, line);
        if (line == RESULT_PLAYER_EXP || line == RESULT_SPIRIT_EXP || line == RESULT_POINTS ||
                value > 0) {
            int x;
            Text_SetWidthModeForLanguage(0);
            x = 194;
            do {
                digit = gOv002_ResultZeroDigits;
                digit.bytes[1] += value % 10;
                Text_DrawWithOutline(&gTextState, digit.bytes, dst, x, 2, 12);
                value /= 10;
                x -= 10;
            } while (value != 0);
            Text_SetWidthModeForLanguage(gSave.language);
        }
        Text_WriteMap(&gTextState, (unsigned short *)((char *)G2S_GetBG2ScrPtr() + row * 128),
                row * 52 + 2, palette);
    }
    return used;
}
