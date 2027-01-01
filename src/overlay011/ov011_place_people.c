/* Who is in the area: puts the duelists and the events into the slots of the people. */
#include "game/ov011_core.h"

void Ov011_RemovePerson(int slot) {
    Ov011_SetPersonPresent(slot, 0);
    Ov011_SetPersonFound(slot, 0);
    Ov011_SetPersonPlace(slot, 0);
}

/* Return a duelist the player has yet to talk to here, or 0 if none. */
int Ov011_FindDuelistToTalkToInPlace(int place) {
    int location = place + DUELIST_INSIDE;
    int i;
    DuelistState *record;

    for (i = 1; i < DUELISTS; i++) {
        record = Duelist_GetState(i);
        if (location == record->area) {
            if (Duelist_GetState(i)->talkedHere == 0 && i == record->duelist) {
                return i;
            }
        }
    }
    return 0;
}

void Ov011_SetDuelistTalkedHere(int duelist, int talkedHere) {
    if (duelist == 0) {
        return;
    }
    Duelist_GetState(duelist)->talkedHere = talkedHere;
}

#define LEAST_Y 64
#define PLAYER_DISTANCE FX(128)     /* a duelist is not nearer to the player */
#define PEOPLE_DISTANCE FX(30)      /* nor to another duelist */

static inline int isNearOther(int count, int tileX, int tileY) {
    int i, x, y, dx, dy;

    for (i = 0; i < count; i++) {
        Ov011_GetSlotPosition(i, &x, &y);
        dy = FX(TILE_CENTRE(tileY)) - y;
        dx = FX(TILE_CENTRE(tileX)) - x;
        if (Ov011_GetLength(dx, dy) < PEOPLE_DISTANCE) {
            return 1;
        }
    }
    return 0;
}

/* The duelists of the area get random free tiles, those inside a place the point of its picture,
 * and the events their own points. On the island there is nobody but the player. */
void Ov011_PlacePeople(void) {
    MapWork *map = &gOv011_Map;
    int i, spot, minY, colour, nextColour;
    u32 area;
    int count;
    int tileX, tileY;
    int slot, near;
    DuelistSpot *duelistSpot;
    DuelistState *record;
    int open, found, index, place;
    const MapArea *places;
    const MapMark *event;
    int dx, dy;

    switch (gOv011_MapScene.work.view) {
    case VIEW_AREA:
        area = map->area;
        SysWork_SetArea(area);
        if (map->goalDuelist == 0) {
            Area_ClearAllDuelists();
            Area_PlaceAllDuelists();
        }
        count = 1;
        slot = count;
        for (i = 1; i < DUELISTS; i++) {
            record = Duelist_GetState(i);
            if (area == record->area && i == record->duelist) {
                duelistSpot = DuelistSpot_Find(i);
                spot = 0;
                minY = LEAST_Y;
                if (duelistSpot) {
                    spot = duelistSpot->spot;
                }
                if (map->view == VIEW_AREA && map->area == AREA_NORTH) {
                    if (!GetSystemWork()->northOpen) {
                        minY += NORTH_LIMIT;
                    }
                }
                for (;;) {
                    Ov011_GetRandomFreeTile(&tileX, &tileY);
                    colour = Ov011_GetHitMapColour(TILE_CENTRE(tileX), TILE_CENTRE(tileY)) & 0xf;
                    nextColour = Ov011_GetHitMapColour(TILE_CENTRE(tileX) + 16, TILE_CENTRE(tileY))
                        & 0xf;
                    if (TILE_CENTRE(tileY) < minY) {
                        continue;
                    }
                    dy = FX(TILE_CENTRE(tileY)) - map->playerY;
                    dx = FX(TILE_CENTRE(tileX)) - map->playerX;
                    if (Ov011_GetLength(dx, dy) < PLAYER_DISTANCE) {
                        continue;
                    }
                    near = isNearOther(slot, tileX, tileY);
                    if (near) {
                        continue;
                    }
                    /* The first test is never true: colour has only the low 4 bits. */
                    if ((colour & 0xf0) != 0 || colour != nextColour) {
                        continue;
                    }
                    if (spot != 0 ? (colour & 0xf) != spot : 0) {
                        continue;
                    }
                    break;
                }
                Ov011_SetPersonPosition(slot, FX(TILE_CENTRE(tileX)), FX(TILE_CENTRE(tileY)));
                Ov011_SetPersonPresent(slot, 1);
                Ov011_SetPersonDuelist(slot, i);
                Ov011_SetPersonKind(slot, SLOT_DUELIST);
                Ov011_SetPersonFound(slot, 0);
                slot++;
                count++;
            }
        }

        index = 0;
        if (index < gOv011_Areas[area - 1].count) {
            places = gOv011_Areas;
            places += area - 1;
            for (; index < places->count; index++) {
                place = places->places[index];
                open = MapPlace_GetOpenNow();
                if (open & MapPlace_GetBitForPlace(place)) {
                    found = Ov011_FindDuelistToTalkToInPlace(place);
                    if (found) {
                        Ov011_SetPersonPosition(count, FX(places->positions[index].x),
                            FX(places->positions[index].y));
                        Ov011_SetPersonPresent(count, 1);
                        Ov011_SetPersonDuelist(count, found);
                        Ov011_SetPersonPlace(count, place);
                        Ov011_SetPersonKind(count, SLOT_DUELIST_INSIDE);
                        Ov011_SetPersonFound(count, 1);
                        count++;
                    }
                }
            }
        }

        found = SysWork_GetNextMapMark(1);
        while (found) {
            event = MapMark_GetEntry(found);
            if (event->area == area) {
                Ov011_SetPersonPosition(count, FX(event->x), FX(event->y));
                Ov011_SetPersonPresent(count, 1);
                Ov011_SetPersonDuelist(count, DUELIST_EVENT);
                Ov011_SetPersonEvent(count, found);
                Ov011_SetPersonKind(count, SLOT_EVENT);
                Ov011_SetPersonFound(count, 1);
                count++;
            }
            found = SysWork_GetNextMapMark(found + 1);
        }
        for (; count < PEOPLE; count++) {
            Ov011_RemovePerson(count);
        }
        break;
    case VIEW_ISLAND:
        for (i = 1; i < PEOPLE; i++) {
            Ov011_RemovePerson(i);
        }
        break;
    }
}
