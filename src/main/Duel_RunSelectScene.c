#include "game/duel_kinds.h"
#include "game/duel_players.h"
#include "game/duelist_names.h"
#include "game/scene2d.h"
#include "game/text_area.h"
#include "game/card_files.h"
#include "game/shared_scene.h"
#include "game/keys.h"
#include "game/story_events.h"
#include "game/save.h"
#include "game/duel_select_text.h"

#include <nitro/g2.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

extern void Text_LoadFonts(int mask);
extern int CardData_SetWork(struct CardFiles *files);
extern void GameText_Load(int);
extern int Deck_GetCount(void),Deck_GetDuelist(int index),Puzzle_GetCount(void),
        Puzzle_GetFile(int puzzle);
extern void Text_InitArea(TextState*text,int width,int height),Text_SetWidthModeForLanguage(int language);
extern char *GameText_Get(int id);
extern char *Deck_GetName(int index);
/* Draw the menu labels using the Japanese layout. */
extern void Text_DrawMixed4bpp(TextState *text, const char *string, char *tiles, int x, int y,
    int size);
extern void Duel_SetUpFixedOpponent(int unused0);
extern void GameText_Free(void);
extern void CardData_Free(void);
extern void Text_FreeFonts(void);
extern void Scene_SetFunction(void*scene);
/* Access through the byte address keeps the separate reads of the buttons. */
#define PAD (*(Keys *)(char *)&gKeys)
#define ADJUST(value, limit, nextKey, previousKey) do { \
    int increase = (PAD.repeated & (nextKey)) && (value) < (limit); \
    int decrease = (PAD.repeated & (previousKey)) && (value) > 0; \
    int reduced = (value) - decrease; \
    (value) = reduced + increase; \
} while (0)

/* The duel test menu: rows 0-1 the two decks, 2 who plays, 3 who begins, 4 clock, 5 random seed
 * (L and R choose the digit), 6 duel type, 7 field, 8 puzzle, 9 palette swap, 10 aging. A or B
 * starts the duel, X or Y one against a fixed opponent. */
