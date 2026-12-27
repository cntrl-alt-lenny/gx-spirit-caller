#include "game/ov002_rewards.h"
/* Ov002_DrawResultRow: draw one line of the bonus list into its row of the
 * 16-row ring, unless that row already shows it. Returns how many rows the
 * line took (a label too wide for one row continues on the next), or 0 when
 * the line does not apply. */
#include <nitro/mi.h>
#include <runtime/stdio.h>
#include <nitro/g2.h>

typedef struct { unsigned int f_0, f_4; } Dims02001e94;
typedef struct {
    Dims02001e94 size;
    unsigned int width;
    char padc[0x1c];
    const char *rest;           /* the text that did not fit */
    int pad2c[2];
} Text;

typedef struct {
    unsigned int pad0;
    unsigned int language:3;
    unsigned int :29;
    unsigned int pad8[0x297];
    unsigned int flags;
} Settings;
typedef struct { char bytes[3]; } Digit;    /* one two-byte character */

extern Settings gSave;
extern int gSharedState[];
extern unsigned short data_0210594c[];
extern Text gTextState;
extern const char data_ov002_022cc8e0[];
extern const Digit data_ov002_022ca528;

extern void Text_InitArea(Text *text, int width, int height);
extern void Text_SetLanguage(int language);
extern int Text_IsFinished(void *text);
extern void Text_WriteMap(Dims02001e94 *text, unsigned short *map, int firstTile, int palette);
extern void Text_DrawWithOutline(Text *text, const char *string, char *tiles, int x, int y,
        int size);
extern unsigned int Duel_GetBaseResultAmount(int i);
extern const char *GameText_Get(int id);
extern int Ov002_IsNewDuelBonus(int bonus);
extern int Ov002_GetResultAmount(Ov002Rewards *p, int kind);

#define SPIRIT ((gSave.flags & 0x1f00000) >> 20)

int Ov002_DrawResultRow(Ov002Rewards *p, int index, int kind) {
    int rows = 1;
    int colour;
    char *dst;
    Digit digit;
    char rateText[256];
    char amountText[256];

    if (kind == RESULT_SPIRIT_EXP && SPIRIT == 0) {
        return 0;
    }
    index &= 15;
    if (kind != p->rows[index + RESULT_CACHE_START]) {
        if (kind & RESULT_CONTINUATION) {
            kind &= 0x7fff;
            index = (index - 1) & 15;
        }
        p->rows[index + RESULT_CACHE_START] = kind;
        dst = (char *)G2S_GetBG2CharPtr() + 0x40 + index * 0x680;
        Text_InitArea(&gTextState, 26, 2);
        MIi_CpuClearFast(0, dst, 0x680);
        if (kind == RESULT_PLAYER_EXP && SPIRIT == 4) {
            int rate, bonus;
            rate = data_0210594c[0x4c] * 4 + 102;
            bonus = Duel_GetBaseResultAmount(gSharedState[0x2e9]);
            sprintf(rateText, data_ov002_022cc8e0, GameText_Get(kind + 0x838), bonus, rate);
            Text_DrawWithOutline(&gTextState, rateText, dst, 1, 2, 12);
        } else if (kind == RESULT_POINTS && SPIRIT == 1) {
            sprintf(amountText, data_ov002_022cc8e0, GameText_Get(kind + 0x838), p->total,
                    data_0210594c[0x40] * 4 + 102);
            Text_DrawWithOutline(&gTextState, amountText, dst, 1, 2, 12);
        } else {
            switch (kind) {
            case RESULT_PLAYER_EXP:
                Text_DrawWithOutline(&gTextState, GameText_Get(kind + 0x838), dst, 1, 2, 12);
                break;
            case RESULT_SPIRIT_EXP:
                Text_DrawWithOutline(&gTextState, GameText_Get(0x8b7), dst, 1, 2, 12);
                break;
            default:
                Text_DrawWithOutline(&gTextState, GameText_Get(kind + 0x837), dst, 1, 2, 12);
                break;
            }
        }
        colour = 0;
        if (kind == RESULT_PLAYER_EXP || kind == RESULT_SPIRIT_EXP) {
            colour = 3;
        } else if (kind == 3 || kind == RESULT_POINTS) {
            colour = 4;
        } else if (Ov002_IsNewDuelBonus(kind - 4)) {
            colour = 2;
        }
        if (!Text_IsFinished(&gTextState) || gTextState.width >= 182 || kind == RESULT_PLAYER_EXP ||
                kind == RESULT_SPIRIT_EXP) {
            Text_WriteMap(&gTextState.size, (unsigned short *)((char *)G2S_GetBG2ScrPtr() + index *
                    128), index * 52 + 2, colour);
            index = (index + 1) & 15;
            p->rows[index + RESULT_CACHE_START] = kind | RESULT_CONTINUATION;
            dst = (char *)G2S_GetBG2CharPtr() + 0x40 + index * 0x680;
            MIi_CpuClearFast(0, dst, 0x680);
            if (!Text_IsFinished(&gTextState)) {
                Text_DrawWithOutline(&gTextState, gTextState.rest, dst, 1, 2, 12);
            }
            rows++;
        }
        int value = Ov002_GetResultAmount(p, kind);
        if (kind == RESULT_PLAYER_EXP || kind == RESULT_SPIRIT_EXP || kind == RESULT_POINTS ||
                value > 0) {
            int x;
            Text_SetLanguage(0);
            x = 194;
            do {
                digit = data_ov002_022ca528;
                digit.bytes[1] += value % 10;
                Text_DrawWithOutline(&gTextState, digit.bytes, dst, x, 2, 12);
                value /= 10;
                x -= 10;
            } while (value != 0);
            Text_SetLanguage(gSave.language);
        }
        Text_WriteMap(&gTextState.size, (unsigned short *)((char *)G2S_GetBG2ScrPtr() + index *
                128), index * 52 + 2, colour);
    }
    return rows;
}
