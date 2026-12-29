/* Starts a text in the window; Ov000_UpdateWindow draws it letter by letter. With `waits` there are
 * pauses between the letters, and the window waits for a key at the end. Without a text the window
 * is cleared. */
#include "game/ov000_story.h"

void Ov000_DrawText(char *text, int waits) {
    int memory;
    StoryWindow *window = &gOv000_Story_Window;
    int tiles, delay;

    if (text != 0) {
        tiles = window->textTiles;
        if (tiles == 0) {
            tiles = TEXT_TILES;
        }
        window->text = text;
        delay = waits ? 5 : 0;
        memory = (int)Layer_GetTiles(LAYER_DB_BG3);
        switch (window->style) {
        case WINDOW_NAMED:
            Text_InitArea(&window->textState, 28, 6);
            break;
        case WINDOW_CENTRED:
            Text_InitArea(&window->textState, 32, 6);
            break;
        }
        Text_SetWidthModeForLanguage(gSave.language);
        Text_SetSpacing(&window->textState, 0, 14);
        Text_SetDelay(&window->textState, delay);
        Ov000_ClearText();
        switch (window->style) {
        case WINDOW_NAMED:
            Text_SetOwnColours(&window->textState, 15, 5);
            Text_StartTyping(&window->textState, text, (char *)(tiles + memory), 5, 1, 12,
                Text_DrawOwnWithDropShadow);
            Text_WriteMap(&window->textState, (u16 *)Layer_GetMap(LAYER_DB_BG3) + MAP_AT(1, 18),
                tiles >> 5, 0);
            break;
        case WINDOW_CENTRED:
            Text_SetOwnColours(&window->textState, 15, 5);
            Text_StartTyping(&window->textState, text, (char *)(tiles + memory),
                Ov000_FindCentredX(text, 12, 256), 3, 12, Text_DrawOwnWithOutline);
            Text_WriteMap(&window->textState, (u16 *)Layer_GetMap(LAYER_DB_BG3) + MAP_AT(0, 22),
                tiles >> 5, 0);
            break;
        }
        if (waits) {
            window->waitsForKey = 1;
        } else {
            window->waitsForKey = 0;
        }
    } else {
        Ov000_ClearText();
    }
}
