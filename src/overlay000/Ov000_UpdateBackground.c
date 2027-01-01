/* One frame of the picture behind the portraits: a wipe over it, the change to another picture, and
 * its effect. */
#include "game/hw_registers.h"
#include "game/ov000_story.h"

/* The registers without volatile, as the original has them. */
#define BG_OFFSETS ((u32 *)REG_ADDR_DB_BG0OFS)

/* The map of a wipe. Its picture has the tiles 0, not covered, to 8, all black. */
#define ABOVE_0(n) ((n) > 0 ? (n) : 0)
#define COVER_TILE(n) (ABOVE_0(n) < 8 ? ABOVE_0(n) : 8)
#define WIPE_PALETTE MAP_PALETTE(6)
#define WIPE_FLIPPED 0x800          /* upside down */

/* From two corners to the middle, in two steps: half of the pixels, then all of them. */
static inline void CoverDiagonally(u16 *map, int limit, int uncovers, int tile, int rows) {
    int x, y, last, covered;

    for (y = 0; y < rows; y++) {
        for (x = 0, last = (23 - y) * MAP_COLUMNS + 31; x < MAP_COLUMNS; x++) {
            covered = 0;
            if (uncovers > 0) {
                if (limit - x - y <= 0) {
                    covered = 1;
                }
            } else {
                if (ABOVE_0(limit - x - y) > 0) {
                    covered = 1;
                }
            }
            if (covered) {
                map[y * MAP_COLUMNS + x] = tile | WIPE_PALETTE;
                map[last - x] = tile | WIPE_PALETTE;
            }
        }
    }
}

