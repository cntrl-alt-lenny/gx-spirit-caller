/* The people of an area: the player in slot 0, the duelists and the events. The slots from
 * PLACE_SLOT on stand for the places, so that the radar can treat all of them alike. */
#include "../game/ov011_core.h"

void Ov011_InitPerson(MapPerson *person) {
    Fill32(0, person, sizeof(MapPerson));
    person->addFigure = Ov011_AddPersonSprites;
    person->addEvent = Ov011_AddEventSprites;
    person->used = 1;
    person->shown = 1;
    person->present = 1;
    if (gOv011_People.paletteLoaded) {
        return;
    }
    gOv011_People.paletteLoaded = 1;
    Ov011_LoadPersonIcon(person, 1);
}

void Ov011_ClearPeople(void) {
    Fill32(0, &gOv011_People, sizeof(People));
}

/* Takes a free slot; returns -1 if there is none. */
int Ov011_AddPerson(void) {
    People *people = &gOv011_People;
    MapPerson *person = people->people;
    u32 i = 0;

    for (;;) {
        if (person->used == 0) {
            break;
        }
        i++;
        person++;
        if (i >= PEOPLE) {
            break;
        }
    }
    if (i == PEOPLE) {
        return -1;
    }
    Ov011_InitPerson(&people->people[i]);
    people->count++;
    return i;
}

/* What is nearest to a point: a duelist outside, an event or a place. Sets the slot, and returns
 * the distance with 12 fraction bits. */
int Ov011_FindNearestSlot(Point point, int *slot) {
    MapWork *map = &gOv011_Map;
    int i, nearest, distance;
    int x, y;
    const MapArea *area;

    distance = 0x7fffffff;
    nearest = 0;
    for (i = 1; i < PEOPLE; i++) {
        if (!Ov011_IsPersonUsed(i)) {
            continue;
        }
        if (!Ov011_IsPersonPresent(i)) {
            continue;
        }
        if (Ov011_GetSlotKind(i) != SLOT_DUELIST && Ov011_GetSlotKind(i) != SLOT_EVENT) {
            continue;
        }
        {
            int dx, dy, length;

            Ov011_GetSlotPosition(i, &x, &y);
            dx = point.x - x;
            dy = point.y - y;
            length = Ov011_GetLength(dx, dy);
            if (distance > length) {
                distance = length;
                nearest = i;
            }
        }
    }
    area = &gOv011_Areas[map->area - 1];
    for (i = 0; i < area->count; i++) {
        int dx, dy, length;

        dx = FX(area->positions[i].x) - point.x;
        dy = FX(area->positions[i].y) - point.y;
        length = Ov011_GetLength(dx, dy);
        if (distance > length) {
            distance = length;
            nearest = i + PLACE_SLOT;
        }
    }
    *slot = nearest;
    return distance == 0x7fffffff ? 0 : distance;
}

void Ov011_SetPersonAnimation(int slot, u32 figure) {
    gOv011_People.people[slot].figure = figure;
}

/* The slot of a duelist, or -1. */
int Ov011_FindDuelist(int duelist) {
    MapPerson *person = gOv011_People.people;
    int i;

    for (i = 0; i < PEOPLE; i++) {
        if (person->used != 0 && duelist == person->duelist) {
            return i;
        }
        person++;
    }
    return -1;
}

void Ov011_SetPersonDuelist(int slot, int duelist) {
    MapPerson *person = &gOv011_People.people[slot];

    if (duelist == person->duelist) {
        return;
    }
    person->duelist = duelist;
    person->newIcon = 1;
}

u32 Ov011_GetPersonDuelist(int slot) {
    return gOv011_People.people[slot].duelist;
}

void Ov011_SetPersonEvent(int slot, int event) {
    MapPerson *person = &gOv011_People.people[slot];

    if (event == person->event) {
        return;
    }
    person->event = event;
}

u32 Ov011_GetPersonEvent(int slot) {
    return gOv011_People.people[slot].event;
}

void Ov011_SetPersonIcon(int slot, int tiles, int palette) {
    gOv011_People.people[slot].iconTiles = tiles;
    gOv011_People.people[slot].iconPalette = palette;
}

void Ov011_SetPersonPosition(int slot, int x, int y) {
    gOv011_People.people[slot].x = x;
    gOv011_People.people[slot].y = y;
}

void Ov011_SetPersonKind(int slot, u32 kind) {
    gOv011_People.people[slot].kind = kind;
}

u32 Ov011_GetSlotKind(int slot) {
    MapPerson *people = gOv011_People.people;

    if (slot >= FIRST_PLACE_SLOT) {
        return SLOT_PLACE;
    }
    return people[slot].kind;
}

/* The PLACE_ of a slot that stands for a place. */
int Ov011_GetSlotPlace(int slot) {
    int area = gOv011_Map.area;

    /* Subtract the record from the pointer so the one-based offset stays in the address. */
    return (&gOv011_Areas[area] - 1)->places[slot - PLACE_SLOT];
}

void Ov011_SetPersonPlace(int slot, u32 place) {
    gOv011_People.people[slot].place = place;
}

/* Where a person is, or the centre of a place. */
void Ov011_GetSlotPosition(int slot, int *x, int *y) {
    MapPerson *people = gOv011_People.people;
    MapWork *map = &gOv011_Map;

    if (Ov011_GetSlotKind(slot) == SLOT_PLACE) {
        const MapArea *area = &gOv011_Areas[map->area - 1];

        *x = FX(area->centres[slot - PLACE_SLOT].x);
        *y = FX(area->centres[slot - PLACE_SLOT].y);
    } else {
        *x = people[slot].x;
        *y = people[slot].y;
    }
}

/* Where the player goes to: the entrance of a place. */
void Ov011_GetSlotEntrance(int slot, int *x, int *y) {
    MapPerson *people = gOv011_People.people;
    MapWork *map = &gOv011_Map;

    if (Ov011_GetSlotKind(slot) == SLOT_PLACE) {
        const MapArea *area = &gOv011_Areas[map->area - 1];

        *x = FX(area->entrances[slot - PLACE_SLOT].x);
        *y = FX(area->entrances[slot - PLACE_SLOT].y);
    } else {
        *x = people[slot].x;
        *y = people[slot].y;
    }
}

void Ov011_SetPersonPresent(int slot, u32 present) {
    gOv011_People.people[slot].present = present;
}

void Ov011_SetPersonShown(int slot, u32 shown) {
    gOv011_People.people[slot].shown = shown;
}

u32 Ov011_IsPersonPresent(int slot) {
    return gOv011_People.people[slot].present;
}

u32 Ov011_IsPersonUsed(int slot) {
    return gOv011_People.people[slot].used;
}

/* Shows a person that was hidden, a duelist with a flash; or hides one. */
void Ov011_SetPersonFound(int slot, int found) {
    MapPerson *person = &gOv011_People.people[slot];

    person->found = found;
    if (found != 0) {
        if (Ov011_GetSlotKind(slot) == SLOT_DUELIST) {
            person->appearing = 1;
        }
        Ov011_SetPersonShown(slot, 1);
    } else {
        Ov011_SetPersonShown(slot, 0);
    }
}

u32 Ov011_IsPersonFound(int slot) {
    return gOv011_People.people[slot].found;
}
