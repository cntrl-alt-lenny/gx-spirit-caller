#include "game/ov011_core.h"

/* Shows the island or the chosen area: picture, hit map, buildings, window, people and music.
 * keepPlayer: the player has a position already. keepPlace: so has the touched place. */
void Ov011_ChangeView(int view, int keepPlayer, int keepPlace) {
    MapWork *map = &gOv011_Map;

    switch (view) {
    case VIEW_AREA:
        map->view = VIEW_AREA;
        map->highlight = 0;
        map->spot = 0;
        if (keepPlace == 0) {
            map->touchedPlace = 0;
        }
        Ov011_HideHighlight();
        Ov011_LoadBackground(map->view);
        Ov011_LoadHitMap();
        Ov011_KeepIslandScroll();
        Ov011_ClearPath();
        Ov011_LoadPlaceSprites(map->area);
        Ov011_FindOpenPlaces(map->area);
        if (map->scriptScene) {
            Ov000_SetWindowStyle(WINDOW_NAMED);
        } else {
            Ov000_SetWindowStyle(WINDOW_CENTRED);
        }
        Ov000_SetMenuLoader(Ov000_LoadMenuGraphics);
        Ov000_SetMenuPlanes(PLANE_BG2 | PLANE_BG3);
        Ov011_ResetWindow();
        if (keepPlayer == 0) {
            Ov011_PlacePlayer();
        }
        Ov011_CentreOnTarget();
        GX_SetGraphicsMode(1, 0, 0);
        Ov011_ChooseSpot(1);
        break;
    case VIEW_ISLAND:
        map->view = VIEW_ISLAND;
        map->highlight = 0;
        Ov011_HideHighlight();
        Ov011_LoadBackground(map->view);
        Ov011_LoadHitMap();
        Ov011_KeepIslandScroll();
        if (keepPlayer == 0) {
            Ov011_PlacePlayer();
        }
        Ov011_CentreOnTarget();
        Ov011_ClearPath();
        GX_SetGraphicsMode(1, 3, 0);
        Ov000_SetWindowStyle(WINDOW_NAMED);
        Ov000_SetMenuLoader(Ov000_LoadMenuGraphicsOnBg0);
        Ov000_SetMenuPlanes(PLANE_BG0 | PLANE_BG2);
        Ov011_ResetWindow();
        break;
    }
    Ov011_PrepareWalkGrid();
    Ov011_PlacePeople();
    map->menuButton = 0;
    map->confirmed = 0;
    Ov011_ResetButtons();
    Ov011_StartMusic();
    map->keyScrollY = 0;
    map->keyScrollX = 0;
}

void Ov011_OpenView(int view) {
    Ov011_OpenViewWithPlayer(view, 0);
}

void Ov011_OpenViewWithPlayer(int view, int keepPlayer) {
    Ov011_ChangeView(view, keepPlayer, 0);
}
