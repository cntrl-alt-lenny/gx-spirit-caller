/* Draws the name above the text, or clears it without one. */
#include "../game/ov000_story.h"

void Ov000_DrawName(char *name) {
    StoryWindow *window = &gOv000_Story_Window;
    int tiles;
    int memory;

    if (name != 0) {
        tiles = window->textTiles;
        window->name = name;
        if (tiles == 0) {
            tiles = NAME_TILES;
        }
        memory = (int)Layer_GetTiles(LAYER_DB_BG3);
        Text_InitArea(&window->nameState, 12, 3);
        Text_SetWidthModeForLanguage(gSave.language);
        Ov000_ClearName();
        Text_SetOwnColours(&window->nameState, window->nameColour, 8);
        Text_DrawOwnWithOutline(&window->nameState, name, (char *)(tiles + memory), 2, 4, 12);
        Text_WriteMap(&window->nameState, (u16 *)Layer_GetMap(LAYER_DB_BG3) + MAP_AT(1, 15),
            tiles >> 5, 0);
    } else {
        Ov000_ClearName();
    }
}
