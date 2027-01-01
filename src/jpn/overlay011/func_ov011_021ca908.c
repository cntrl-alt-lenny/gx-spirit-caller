/* On the island the window has the heading "current location" while the player's own area is chosen.
 * The European version leaves the heading as it is. */
#include "../game/ov011_core.h"

/* First spot name and the offset from it to the first place name in each area. There are five areas.
 * The three zeros behind them are padding: in the original each table starts at a multiple of four, and
 * with five elements the compiler would put the second right behind the first. */
const u8 gOv011_SpotTexts[8] = { 25, 15, 35, 50, 60 };
const u8 gOv011_PlaceTexts[8] = { 4, 7, 10, 4, 3 };

/* Writes into the window what is chosen: the name of the place or the spot, or the description of
 * the area. */
void Ov011_ShowChoiceText(void) {
    MapWork *map = &gOv011_Map;
    int highlight = gOv011_MapScene.work.highlight;
    int first;

    switch (gOv011_MapScene.work.view) {
    case VIEW_AREA:
        first = *(&gOv011_SpotTexts[map->area] - 1);
        if (map->touchedPlace) {
            int place = Ov011_FindPlaceByColour(map->touchedPlace);

            Ov000_DrawText(GameText_Get(place
                + (first + TEXT_PLACE_NAMES + *(&gOv011_PlaceTexts[map->area] - 1))), 0);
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
