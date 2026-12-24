#include "game/ov011_core.h"

/* Writes into the window what is chosen: the name of the place or the spot, or the description of
 * the area. */
void Ov011_ShowChoiceText(void) {
    MapWork *map = &gOv011_Map;
    int highlight = data_ov011_021d4000.work.highlight;
    int first;

    switch (data_ov011_021d4000.work.view) {
    case VIEW_AREA:
        first = gOv011_SpotTexts[map->area];
        if (map->touchedPlace) {
            int place = Ov011_FindPlaceByColour(map->touchedPlace);

            Ov000_DrawText(GameText_Get(place
                + (first + TEXT_PLACE_NAMES + gOv011_PlaceTexts[map->area])), 0);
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
            if (map->area != map->playerArea) {
                Ov000_ClearName();
            }
            Ov000_DrawText(GameText_Get(highlight + TEXT_AREAS), 0);
        }
        break;
    }
    Ov000_SetPortraitsTalking(3, 0);
}
