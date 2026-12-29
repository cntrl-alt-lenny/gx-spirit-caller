#include "../game/story_events.h"
#include "../game/save.h"
#include "../game/duel_select_text.h"

#include <nitro/g2.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

/* This view of SharedState has unsigned menu indices and two bits in the
 * padding at 0xe64 for the palette and ageing options. */
typedef struct {
    char pad0[0x38];
    u32 frame;
    char pad3c[0xb30];
    int step;
    u32 row;
    int drawn;
    u32 digit;
    char padb7c[8];
    u32 fieldBackground, duelType, puzzle;
    char padb90[0x10];
    int duelStep;
    char padba4[0xc];
    int timedDuel, timeLimit;
    char padbb8[4];
    int duelists[2];
    int deckIds[2];
    char padbcc[0x6c];
    u32 random;
    int player, controls[2], firstPlayer;
    char padc4c[0x218];
    unsigned paletteSwap : 1;
    unsigned aging : 1;
    unsigned : 30;
} State;
typedef struct TextState TextState;
extern State gSharedState;
typedef struct { char pad[0x54]; unsigned short pressed; unsigned short repeat; } Pad;
extern char gKeys[];
extern int gSharedState_DeckIndices[];
extern TextState gTextState;
struct CardFiles;
extern struct CardFiles gDuelSelectCardDataWork;
extern void Text_LoadFonts(int mask);
struct CardFiles;
extern int CardData_SetWork(struct CardFiles *files);
extern void GameText_Load(int);
extern int Deck_GetCount(void),Deck_GetDuelist(int index),Puzzle_GetCount(void),
        Puzzle_GetFile(int puzzle);
extern void Text_InitArea(TextState*text,int width,int height),Text_SetLanguage(int language);
extern char *GameText_Get(int id);
extern char *Deck_GetName(int index);
extern void Text_Draw(TextState *text, s8 *string, char *tiles, int x, int y, int size);
/* Draw the menu labels using the Japanese layout. */
extern void Text_DrawMixed4bpp(TextState *text, s8 *string, char *tiles, int x, int y, int size);
extern void Duel_SetUpFixedOpponent(int unused0);
extern void GameText_Free(void);
extern void CardData_Free(void);
extern void Text_FreeFonts(void);
extern void Scene_SetFunction(void*scene);
#define PAD (*(Pad *)gKeys)
#define ADJUST(value, limit, nextKey, previousKey) do { \
    int increase = (PAD.repeat & (nextKey)) && (value) < (limit); \
    int decrease = (PAD.repeat & (previousKey)) && (value) > 0; \
    int reduced = (value) - decrease; \
    (value) = reduced + increase; \
} while (0)