void Ov000_UpdateBackground(void) {
    Background *background = &gOv000_Story_Background;
    int change = gOv000_Story.background.change;
    int time = gOv000_Story.background.time;

    if (gOv000_Story.background.wipeTime) {
        int wipeTime = background->wipeTime - 4;
        int level;                  /* 0 to 255: how much is covered */
        u16 *map;
        if (wipeTime < 0) {
            wipeTime = 0;
        }
        switch (background->wipeUncovers) {
        case 0:
            break;
        case 1:
            if (wipeTime == 0) {
                Ov000_HidePlanes(SCREEN_SUB, PLANE_BG2);
            }
            break;
        }
        level = COSINE((wipeTime << 14) / 255) * 255 >> 12;
        if (background->wipeUncovers) {
            level = 255 - level;
        }
        map = Layer_GetMap(LAYER_DB_BG2);
        switch (background->wipePattern) {
        case WIPE_FROM_LEFT: {
            int y, x;
            int limit = level * 40 / 255;
            for (y = 0; y < 24; y++) {
                for (x = 0; x < MAP_COLUMNS; x++) {
                    *map++ = COVER_TILE(limit - x) | WIPE_PALETTE;
                }
            }
            break;
        }
        case WIPE_FROM_EDGES: {
            int x, y;
            int limit = level * 20 / 255;
            for (y = 0; y < 12; y++) {
                for (x = 0; x < MAP_COLUMNS; x++) {
                    map[y * MAP_COLUMNS + x] = COVER_TILE(limit - y) | WIPE_PALETTE | WIPE_FLIPPED;
                    map[(23 - y) * MAP_COLUMNS + x] = COVER_TILE(limit - y) | WIPE_PALETTE;
                }
            }
            break;
        }
        case WIPE_FROM_MIDDLE: {
            int x, y;
            int limit = level * 20 / 255;
            for (y = 0; y < 12; y++) {
                for (x = 0; x < MAP_COLUMNS; x++) {
                    map[(11 - y) * MAP_COLUMNS + x] = COVER_TILE(limit - y) | WIPE_PALETTE;
                    map[(12 + y) * MAP_COLUMNS + x] = COVER_TILE(limit - y) | WIPE_PALETTE;
                }
            }
            break;
        }
        case WIPE_DIAGONAL: {
            int limit;
            int uncovers = background->wipeUncovers;
            int tile;
            if (level < 128) {
                tile = 1 - (uncovers > 0 ? 1 : 0);
                limit = level / 2;
            } else {
                tile = 2 - (uncovers > 0 ? 1 : 0);
                limit = (level - 128) / 2;
            }
            CoverDiagonally(map, limit, uncovers, tile, 24);
            break;
        }
        case WIPE_DIAGONAL_HALVES: {
            int limit;
            int uncovers = background->wipeUncovers;
            int tile;
            if (level < 128) {
                tile = 1 - (uncovers > 0 ? 1 : 0);
                limit = level / 2;
            } else {
                tile = 2 - (uncovers > 0 ? 1 : 0);
                limit = (level - 128) / 2;
            }
            CoverDiagonally(map, limit, uncovers, tile, 12);
            break;
        }
        }
        background->wipeTime = wipeTime;
    }

    switch (background->change) {
    case CHANGE_DARK: {
        /* The old picture moves 32 pixels to the right and gets dark; the new one starts 32
         * pixels to the left and moves to its place. */
        int t = background->time + 4;
        if (t > 255) {
            t = 255;
        }
        if (t < 32) {
            int sine = SINE((t << 14) / 32);
            BG_OFFSETS[1] = BG_OFFSETS[0] = (-32 * sine >> 12) & 511;
            Ov000_RemoveBrightPlanes(SCREEN_SUB, ALL_PLANES);
            Ov000_AddBrightPlanes(SCREEN_SUB, PLANE_BG0 | PLANE_BG1 | PLANE_BACKDROP);
            Ov000_SetBrightness(SCREEN_SUB, -(16 * sine >> 12));
        } else if (t == 32) {
            Ov000_LoadChosenBackground();
            Ov000_SetBrightness(SCREEN_SUB, -16);
        } else if (t <= 64) {
            short sine = SINE(0x4000 - ((t - 32) << 14) / 32);
            int scroll = (sine * 32 >> 12) & 511;
            BG_OFFSETS[0] = scroll;
            BG_OFFSETS[1] = scroll;
            Ov000_SetBrightness(SCREEN_SUB, -(sine * 16 >> 12));
        } else {
            Ov000_SetBackgroundBlend();
            change = CHANGE_NONE;
        }
        background->time = t;
        break;
    }
    case CHANGE_WHITE:
        if (++time > 255) {
            time = 255;
        }
        if (time == 1) {
            Ov000_LoadBackgroundPalette();
            background->phase = 0;
        }
        if (time == 32) {
            /* With these effects the picture in front has a file of its own: e or f in the place
             * of the part of the day, a to c. */
            switch (background->effect) {
            case EFFECT_SCROLLING:
                background->partOfDay = 4;
                break;
            case EFFECT_SCROLLING_SWINGING:
                background->partOfDay = 5;
                break;
            }
            Ov000_LoadChosenBackground();
        }
        if (time <= 32) {
            Ov000_RemoveBrightPlanes(SCREEN_SUB, PLANES_AND_BACKDROP);
            Ov000_AddBrightPlanes(SCREEN_SUB, PLANE_BG0 | PLANE_BG1 | PLANE_BACKDROP);
            Ov000_SetBrightness(SCREEN_SUB, ((time << 12) / 32 * 16) >> 12);
        } else if (time <= 96) {
            Ov000_RemoveBrightPlanes(SCREEN_SUB, PLANES_AND_BACKDROP);
            Ov000_AddBrightPlanes(SCREEN_SUB, PLANE_BG0 | PLANE_BG1 | PLANE_BACKDROP);
            Ov000_SetBrightness(SCREEN_SUB, (FX(1) - SINE(((time - 32) << 14) / 64)) * 16 >> 12);
        } else {
            change = CHANGE_NONE;
        }
        break;
    }

    switch (background->effect) {
    case EFFECT_SWINGING:
        Ov000_SwingColours(1, SHIFT_HUE, FX(-12), FX(16));
        break;
    case EFFECT_RISING:
        BG_OFFSETS[0] = SCROLL_Y(background->scroll >> 4);
        background->scroll++;
        Ov000_SwingColours(1, SHIFT_HUE, 0, FX(-30));
        break;
    case EFFECT_SCROLLING_SWINGING:
        Ov000_SwingColours(0, SHIFT_HUE, FX(18), FX(-72));
        /* fall through */
    case EFFECT_SCROLLING:
        BG_OFFSETS[1] = (-background->scroll >> 3) & 511;
        background->scroll++;
        break;
    case EFFECT_TURNING:
        Ov000_TurnHue();
        break;
    }

    background->change = (u8)change;
    if (!background->change && background->nextPicture) {
        if (background->nextPicture != background->picture
            || background->nextVariant != background->variant
            || background->nextPartOfDay != background->partOfDay) {
            background->variant = background->nextVariant;
            background->picture = background->nextPicture;
            background->partOfDay = background->nextPartOfDay;
            background->time = 0;
            background->change = CHANGE_DARK;
        }
        background->nextVariant = 0;
        background->nextPicture = 0;
        background->nextPartOfDay = 0;
    }
}
