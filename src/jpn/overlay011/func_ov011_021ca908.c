/* On the island the window has the heading "current location" while the player's own area is chosen.
 * The European version leaves the heading as it is. */
#include "../game/ov011_core.h"

const MapAreaTail gOv011_MapAreaTail = {
    {
        {
            3, { 3, 4, 5 },
            { { 186, 225 }, { 364, 160 }, { 82, 370 } },
            { { 186, 225 }, { 364, 160 }, { 82, 370 } },
            { 17, 18, 22 },
            { { 216, 228 }, { 355, 179 }, { 72, 385 } }
        },
        {
            3, { 6, 7, 8 },
            { { 426, 166 }, { 179, 219 }, { 298, 160 } },
            { { 426, 166 }, { 179, 211 }, { 298, 160 } },
            { 17, 18, 19 },
            { { 427, 176 }, { 189, 231 }, { 296, 173 } }
        },
        {
            3, { 9, 10, 11 },
            { { 262, 54 }, { 104, 204 }, { 79, 328 } },
            { { 266, 42 }, { 104, 196 }, { 75, 324 } },
            { 17, 18, 34 },
            { { 262, 71 }, { 104, 217 }, { 100, 326 } }
        },
        {
            2, { 12, 13 },
            { { 436, 346 }, { 120, 396 } },
            { { 436, 346 }, { 124, 392 } },
            { 17, 33 },
            { { 446, 368 }, { 125, 405 } }
        },
    },
    { 25, 15, 35, 50, 60 },
    { 4, 7, 10, 4, 3 }
};

/* The entry of an area, whose number begins at 1. The original has the address one byte before each
 * table in its code; with [(area) - 1] the compiler subtracts 1 at run time instead. */
#define AREA_TEXT(field, area) (*(&gOv011_MapAreaTail.field[area] - 1))

/* Writes into the window what is chosen: the name of the place or the spot, or the description of
 * the area. */
void Ov011_ShowChoiceText(void) {
    MapWork *map = &gOv011_Map;
    int highlight = gOv011_MapScene.work.highlight;
    int first;

    switch (gOv011_MapScene.work.view) {
    case VIEW_AREA:
        first = AREA_TEXT(spotTexts, map->area);
        if (map->touchedPlace) {
            int place = Ov011_FindPlaceByColour(map->touchedPlace);

            Ov000_DrawText(GameText_Get(place
                + (first + TEXT_PLACE_NAMES + AREA_TEXT(placeTexts, map->area))), 0);
        } else if (map->spot == 0) {
            Ov000_DropRestOfText();
            Ov000_ClearText();
        } else {
            Ov000_DrawText(GameText_Get(first + TEXT_SPOT_NAMES + highlight), 0);
        }
        break;
    case VIEW_ISLAND:
        if (map->area == 0) {
            Ov000_DropRestOfText();
            Ov000_ClearText();
            Ov000_ClearName();
        } else {
            if (map->area == map->playerArea) {
                Ov000_SetNameColour(9);
                Ov000_DrawName(GameText_Get(TEXT_CURRENT_LOCATION));
            } else {
                Ov000_ClearName();
            }
            Ov000_DrawText(GameText_Get(highlight + TEXT_AREAS), 0);
        }
        break;
    }
    Ov000_SetPortraitsTalking(3, 0);
}