int Duel_RunSelectScene(void) {
    int i, number;
    int digits[5];
    s8 buf[256];

    switch (gSharedState.step) {
    case 0:
        gSharedState.player = 0;
        gSharedState.firstPlayer = 0;
        gSharedState.random = (unsigned short)gSharedState.frame;
        gSharedState.deckIds[0] = 0;
        gSharedState.deckIds[1] = 1;
        gSharedState.timedDuel = 0;
        gSharedState.timeLimit = -1;
        gSharedState.controls[0] = 0;
        gSharedState.paletteSwap = 1;
        gSharedState.step++;
        gSharedState.row = 0;
        gSharedState.drawn = 0;
        gSharedState.digit = 0;
        Text_LoadFonts(2);
        CardData_SetWork(&gDuelSelectCardDataWork);
        GameText_Load(0);
        break;
    case 1:
        if (!gSharedState.drawn || PAD.repeat) {
            State *menu;
            int player, line;
            int deck;

            gSharedState.drawn = 1;
            ADJUST(gSharedState.row, 10, 0x80, 0x40);
            switch (gSharedState.row) {
            case 0:
            case 1:
                ADJUST(gSharedState_DeckIndices[gSharedState.row], Deck_GetCount() - 1, 0x10, 0x20);
                break;
            case 2:
                ADJUST(gSharedState.controls[0], 2, 0x10, 0x20);
                break;
            case 3:
                ADJUST(gSharedState.firstPlayer, 2, 0x10, 0x20);
                break;
            case 4:
                ADJUST(gSharedState.timedDuel, 1, 0x10, 0x20);
                break;
            case 5:
                ADJUST(gSharedState.digit, 4, 0x200, 0x100);
                number = gSharedState.random;
                for (i = 0; i < 5; i++) {
                    digits[i] = number % 10;
                    number /= 10;
                }
                ADJUST(digits[gSharedState.digit], 9, 0x10, 0x20);
                gSharedState.random = 0;
                for (i = 4; i >= 0; i--) {
                    gSharedState.random = gSharedState.random * 10 + digits[i];
                }
                gSharedState.random = gSharedState.random < 0xffff ? gSharedState.random : 0xffff;
                break;
            case 6:
                ADJUST(gSharedState.duelType, 3, 0x10, 0x20);
                break;
            case 7:
                ADJUST(gSharedState.fieldBackground, 64, 0x10, 0x20);
                break;
            case 8:
                ADJUST(gSharedState.puzzle, Puzzle_GetCount() - 1, 0x10, 0x20);
                break;
            case 9:
                ADJUST(gSharedState.paletteSwap, 1, 0x10, 0x20);
                break;
            case 10:
                ADJUST(gSharedState.aging, 1, 0x10, 0x20);
                break;
            }

            line = 0;
            Text_InitArea(&gTextState, 32, 24);
            MIi_CpuClearFast(0, G2_GetBG1CharPtr(), 0x8000);
            Text_SetLanguage(0);
            menu = &gSharedState;
            for (player = 0; player < 2; player++) {
                char *name;
                deck = menu->deckIds[player];
                if (deck == 0) {
                    menu->duelists[player] = 0;
                    OS_SPrintf(buf, gDuelSelectPlayerLineFormat, player, deck,
                            gDuelSelectYouName, gDuelSelectYourDeckText);
                } else if (deck < Deck_GetCount()) {
                    menu->duelists[player] = Deck_GetDuelist(deck);
                    Text_SetLanguage(gSave.language);
                    if (menu->duelists[player] == 0) {
                        name = gSave.name;
                    } else {
                        name = GameText_Get(menu->duelists[player] + 0x578);
                    }
                    OS_SPrintf(buf, gDuelSelectLineFormat, player, deck, name, Deck_GetName(deck));
                }
                Text_Draw(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 1) * 10, 10);
                line++;
            }
            Text_SetLanguage(0);
            switch (gSharedState.controls[0]) {
            case 0:
                OS_SPrintf(buf, gDuelSelectHumanVsCpuText);
                break;
            case 1:
                OS_SPrintf(buf, gDuelSelectCpuVsCpuText);
                break;
            case 2:
                OS_SPrintf(buf, gDuelSelectCpuVsHumanText);
                break;
            }
            Text_DrawMixed4bpp(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 1) * 10, 10);
            if (gSharedState.firstPlayer < 2) {
                OS_SPrintf(buf, gDuelSelectFirstPlayerFormat, gSharedState.firstPlayer);
            } else {
                OS_SPrintf(buf, gDuelSelectJankenOrderText);
            }
            Text_DrawMixed4bpp(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 2) * 10, 10);
            OS_SPrintf(buf, gDuelSelectTimeLimitFormat,
                    gSharedState.timedDuel ? gDuelSelectTimeLimitOnText : gDuelSelectNoText);
            Text_DrawMixed4bpp(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 3) * 10, 10);
            OS_SPrintf(buf, gDuelSelectRandomFormat, gSharedState.random);
            Text_DrawMixed4bpp(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 4) * 10, 10);
            OS_SPrintf(buf, gDuelSelectFormatLabel,
                    gDuelSelectFormatNamesAndDeckPaths[gSharedState.duelType]);
            Text_DrawMixed4bpp(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 5) * 10, 10);
            OS_SPrintf(buf, gDuelSelectPlaceFormat,
                    gDuelSelectPlaceNames[gSharedState.fieldBackground]);
            Text_DrawMixed4bpp(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 6) * 10, 10);
            OS_SPrintf(buf, gDuelSelectPuzzleFormat, Puzzle_GetFile(gSharedState.puzzle));
            Text_DrawMixed4bpp(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 7) * 10, 10);
            OS_SPrintf(buf, gDuelSelectPaletteSwapFormat,
                    gSharedState.paletteSwap ? gDuelSelectOnText : gDuelSelectOffText);
            Text_DrawMixed4bpp(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 8) * 10, 10);
            OS_SPrintf(buf, gDuelSelectAgingFormat,
                    gSharedState.aging ? gDuelSelectOnText : gDuelSelectOffText);
            Text_DrawMixed4bpp(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 9) * 10, 10);
            Text_DrawMixed4bpp(&gTextState, gDuelSelectCursorText, G2_GetBG1CharPtr(),
                    0, (gSharedState.row + 1) * 10, 10);
        }
        if (PAD.pressed & 0xc00) {
            Duel_SetUpFixedOpponent(0);
            gSharedState.step++;
        } else if (PAD.pressed & 3) {
            if (gSharedState.duelType == 3) {
                Duel_SetUpPuzzle(gSharedState.puzzle, 0);
            } else {
                switch (gSharedState.controls[0]) {
                case 0:
                    gSharedState.player = 0;
                    gSharedState.controls[0] = 0;
                    gSharedState.controls[1] = 1;
                    break;
                case 1:
                    gSharedState.player = 0;
                    gSharedState.controls[0] = 1;
                    gSharedState.controls[1] = 1;
                    break;
                case 2:
                    gSharedState.player = 1;
                    gSharedState.controls[1] = 0;
                    gSharedState.controls[0] = 1;
                    break;
                }
            }
            gSharedState.timeLimit = (gSharedState.timedDuel && gSharedState.duelType == 1)
                    ? 0x23280 : -1;
            gSharedState.step++;
        }
        break;
    case 2:
        GameText_Free();
        CardData_Free();
        Text_FreeFonts();
        gSharedState.duelStep = 0;
        Scene_SetFunction(Duel_RunScene);
        return 0;
    }
    return 0;
}
