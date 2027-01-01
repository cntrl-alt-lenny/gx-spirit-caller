/* Draws the texts of a menu, each into its own tiles: the heading, and the choices, which are the
 * lines of one text. */
#include <nitro/mi.h>
#include <nitro/std.h>

#include "game/ov000_story.h"

/* Each line of the menu has 32 x 2 tiles of its own: the heading first, then the choices. */
#define LINE_BYTES (32 * 2 * TILE_SIZE)

void Ov000_DrawMenu(char *heading, char *choices) {
    char buffer[64];
    char *line;
    int memory;
    int next;
    StoryWindow *window;
    const MenuLayout *layout;
    int tiles;
    int address;
    u32 i;
    int tile;

    layout = &gOv000_MenuLayouts[gOv000_Story.window.size];
    window = &gOv000_Story_Window;
    /* Where the letters start, in bytes: 8 tiles after menuTiles, or after one tile if it is 0. */
    if (gOv000_Story.window.menuTiles) {
        tiles = window->menuTiles + 8 * TILE_SIZE;
    } else {
        tiles = TILE_SIZE;
    }
    MIi_CpuClearFast(0, Layer_GetMap(LAYER_BG2), MAP_SIZE);
    MIi_CpuClearFast(0, (void *)(tiles + (int)Layer_GetTiles(LAYER_BG2)),
                     (1 + MENU_LINES) * LINE_BYTES);

    if (heading != 0) {
        memory = (int)Layer_GetTiles(LAYER_BG2);
        Text_InitArea(&window->headingState, 32, 2);
        Text_SetWidthModeForLanguage(gSave.language);
        Text_SetOwnColours(&window->headingState, 15, 5);
        Text_DrawOwnWithOutline(&window->headingState, heading, (char *)(tiles + memory),
            Ov000_FindCentredX(heading, 12, 256), 2, 12);
        Text_WriteMap(&window->headingState, Layer_GetMap(LAYER_BG2), tiles >> 5,
            MENU_PALETTE);
    }
    if (choices != 0) {
        next = tiles + LINE_BYTES;
        address = next + (int)Layer_GetTiles(LAYER_BG2);
        STD_CopyString(window->choicesCopy, choices);
        i = 0;
        if (i < window->size + 2) {
            tile = next >> 5;
            do {
                u16 *map;
                line = buffer;
                Text_InitArea(&window->choiceState, 32, 2);
                Text_SetWidthModeForLanguage(gSave.language);
                Text_SetOwnColours(&window->choiceState, 15, 5);
                Ov000_CopyLine(choices, i, line);
                Text_DrawOwnWithOutline(&window->choiceState, line, (char *)address,
                    Ov000_FindCentredX(line, 12, 256), (layout->choices[i].y & 7) + 1, 12);
                map = Layer_GetMap(LAYER_BG2);
                map += ((layout->choices[i].y + 7) >> 3) * MAP_COLUMNS
                    + ((layout->choices[i].x + 7) >> 3);
                Text_WriteMap(&window->choiceState, map, tile, MENU_PALETTE);
                i++;
                address += LINE_BYTES;
                tile += 32 * 2;
            } while (i < window->size + 2);
        }
    }
    Ov000_ShowPlanes(SCREEN_MAIN, PLANE_BG2);
}
