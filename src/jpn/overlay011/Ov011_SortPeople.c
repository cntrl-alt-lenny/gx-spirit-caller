#include "../game/ov011_core.h"
#include <nitro/os_format.h>

#define FIRST_ORDER 18

/* Puts the people into the order of their y, by Shell sort: who stands further down is in front. */
void Ov011_SortPeople(void) {
    MapPerson *people = gOv011_People.people;
    int count = 0;
    int spriteOrder = FIRST_ORDER;
    signed char order[PEOPLE];
    u32 i;
    int gap, j, k;
    signed char a, b;

    for (i = 0; i < PEOPLE; i++) {
        Ov011_DoNothing(&people[i]);
    }
    for (i = 0; i < PEOPLE; i++) {
        if (people[i].used) {
            order[count++] = i;
        }
    }
    gap = 1;
    while (gap < count / 3) {
        gap = gap * 3 + 1;
    }
    for (; gap > 0; gap /= 3) {
        for (j = gap; j < count; j++) {
            for (k = j - gap; k >= 0; k -= gap) {
                a = order[k + gap];
                b = order[k];
                if (people[b].y > people[a].y) {
                    break;
                }
                order[k] = a;
                order[k + gap] = b;
            }
        }
    }
    for (j = 0; j < count; j++) {
        people[order[j]].order = spriteOrder;
        spriteOrder++;
    }
}

/* Loads the picture of the face of a duelist into the memory for sprites; or with onlyPalette the
 * palette, which all faces share. */
void Ov011_LoadPersonIcon(MapPerson *person, int onlyPalette) {
    GraphicsLoadRequest load;
    char path[0x20];

    GraphicsLoad_Init(&load);
    load.layer = LAYER_OBJ;
    load.tileOffset = person->iconTiles;
    load.paletteOffset = person->iconPalette;
    load.useExtendedPalette = 1;
    switch (onlyPalette) {
    case 0:
        load.useExtendedPalette = 1;
        OS_SPrintf(path, gOv011_PathFaceIcon, person->duelist);
        load.file = File_Load(path, 4, 0);
        break;
    case 1:
        load.tileOffset = -1;
        load.map = -1;
        OS_SPrintf(path, gOv011_PathFaceIcon, 1);
        load.file = File_Load(path, 4, 0);
        break;
    default:
        break;
    }
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);
}

/* The same as Sprite, by its bits. */
typedef struct {
    u32 y : 8, : 2, mode : 2, mosaic : 1, : 3;
    u32 x : 9, : 7;
    u32 tile : 10, priority : 2, palette : 4, : 16;
} IconSprite;
#define ICON_HEIGHT 50              /* pixels, above the point where the person stands */
#define ICON_SIZE 0x40002000        /* attributes 0 and 1: 16 x 16 pixels, 256 colours */

/* Draws a figure with its shadow, or the sign of an event; and over the head of a duelist whom the
 * player knows the icon of the face. A duelist inside a place has only the icon. */
void Ov011_DrawPerson(MapPerson *person) {
    int position[2];
    int y;
    IconSprite *icon;

    if (!person->shown) {
        return;
    }
    position[0] = person->x - gOv011_Map.scroll.x;
    position[1] = person->y - gOv011_Map.scroll.y;
    if (person->kind == SLOT_DUELIST || person->kind == SLOT_EVENT) {
        switch (person->appearing) {
        case 1:
            Ov011_RestartPersonAnimation(FIGURE_APPEARS);
            person->appearing++;
            PLAY_SOUND(SOUND_APPEAR);
            /* fall through */
        case 2:
            if (!Ov011_IsPersonAnimationOver(FIGURE_APPEARS)) {
                Ov011_AddPersonSprites(FIGURE_APPEARS, FRAME_RUNNING, 2, person->order, position, 0,
                    0, 0);
            } else {
                person->appearing = 0;
            }
            break;
        case 0:
            if (person->blink++) {
                Ov011_AddPersonSprites(FIGURE_SHADOW, FRAME_RUNNING, 2, person->order, position, 0,
                    0, 0);
            }
            switch (person->kind) {
            case SLOT_DUELIST:
                person->addFigure(person->figure, FRAME_RUNNING, 2, person->order, position, 0, 0,
                    0);
                break;
            case SLOT_EVENT:
                person->addEvent(0, FRAME_RUNNING, 2, person->order, position, 0, 0, 0);
                break;
            }
            break;
        }
    }
    if (!person->duelist || person->kind == SLOT_EVENT) {
        return;
    }
    if (Duelist_IsSpirit(person->duelist)) {
        return;
    }
    if (!SYSTEM_WORK()->allIcons && !Duelist_GetState(person->duelist)->placeVisible) {
        return;
    }
    if (person->newIcon) {
        Ov011_LoadPersonIcon(person, 0);
        person->newIcon = 0;
        return;
    }
    y = (position[1] >> 12) - ICON_HEIGHT;
    if (y >= 240 || y <= -16) {
        return;
    }
    icon = (IconSprite *)SpriteList_Add(ENGINE_MAIN, 17);
    MIi_CpuClear16(0, icon, SPRITE_SIZE);
    icon->tile = person->iconTiles >> 7;
    icon->palette = person->iconPalette >> 9;
    icon->priority = 2;
    icon->mosaic = 0;
    icon->mode = 0;
    icon->x = (position[0] >> 12) - 8;
    icon->y = y;
    *(u32 *)icon |= ICON_SIZE;
}

void Ov011_DrawPeople(void) {
    u32 i = 0;
    MapPerson *person = gOv011_People.people;

    for (; i < PEOPLE; i++) {
        Ov011_DrawPerson(person);
        person++;
    }
}
