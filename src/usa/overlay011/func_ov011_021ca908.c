/* On the island the window has the heading "current location" while the player's own area is chosen.
 * The European version leaves the heading as it is. */
#include "../game/ov011_core.h"

/* Area numbers begin at 1. The two base addresses are one byte before the text offsets. */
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