int Duel_RunSelectScene(void) {
    int i, number;
    int digits[5];
    char buf[256];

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
        gSharedState.menuRow = 0;
        gSharedState.menuDrawn = 0;
        gSharedState.menuDigit = 0;
        Text_LoadFonts(2);
        CardData_SetWork(&gDuelSelectCardDataWork);
        GameText_Load(0);
        break;
    case 1:
        if (!gSharedState.menuDrawn || PAD.repeated) {
            SharedState *menu;
            int player, line;
            int deck;

            gSharedState.menuDrawn = 1;
            ADJUST(gSharedState.menuRow, 10, KEY_DOWN, KEY_UP);
            switch (gSharedState.menuRow) {
            case 0:
            case 1:
                ADJUST(gSharedState_DeckIndices[gSharedState.menuRow], Deck_GetCount() - 1,
                    KEY_RIGHT, KEY_LEFT);
                break;
            case 2:
                ADJUST(gSharedState.controls[0], 2, KEY_RIGHT, KEY_LEFT);
                break;
            case 3:
                ADJUST(gSharedState.firstPlayer, 2, KEY_RIGHT, KEY_LEFT);
                break;
            case 4:
                ADJUST(gSharedState.timedDuel, 1, KEY_RIGHT, KEY_LEFT);
                break;
            case 5:
                ADJUST(gSharedState.menuDigit, 4, KEY_L, KEY_R);
                number = gSharedState.random;
                for (i = 0; i < 5; i++) {
                    digits[i] = number % 10;
                    number /= 10;
                }
                ADJUST(digits[gSharedState.menuDigit], 9, KEY_RIGHT, KEY_LEFT);
                gSharedState.random = 0;
                for (i = 4; i >= 0; i--) {
                    gSharedState.random = gSharedState.random * 10 + digits[i];
                }
                gSharedState.random = gSharedState.random < 0xffff ? gSharedState.random : 0xffff;
                break;
            case 6:
                ADJUST(gSharedState.menuDuelType, DUEL_PUZZLE, KEY_RIGHT, KEY_LEFT);
                break;
            case 7:
                ADJUST(gSharedState.fieldBackground, 64, KEY_RIGHT, KEY_LEFT);
                break;
            case 8:
                ADJUST(gSharedState.menuPuzzle, Puzzle_GetCount() - 1, KEY_RIGHT, KEY_LEFT);
                break;
            case 9:
                ADJUST(gSharedState.paletteSwap, 1, KEY_RIGHT, KEY_LEFT);
                break;
            case 10:
                ADJUST(gSharedState.aging, 1, KEY_RIGHT, KEY_LEFT);
                break;
            }

            line = 0;
            Text_InitArea(&gTextState, 32, 24);
            MIi_CpuClearFast(0, G2_GetBG1CharPtr(), 0x8000);
            Text_SetWidthModeForLanguage(0);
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
                    Text_SetWidthModeForLanguage(gSave.language);
                    if (menu->duelists[player] == 0) {
                        name = gSave.name;
                    } else {
                        name = GameText_Get(menu->duelists[player] + TEXT_DUELISTS);
                    }
                    OS_SPrintf(buf, gDuelSelectLineFormat, player, deck, name, Deck_GetName(deck));
                }
                Text_Draw(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 1) * 10, 10);
                line++;
            }
            Text_SetWidthModeForLanguage(0);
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
                    gDuelSelectFormatNamesAndDeckPaths[gSharedState.menuDuelType]);
            Text_DrawMixed4bpp(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 5) * 10, 10);
            OS_SPrintf(buf, gDuelSelectPlaceFormat,
                    gDuelSelectPlaceNames[gSharedState.fieldBackground]);
            Text_DrawMixed4bpp(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 6) * 10, 10);
            OS_SPrintf(buf, gDuelSelectPuzzleFormat, Puzzle_GetFile(gSharedState.menuPuzzle));
            Text_DrawMixed4bpp(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 7) * 10, 10);
            OS_SPrintf(buf, gDuelSelectPaletteSwapFormat,
                    gSharedState.paletteSwap ? gDuelSelectOnText : gDuelSelectOffText);
            Text_DrawMixed4bpp(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 8) * 10, 10);
            OS_SPrintf(buf, gDuelSelectAgingFormat,
                    gSharedState.aging ? gDuelSelectOnText : gDuelSelectOffText);
            Text_DrawMixed4bpp(&gTextState, buf, G2_GetBG1CharPtr(), 16, (line + 9) * 10, 10);
            Text_DrawMixed4bpp(&gTextState, gDuelSelectCursorText, G2_GetBG1CharPtr(),
                    0, (gSharedState.menuRow + 1) * 10, 10);
        }
        if (PAD.pressed & (KEY_X | KEY_Y)) {
            Duel_SetUpFixedOpponent(0);
            gSharedState.step++;
        } else if (PAD.pressed & (KEY_A | KEY_B)) {
            if (gSharedState.menuDuelType == DUEL_PUZZLE) {
                Duel_SetUpPuzzle(gSharedState.menuPuzzle, 0);
            } else {
                /* The row of the menu: the player against the computer, the computer against itself,
                 * the computer against the player. */
                switch (gSharedState.controls[0]) {
                case 0:
                    gSharedState.player = 0;
                    gSharedState.controls[0] = CONTROL_PLAYER;
                    gSharedState.controls[1] = CONTROL_COMPUTER;
                    break;
                case 1:
                    gSharedState.player = 0;
                    gSharedState.controls[0] = CONTROL_COMPUTER;
                    gSharedState.controls[1] = CONTROL_COMPUTER;
                    break;
                case 2:
                    gSharedState.player = 1;
                    gSharedState.controls[1] = CONTROL_PLAYER;
                    gSharedState.controls[0] = CONTROL_COMPUTER;
                    break;
                }
            }
            gSharedState.timeLimit =
                (gSharedState.timedDuel && gSharedState.menuDuelType == DUEL_MATCH)
                    ? 40 * 60 * 60 : -1;    /* 40 minutes */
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
