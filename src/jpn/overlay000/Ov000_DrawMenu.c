/* Draws the texts of a menu, each into its own tiles: the heading, and the choices, which are the
 * lines of one text. */
#include <nitro/mi.h>
#include <nitro/std.h>

#include "../game/ov000_story.h"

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
    window = &data_ov000_021c74e4;
    if (gOv000_Story.window.menuTiles) {
        tiles = window->menuTiles + 0x100;
    } else {
        tiles = 0x20;
    }
    MIi_CpuClearFast(0, Layer_GetMap(LAYER_BG2), 0x800);
    MIi_CpuClearFast(0, (void *)(tiles + (int)Layer_GetTiles(LAYER_BG2)), 0x2800);

    if (heading != 0) {
        memory = (int)Layer_GetTiles(LAYER_BG2);
        Text_InitArea(&window->headingState, 32, 2);
        Text_SetLanguage(gSave.language);
        Text_SetOwnColours(&window->headingState, 15, 5);
        Text_DrawOwnWithOutline(&window->headingState, heading, (char *)(tiles + memory),
            Ov000_FindCentredX(heading, 12, 256), 2, 12);
        Text_WriteMap(&window->headingState, Layer_GetMap(LAYER_BG2), tiles >> 5, 13);
    }
    if (choices != 0) {
        next = tiles + 32 * 2 * TILE_SIZE;
        address = next + (int)Layer_GetTiles(LAYER_BG2);
        STD_CopyString(window->choicesCopy, choices);
        i = 0;
        if (i < window->size + 2) {
            tile = next >> 5;
            do {
                u16 *map;
                line = buffer;
                Text_InitArea(&window->choiceState, 32, 2);
                Text_SetLanguage(gSave.language);
                Text_SetOwnColours(&window->choiceState, 15, 5);
                Ov000_CopyLine(choices, i, line);
                Text_DrawOwnWithOutline(&window->choiceState, line, (char *)address,
                    Ov000_FindCentredX(line, 12, 256), (layout->choices[i].y & 7) + 1, 12);
                map = Layer_GetMap(LAYER_BG2);
                map += ((layout->choices[i].y + 7) >> 3) * MAP_COLUMNS
                    + ((layout->choices[i].x + 7) >> 3);
                Text_WriteMap(&window->choiceState, map, tile, 13);
                i++;
                address += 32 * 2 * TILE_SIZE;
                tile += 32 * 2;
            } while (i < window->size + 2);
        }
    }
    Ov000_ShowPlanes(0, PLANE_BG2);
}
