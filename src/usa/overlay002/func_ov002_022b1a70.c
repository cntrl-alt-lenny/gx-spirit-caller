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
    int pad0[2];
    unsigned int count;
    int padc[6];
    int n;
    int pad28[12];
    int amount;
    int pad5c[14];
    /* The last 16 hold the line each row shows; as an array of their own they do not match. */
    unsigned short cards[0x60 + 16];
} State;
typedef struct {
    unsigned int pad0;
    unsigned int mode:3;
    unsigned int :29;
    unsigned int pad8[0x297];
    unsigned int flags;
} Settings;
typedef struct { char bytes[3]; } Digit;    /* one two-byte character */

extern Settings gSave;
extern int gSharedState[];
extern unsigned short data_0210586c[];
extern Text gTextState;
extern const char data_ov002_022cc7ec[];
extern const Digit gOv002_ResultZeroDigits;

extern void Text_InitArea(Text *text, int columns, int rows);
extern void Text_SetLanguage(int mode);
extern int Text_IsFinished(void *text);
extern void Text_WriteMap(Dims02001e94 *size, unsigned short *dst, int tile, int color);
extern void Text_DrawWithOutline(Text *text, const char *string, char *dst, int x, int y, int font);
extern unsigned int Duel_GetBaseResultAmount(int i);
extern const char *GameText_Get(int id);
extern int Ov002_IsNewDuelBonus(int v);
extern int Ov002_GetResultAmount(State *p, int kind);

#define RULE ((gSave.flags & 0x1f00000) >> 20)

int Ov002_DrawResultRow(State *p, int index, int kind)
{
    int rows = 1;
    int color;
    char *dst;
    Digit digit;
    char rateText[256];
    char amountText[256];

    if (kind == 2 && RULE == 0)
        return 0;
    if (kind & 0x8000) {
        index = (index - 1) & 15;
        kind &= 0x7fff;
    }
    index &= 15;
    if (kind != p->cards[index + 0x60]) {
        p->cards[index + 0x60] = kind;
        dst = (char *)G2S_GetBG2CharPtr() + 0x40 + index * 0x680;
        Text_InitArea(&gTextState, 26, 2);
        MIi_CpuClearFast(0, dst, 0x680);
        if (kind == 1 && RULE == 4) {
            int rate, bonus;
            rate = data_0210586c[0x4c] * 4 + 102;
            bonus = Duel_GetBaseResultAmount(gSharedState[0x2e9]);
            sprintf(rateText, data_ov002_022cc7ec, GameText_Get(kind + 0x838), bonus, rate);
            Text_DrawWithOutline(&gTextState, rateText, dst, 1, 2, 12);
        } else if (kind == 0x75 && RULE == 1) {
            sprintf(amountText, data_ov002_022cc7ec, GameText_Get(kind + 0x838), p->amount, data_0210586c[0x40] * 4 + 102);
            Text_DrawWithOutline(&gTextState, amountText, dst, 1, 2, 12);
        } else {
            switch (kind) {
            case 1:
                Text_DrawWithOutline(&gTextState, GameText_Get(kind + 0x838), dst, 1, 2, 12);
                break;
            case 2:
                Text_DrawWithOutline(&gTextState, GameText_Get(0x8b7), dst, 1, 2, 12);
                break;
            default:
                Text_DrawWithOutline(&gTextState, GameText_Get(kind + 0x837), dst, 1, 2, 12);
                break;
            }
        }
        color = 0;
        if (kind == 1 || kind == 2)
            color = 3;
        else if (kind == 3 || kind == 0x75)
            color = 4;
        else if (Ov002_IsNewDuelBonus(kind - 4))
            color = 2;
        if (!Text_IsFinished(&gTextState) || gTextState.width >= 182 || kind == 1 || kind == 2) {
            Text_WriteMap(&gTextState.size, (unsigned short *)((char *)G2S_GetBG2ScrPtr() + index * 128), index * 52 + 2, color);
            index = (index + 1) & 15;
            p->cards[index + 0x60] = kind | 0x8000;
            dst = (char *)G2S_GetBG2CharPtr() + 0x40 + index * 0x680;
            MIi_CpuClearFast(0, dst, 0x680);
            if (!Text_IsFinished(&gTextState))
                Text_DrawWithOutline(&gTextState, gTextState.rest, dst, 1, 2, 12);
            rows++;
        }
        int value = Ov002_GetResultAmount(p, kind);
        if (kind == 1 || kind == 2 || kind == 0x75 || value > 0) {
            int x;
            Text_SetLanguage(0);
            x = 194;
            do {
                digit = gOv002_ResultZeroDigits;
                digit.bytes[1] += value % 10;
                Text_DrawWithOutline(&gTextState, digit.bytes, dst, x, 2, 12);
                value /= 10;
                x -= 10;
            } while (value != 0);
            Text_SetLanguage(gSave.mode);
        }
        Text_WriteMap(&gTextState.size, (unsigned short *)((char *)G2S_GetBG2ScrPtr() + index * 128), index * 52 + 2, color);
    }
    return rows;
}
