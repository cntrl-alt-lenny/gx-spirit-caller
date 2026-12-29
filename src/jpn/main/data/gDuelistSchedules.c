#include "../../game/duelist_schedule.h"
#include "../../game/ov011_core.h"

#define INSIDE(place) (DUELIST_INSIDE + (place))

/* Each duelist has two rows, Monday to Friday first and the weekend second. */
const Schedule gDuelistSchedules[8][96][2] = {
    { /* Phase 1 */
        { /* 0 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_JADEN */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* DUELIST_SYRUS */
            { 101, 212, { 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, 0, 0, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_WEST, 0 } },
            { 101, 212, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, 0, 0, 0, 0 } },
        },
        { /* DUELIST_CHUMLEY */
            { 101, 212, { 0 } },
            { 101, 212, { 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_NORTH, AREA_NORTH, 0, 0, 0,
                AREA_WEST, AREA_WEST, 0, AREA_NORTH, AREA_NORTH } },
        },
        { /* 4 */
            { 101, 212, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE) } },
            { 101, 212, { 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), 0,
                0, 0 } },
        },
        { /* DUELIST_CHAZZ */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 6 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* DUELIST_ZANE */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 8 */
            { 101, 212, { 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                AREA_EAST, AREA_EAST, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_EAST, 0 } },
            { 101, 212, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), AREA_EAST, AREA_EAST, AREA_EAST
                } },
        },
        { /* 9 */
            { 101, 212, { 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), 0 } },
            { 101, 212, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_EAST, AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM) } },
        },
        { /* 10 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 11 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 12 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 13 */
            { 101, 212, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_CENTRE, AREA_CENTRE, AREA_EAST, AREA_EAST } },
            { 101, 212, { AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST, INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                AREA_CENTRE, AREA_CENTRE } },
        },
        { /* 14 */
            { 101, 212, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, 0, AREA_EAST, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH } },
            { 101, 212, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH, INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, 0 } },
        },
        { /* 15 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 16 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 17 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 18 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_HASSLEBERRY */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 20 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 21 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 22 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 23 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 24 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* DUELIST_CROWLER */
            { 101, 212, { 0, 0, 0, 0, 0, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_NORTH,
                AREA_NORTH, AREA_NORTH, 0, 0, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM) } },
            { 101, 212, { 0, 0, 0, 0, AREA_NORTH, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                AREA_CENTRE, AREA_CENTRE, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0,
                INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM) } },
        },
        { /* 26 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 27 */
            { 101, 212, { 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM) } },
            { 101, 212, { 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM) } },
        },
        { /* 28 */
            { 101, 212, { 0, 0, 0, 0, 0, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM) } },
            { 101, 212, { 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, 0, 0, 0, 0, AREA_EAST, AREA_EAST } },
        },
        { /* 29 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 30 */
            { 101, 212, { 0 } },
            { 101, 212, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0 } },
        },
        { /* 31 */
            { 101, 212, { 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                0, 0, 0, 0, 0, 0 } },
            { 101, 212, { 0 } },
        },
        { /* 32 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 33 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 34 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 35 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 36 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 37 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 38 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 39 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 40 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 41 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 42 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 43 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 44 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BLAIR */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 46 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 47 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 48 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 49 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 50 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 51 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 52 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 53 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 54 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* DUELIST_DON_ZALOOG */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 56 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 57 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 58 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 59 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 60 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 61 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 62 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* DUELIST_DARK_ZANE */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 64 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 65 */
            { 101, 212, { 0, 0, 0, 0, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST,
                AREA_EAST, AREA_EAST, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE } },
            { 101, 212, { AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), AREA_CENTRE, AREA_CENTRE, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM) } },
        },
        { /* 66 */
            { 101, 212, { 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST, AREA_EAST, AREA_EAST } },
            { 101, 212, { INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                AREA_SOUTH, AREA_SOUTH, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                INSIDE(PLACE_BLUE_DORM), AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_BLUE_DORM), 0, 0 } },
        },
        { /* 67 */
            { 101, 212, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH, 0, 0 } },
            { 101, 212, { AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), 0,
                0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH } },
        },
        { /* 68 */
            { 101, 212, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0, 0, 0, 0, 0, 0
                } },
            { 101, 212, { INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), 0, 0, AREA_SOUTH, AREA_SOUTH, 0, AREA_SOUTH, 0, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), 0, 0, 0 } },
        },
        { /* 69 */
            { 101, 212, { 0, 0, 0, 0, 0, AREA_WEST, 0, AREA_WEST, AREA_WEST, 0, AREA_WEST,
                AREA_WEST, 0, 0, AREA_WEST, AREA_WEST } },
            { 101, 212, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST,
                AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST,
                AREA_WEST, AREA_WEST } },
        },
        { /* 70 */
            { 101, 212, { 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, 0, AREA_WEST, AREA_WEST, 0, 0,
                AREA_WEST, AREA_WEST, AREA_WEST, 0 } },
            { 101, 212, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                AREA_WEST, AREA_WEST } },
        },
        { /* 71 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BANNER */
            { 101, 212, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH } },
            { 101, 212, { 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0,
                0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
        },
        { /* DUELIST_BLAIR_2 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* DUELIST_SYRUS_2 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* DUELIST_CHAZZ_2 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 76 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 77 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 78 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 79 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 80 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 81 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 82 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 83 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 84 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 85 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 86 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 87 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 88 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 89 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 90 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 91 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* DUELIST_WINGED_KURIBOH */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_OJAMA_YELLOW */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_CHUMLEY_2 */
            { 101, 212, { 0 } },
            { 101, 212, { 0 } },
        },
        { /* 95 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
    },
    { /* Phase 2 */
        { /* 0 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_JADEN */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* DUELIST_SYRUS */
            { 301, 602, { 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, 0, 0, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST } },
            { 301, 602, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, 0, 0, 0, 0 } },
        },
        { /* DUELIST_CHUMLEY */
            { 301, 306, { 0 } },
            { 301, 306, { 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_NORTH, AREA_NORTH, 0, 0, 0,
                AREA_WEST, AREA_WEST, 0, AREA_NORTH, AREA_NORTH } },
        },
        { /* 4 */
            { 302, 302, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE) } },
            { 302, 302, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE) } },
        },
        { /* DUELIST_CHAZZ */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 6 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* DUELIST_ZANE */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 8 */
            { 301, 602, { 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                AREA_EAST, AREA_EAST, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_EAST, 0 } },
            { 301, 602, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), AREA_EAST, AREA_EAST, AREA_EAST
                } },
        },
        { /* 9 */
            { 301, 602, { 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), 0 } },
            { 301, 602, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_EAST, AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM) } },
        },
        { /* 10 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 11 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 12 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 13 */
            { 301, 401, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_CENTRE, AREA_CENTRE, AREA_EAST, AREA_EAST } },
            { 301, 401, { AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST, INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                AREA_CENTRE, AREA_CENTRE } },
        },
        { /* 14 */
            { 301, 401, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, 0, AREA_EAST, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH } },
            { 301, 401, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH, INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE } },
        },
        { /* 15 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 16 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 17 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 18 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_HASSLEBERRY */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 20 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 21 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 22 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 23 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 24 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* DUELIST_CROWLER */
            { 301, 602, { 0, 0, 0, 0, 0, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_NORTH,
                AREA_NORTH, AREA_NORTH, 0, 0, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM) } },
            { 301, 602, { 0, 0, 0, 0, AREA_NORTH, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                AREA_CENTRE, AREA_CENTRE, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0,
                INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM) } },
        },
        { /* 26 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 27 */
            { 301, 602, { 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM) } },
            { 301, 602, { 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM) } },
        },
        { /* 28 */
            { 301, 602, { 0, 0, 0, 0, 0, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM) } },
            { 301, 602, { 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, 0, 0, 0, 0, AREA_EAST, AREA_EAST } },
        },
        { /* 29 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 30 */
            { 301, 602, { 0 } },
            { 301, 602, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0 } },
        },
        { /* 31 */
            { 301, 602, { 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                0, 0, 0, 0, 0, 0 } },
            { 301, 602, { 0 } },
        },
        { /* 32 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 33 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 34 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 35 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 36 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 37 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 38 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 39 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 40 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 41 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 42 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 43 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 44 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BLAIR */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 46 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 47 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 48 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 49 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 50 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 51 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 52 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 53 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 54 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* DUELIST_DON_ZALOOG */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 56 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 57 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 58 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 59 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 60 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 61 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 62 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* DUELIST_DARK_ZANE */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 64 */
            { 407, 407, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH } },
            { 407, 407, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH } },
        },
        { /* 65 */
            { 301, 602, { 0, 0, 0, 0, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST,
                AREA_EAST, AREA_EAST, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE } },
            { 301, 602, { AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), AREA_CENTRE, AREA_CENTRE, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM) } },
        },
        { /* 66 */
            { 406, 602, { 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST, AREA_EAST, AREA_EAST } },
            { 406, 602, { INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                AREA_SOUTH, AREA_SOUTH, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM), AREA_EAST, AREA_EAST } },
        },
        { /* 67 */
            { 301, 602, { 0 } },
            { 301, 602, { AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), 0,
                0, 0, 0, 0, 0, 0, 0 } },
        },
        { /* 68 */
            { 301, 602, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0, 0, 0, 0, 0, 0
                } },
            { 301, 602, { INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), 0, 0, AREA_SOUTH, AREA_SOUTH, 0, AREA_SOUTH, 0, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), 0, 0, 0 } },
        },
        { /* 69 */
            { 301, 602, { 0, 0, 0, 0, 0, AREA_WEST, 0, AREA_WEST, AREA_WEST, 0, AREA_WEST,
                AREA_WEST, 0, 0, AREA_WEST, AREA_WEST } },
            { 301, 602, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST,
                AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST,
                AREA_WEST, AREA_WEST } },
        },
        { /* 70 */
            { 301, 602, { 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, 0, AREA_WEST, AREA_WEST, 0, 0,
                AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST } },
            { 301, 602, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                AREA_WEST, AREA_WEST } },
        },
        { /* 71 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BANNER */
            { 301, 602, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH } },
            { 301, 602, { 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0,
                0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
        },
        { /* DUELIST_BLAIR_2 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* DUELIST_SYRUS_2 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* DUELIST_CHAZZ_2 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 76 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 77 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 78 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 79 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 80 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 81 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 82 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 83 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 84 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 85 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 86 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 87 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 88 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 89 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 90 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 91 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* DUELIST_WINGED_KURIBOH */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_OJAMA_YELLOW */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_CHUMLEY_2 */
            { 301, 602, { 0 } },
            { 301, 602, { 0 } },
        },
        { /* 95 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
    },
    { /* Phase 3 */
        { /* 0 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_JADEN */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_SYRUS */
            { 701, 1704, { 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, 0, 0, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST } },
            { 701, 1704, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, 0, 0, 0, 0 } },
        },
        { /* DUELIST_CHUMLEY */
            { 1201, 1202, { 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
            { 1201, 1202, { 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_NORTH, AREA_NORTH, 0, 0,
                AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_NORTH, AREA_NORTH } },
        },
        { /* 4 */
            { 701, 1704, { 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_SOUTH, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE) } },
            { 701, 1704, { 0, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), 0,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE) } },
        },
        { /* DUELIST_CHAZZ */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 6 */
            { 0, 0, { 0, 0, 0, 0, 0, INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM) } },
            { 0, 0, { INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        },
        { /* DUELIST_ZANE */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 8 */
            { 701, 1704, { 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                AREA_EAST, AREA_EAST, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_EAST, 0 } },
            { 701, 1704, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), AREA_EAST, AREA_EAST, AREA_EAST
                } },
        },
        { /* 9 */
            { 701, 1704, { 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), 0 } },
            { 701, 1704, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_EAST, AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM) } },
        },
        { /* 10 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 11 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 12 */
            { 1201, 1704, { 0, 0, 0, 0, 0, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0, 0, 0 } },
            { 1201, 1704, { AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_BLUE_DORM), AREA_EAST,
                AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, 0, 0 } },
        },
        { /* 13 */
            { 701, 1704, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_CENTRE, AREA_CENTRE, AREA_EAST, AREA_EAST } },
            { 701, 1704, { 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_EAST, 0, 0, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE, AREA_CENTRE } },
        },
        { /* 14 */
            { 701, 1704, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, 0, AREA_EAST,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH } },
            { 701, 1704, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, 0, INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE, AREA_CENTRE,
                AREA_CENTRE, 0 } },
        },
        { /* 15 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 16 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 17 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 18 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_HASSLEBERRY */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 20 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 21 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 22 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 23 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 24 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_CROWLER */
            { 701, 1704, { 0, 0, 0, 0, 0, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, 0, 0,
                AREA_NORTH, AREA_NORTH, 0, 0, INSIDE(PLACE_BLUE_DORM) } },
            { 701, 1704, { 0, 0, 0, 0, AREA_NORTH, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                AREA_CENTRE, AREA_CENTRE, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0,
                INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM) } },
        },
        { /* 26 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 27 */
            { 701, 1704, { 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH, 0, INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM) } },
            { 701, 1704, { 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH } },
        },
        { /* 28 */
            { 701, 1704, { 0, 0, 0, 0, 0, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM) } },
            { 701, 1704, { 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST, 0, 0, 0, 0, AREA_EAST, AREA_EAST } },
        },
        { /* 29 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 30 */
            { 701, 1704, { 0 } },
            { 701, 1704, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0 } },
        },
        { /* 31 */
            { 701, 1704, { 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, 0, 0, 0, 0, 0, 0 } },
            { 701, 1704, { 0 } },
        },
        { /* 32 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 33 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 34 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 35 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 36 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 37 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 38 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 39 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 40 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 41 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 42 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 43 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 44 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BLAIR */
            { 1006, 1006, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
            { 1006, 1006, { 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH }
                },
        },
        { /* 46 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 47 */
            { 801, 1704, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 801, 1704, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 48 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 49 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 50 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 51 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 52 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 53 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 54 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_DON_ZALOOG */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 56 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 57 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 58 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 59 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 60 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 61 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 62 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_DARK_ZANE */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 64 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 65 */
            { 701, 1704, { 0, 0, 0, 0, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST,
                AREA_EAST, AREA_EAST, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE } },
            { 701, 1704, { AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), 0, AREA_CENTRE, AREA_SOUTH, AREA_SOUTH, AREA_CENTRE,
                AREA_CENTRE } },
        },
        { /* 66 */
            { 701, 1704, { 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST, AREA_EAST, AREA_EAST } },
            { 701, 1704, { INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), AREA_SOUTH, AREA_SOUTH, AREA_CENTRE, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, INSIDE(PLACE_BLUE_DORM), AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH, INSIDE(PLACE_BLUE_DORM), 0, 0 } },
        },
        { /* 67 */
            { 701, 1704, { 0 } },
            { 701, 1704, { AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), 0, 0, 0, 0, 0, 0, 0 } },
        },
        { /* 68 */
            { 701, 1704, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH, 0, 0 } },
            { 701, 1704, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, 0, AREA_SOUTH, 0, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH } },
        },
        { /* 69 */
            { 701, 1704, { 0, 0, 0, 0, 0, AREA_WEST, 0, AREA_WEST, AREA_WEST, 0, AREA_WEST,
                AREA_WEST, 0, 0, AREA_WEST, AREA_WEST } },
            { 701, 1704, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST,
                AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST,
                AREA_WEST, AREA_WEST } },
        },
        { /* 70 */
            { 701, 1704, { 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, 0, AREA_WEST, AREA_WEST, 0, 0,
                AREA_WEST, AREA_WEST, AREA_WEST, 0 } },
            { 701, 1704, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                AREA_WEST, AREA_WEST } },
        },
        { /* 71 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BANNER */
            { 701, 1704, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0
                } },
            { 701, 1704, { 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
        },
        { /* DUELIST_BLAIR_2 */
            { 0, 0, { 0 } },
            { 1101, 1704, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_SOUTH, AREA_SOUTH, AREA_CENTRE,
                AREA_CENTRE, AREA_SOUTH, AREA_SOUTH, AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST,
                AREA_WEST } },
        },
        { /* DUELIST_SYRUS_2 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_CHAZZ_2 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 76 */
            { 701, 1704, { 0 } },
            { 701, 1704, { 0 } },
        },
        { /* 77 */
            { 701, 1704, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 701, 1704, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 78 */
            { 701, 1704, { 0 } },
            { 701, 1704, { 0 } },
        },
        { /* 79 */
            { 701, 1704, { 0 } },
            { 701, 1704, { 0 } },
        },
        { /* 80 */
            { 701, 1704, { 0 } },
            { 701, 1704, { 0 } },
        },
        { /* 81 */
            { 701, 1704, { 0 } },
            { 701, 1704, { 0 } },
        },
        { /* 82 */
            { 701, 1704, { 0 } },
            { 701, 1704, { 0 } },
        },
        { /* 83 */
            { 701, 1704, { 0 } },
            { 701, 1704, { 0 } },
        },
        { /* 84 */
            { 701, 1704, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 701, 1704, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 85 */
            { 701, 1704, { 0 } },
            { 701, 1704, { 0 } },
        },
        { /* 86 */
            { 701, 1704, { 0 } },
            { 701, 1704, { 0 } },
        },
        { /* 87 */
            { 701, 1704, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 701, 1704, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 88 */
            { 701, 1704, { 0 } },
            { 701, 1704, { 0 } },
        },
        { /* 89 */
            { 701, 1704, { 0 } },
            { 701, 1704, { 0 } },
        },
        { /* 90 */
            { 701, 1704, { 0 } },
            { 701, 1704, { 0 } },
        },
        { /* 91 */
            { 701, 1704, { 0 } },
            { 701, 1704, { 0 } },
        },
        { /* DUELIST_WINGED_KURIBOH */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_OJAMA_YELLOW */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_CHUMLEY_2 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 95 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
    },
    { /* Phase 4 */
        { /* 0 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_JADEN */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_SYRUS */
            { 2001, 2306, { 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, 0, 0, AREA_WEST,
                AREA_WEST, 0, 0, 0 } },
            { 2001, 2306, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0, AREA_WEST,
                AREA_WEST, AREA_WEST, 0, 0, 0, 0, 0, 0 } },
        },
        { /* DUELIST_CHUMLEY */
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, AREA_CENTRE,
                AREA_CENTRE, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
            { 1801, 2306, { 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_NORTH, AREA_NORTH, 0, 0, 0,
                AREA_EAST, AREA_EAST, 0, AREA_NORTH, AREA_NORTH } },
        },
        { /* 4 */
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_SOUTH, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_GIRLS_DORM) } },
            { 1801, 2306, { 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE) } },
        },
        { /* DUELIST_CHAZZ */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 6 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_ZANE */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 8 */
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                AREA_EAST, AREA_EAST, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_EAST, 0 } },
            { 1801, 2306, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), 0, 0, 0 } },
        },
        { /* 9 */
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), 0 } },
            { 1801, 2306, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM) } },
        },
        { /* 10 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 11 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 12 */
            { 1801, 2306, { 0, 0, 0, 0, 0, INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE,
                AREA_CENTRE, 0, 0, 0 } },
            { 1801, 2306, { AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_BLUE_DORM), AREA_EAST,
                AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_CENTRE, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
        },
        { /* 13 */
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_CENTRE, AREA_CENTRE, AREA_EAST, AREA_EAST } },
            { 1801, 2306, { 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_EAST, 0, 0, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE, AREA_CENTRE } },
        },
        { /* 14 */
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, 0, AREA_EAST,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH } },
            { 1801, 2306, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH, INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, 0 } },
        },
        { /* 15 */
            { 1801, 1903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_WEST } },
            { 1801, 1903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_WEST } },
        },
        { /* 16 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 17 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 18 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_HASSLEBERRY */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 20 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 21 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 22 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 23 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 24 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_CROWLER */
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, 0, 0,
                AREA_NORTH, AREA_NORTH, 0, 0, INSIDE(PLACE_BLUE_DORM) } },
            { 1801, 2306, { 0, 0, 0, 0, AREA_NORTH, INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), AREA_CENTRE, AREA_CENTRE, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, 0, 0, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM) } },
        },
        { /* 26 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 27 */
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM) } },
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH } },
        },
        { /* 28 */
            { 1801, 2306, { 0, 0, 0, 0, 0, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM) } },
            { 1801, 2306, { 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST, 0, 0, 0, 0, AREA_EAST, AREA_EAST } },
        },
        { /* 29 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 30 */
            { 1801, 2306, { 0 } },
            { 1801, 2306, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0 } },
        },
        { /* 31 */
            { 1801, 2306, { 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, 0, 0, 0, 0, 0, 0 } },
            { 1801, 2306, { 0 } },
        },
        { /* 32 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 33 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 34 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 35 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 36 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 37 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 38 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 39 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 40 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 41 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 42 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 43 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 44 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BLAIR */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 46 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 47 */
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 48 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 49 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 50 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 51 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 52 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 53 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 54 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_DON_ZALOOG */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 56 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 57 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 58 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 59 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 60 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 61 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 62 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_DARK_ZANE */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 64 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 65 */
            { 1801, 2306, { 0, 0, 0, 0, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST,
                AREA_EAST, AREA_EAST, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE } },
            { 1801, 2306, { AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), 0, 0, 0, 0, 0, 0 } },
        },
        { /* 66 */
            { 1801, 2306, { 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST, AREA_EAST, AREA_EAST } },
            { 1801, 2306, { INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), AREA_SOUTH, AREA_SOUTH, AREA_CENTRE, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, INSIDE(PLACE_BLUE_DORM), AREA_SOUTH, 0, 0, 0, 0, 0 } },
        },
        { /* 67 */
            { 1801, 2306, { 0 } },
            { 1801, 2306, { AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, 0, 0 } },
        },
        { /* 68 */
            { 1801, 2306, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH, 0, 0 } },
            { 1801, 2306, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, 0, AREA_SOUTH, 0, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH } },
        },
        { /* 69 */
            { 1801, 2306, { 0, 0, 0, 0, 0, AREA_WEST, 0, AREA_WEST, AREA_WEST, 0, AREA_WEST,
                AREA_WEST, 0, 0, 0, 0 } },
            { 1801, 2306, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST,
                AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), 0, 0, 0 } },
        },
        { /* 70 */
            { 1801, 2306, { 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, 0, AREA_WEST, AREA_WEST, 0, 0,
                AREA_WEST, AREA_WEST, AREA_WEST, 0 } },
            { 1801, 2306, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                AREA_WEST, AREA_WEST } },
        },
        { /* 71 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BANNER */
            { 1801, 2303, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0,
                0 } },
            { 1801, 2303, { 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
        },
        { /* DUELIST_BLAIR_2 */
            { 1801, 2306, { 0 } },
            { 1801, 2306, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_SOUTH, AREA_SOUTH, AREA_CENTRE,
                AREA_CENTRE, AREA_SOUTH, AREA_SOUTH, AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST,
                AREA_WEST } },
        },
        { /* DUELIST_SYRUS_2 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_CHAZZ_2 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 76 */
            { 1801, 2306, { 0 } },
            { 1801, 2306, { 0 } },
        },
        { /* 77 */
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 78 */
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 79 */
            { 1801, 2306, { 0 } },
            { 1801, 2306, { 0 } },
        },
        { /* 80 */
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 81 */
            { 1801, 2306, { 0 } },
            { 1801, 2306, { 0 } },
        },
        { /* 82 */
            { 1801, 2306, { 0 } },
            { 1801, 2306, { 0 } },
        },
        { /* 83 */
            { 1801, 2306, { 0 } },
            { 1801, 2306, { 0 } },
        },
        { /* 84 */
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 85 */
            { 1801, 2306, { 0 } },
            { 1801, 2306, { 0 } },
        },
        { /* 86 */
            { 1801, 2306, { 0 } },
            { 1801, 2306, { 0 } },
        },
        { /* 87 */
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 1801, 2306, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 88 */
            { 1801, 2306, { 0 } },
            { 1801, 2306, { 0 } },
        },
        { /* 89 */
            { 1801, 2306, { 0 } },
            { 1801, 2306, { 0 } },
        },
        { /* 90 */
            { 1801, 2306, { 0 } },
            { 1801, 2306, { 0 } },
        },
        { /* 91 */
            { 1801, 2306, { 0 } },
            { 1801, 2306, { 0 } },
        },
        { /* DUELIST_WINGED_KURIBOH */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_OJAMA_YELLOW */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_CHUMLEY_2 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 95 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
    },
    { /* Phase 5 */
        { /* 0 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_JADEN */
            { 2501, 2501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_WEST } },
            { 2501, 2501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_WEST } },
        },
        { /* DUELIST_SYRUS */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, 0, 0, AREA_WEST,
                AREA_WEST, AREA_WEST, 0, 0 } },
            { 2401, 3304, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0, AREA_WEST,
                AREA_WEST, AREA_WEST, 0, 0, 0, 0, 0, 0 } },
        },
        { /* DUELIST_CHUMLEY */
            { 2401, 3303, { 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, AREA_CENTRE,
                AREA_CENTRE, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
            { 2401, 3303, { 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_NORTH, AREA_NORTH, 0, 0, 0,
                AREA_EAST, AREA_EAST, 0, AREA_NORTH, AREA_NORTH } },
        },
        { /* 4 */
            { 2401, 3102, { 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_GIRLS_DORM) } },
            { 2401, 3102, { 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_EAST, AREA_SOUTH, AREA_SOUTH, AREA_WEST, AREA_WEST,
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE) } },
        },
        { /* DUELIST_CHAZZ */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 6 */
            { 2801, 3304, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
            { 2801, 3304, { 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE, AREA_CENTRE,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_EAST, AREA_EAST,
                AREA_EAST } },
        },
        { /* DUELIST_ZANE */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 8 */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                AREA_EAST, AREA_EAST, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_EAST, 0 } },
            { 2401, 3304, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), 0, 0, 0 } },
        },
        { /* 9 */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), 0 } },
            { 2401, 3304, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM) } },
        },
        { /* 10 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 11 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 12 */
            { 2401, 3304, { 0, 0, 0, 0, 0, INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE,
                AREA_CENTRE, INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT) } },
            { 2401, 3304, { AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_BLUE_DORM), AREA_EAST,
                AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_CENTRE, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
        },
        { /* 13 */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_CENTRE, AREA_CENTRE, 0, 0 } },
            { 2401, 3304, { 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_EAST, 0, 0, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE, AREA_CENTRE } },
        },
        { /* 14 */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, 0, AREA_EAST,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH } },
            { 2401, 3304, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH, INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, 0 } },
        },
        { /* 15 */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST } },
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_WEST } },
        },
        { /* 16 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 17 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 18 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_HASSLEBERRY */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 20 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 21 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 22 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 23 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 24 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_CROWLER */
            { 2501, 3304, { 0, 0, 0, 0, 0, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, 0, 0,
                AREA_NORTH, AREA_NORTH, 0, 0, INSIDE(PLACE_BLUE_DORM) } },
            { 2501, 3304, { 0, 0, 0, 0, AREA_NORTH, INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), AREA_CENTRE, AREA_CENTRE, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, 0, 0, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM) } },
        },
        { /* 26 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 27 */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM) } },
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH } },
        },
        { /* 28 */
            { 2401, 3304, { 0, 0, 0, 0, 0, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM) } },
            { 2401, 3304, { 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST, 0, 0, 0, 0, AREA_EAST, AREA_EAST } },
        },
        { /* 29 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 30 */
            { 2401, 3304, { 0 } },
            { 2401, 3304, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0 } },
        },
        { /* 31 */
            { 2401, 3304, { 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, 0, 0, 0, 0, 0, 0 } },
            { 2401, 3304, { 0 } },
        },
        { /* 32 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 33 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 34 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 35 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 36 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 37 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 38 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 39 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 40 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 41 */
            { 2401, 3304, { 0 } },
            { 2401, 3304, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST,
                AREA_WEST, AREA_WEST } },
        },
        { /* 42 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 43 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 44 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BLAIR */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 46 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 47 */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 48 */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT) } },
            { 0, 0, { 0 } },
        },
        { /* 49 */
            { 0, 0, { 0 } },
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_HOT_SPRINGS),
                INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS),
                INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS) } },
        },
        { /* 50 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 51 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 52 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 53 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 54 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_DON_ZALOOG */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 56 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 57 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 58 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 59 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 60 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 61 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 62 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_DARK_ZANE */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 64 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 65 */
            { 2401, 3304, { 0, 0, 0, 0, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST,
                AREA_EAST, AREA_EAST, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE } },
            { 2401, 3304, { AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), 0, 0, 0, 0, 0, 0 } },
        },
        { /* 66 */
            { 2401, 3304, { 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST, AREA_EAST, AREA_EAST } },
            { 2401, 3304, { INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), AREA_SOUTH, AREA_SOUTH, AREA_CENTRE, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, INSIDE(PLACE_BLUE_DORM), AREA_SOUTH, 0, 0, 0, 0, 0 } },
        },
        { /* 67 */
            { 2401, 3304, { 0 } },
            { 2401, 3304, { 0, 0, 0, 0, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_YELLOW_DORM),
                AREA_SOUTH, AREA_SOUTH, AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, 0, 0 } },
        },
        { /* 68 */
            { 2401, 3304, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH, 0, 0 } },
            { 2401, 3304, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, 0, AREA_SOUTH, 0, AREA_SOUTH, 0,
                0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH } },
        },
        { /* 69 */
            { 2401, 3304, { 0, 0, 0, 0, 0, AREA_WEST, 0, AREA_WEST, AREA_WEST, 0, AREA_WEST,
                AREA_WEST, 0, 0, 0, 0 } },
            { 2401, 3304, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST,
                AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), 0, 0, 0 } },
        },
        { /* 70 */
            { 2401, 3304, { 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, 0, AREA_WEST, AREA_WEST, 0, 0,
                AREA_WEST, AREA_WEST, AREA_WEST, 0 } },
            { 2401, 3304, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                AREA_WEST, AREA_WEST } },
        },
        { /* 71 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BANNER */
            { 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0 } },
            { 0, 0, { 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0,
                0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
        },
        { /* DUELIST_BLAIR_2 */
            { 0, 0, { 0 } },
            { 2401, 3304, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_SOUTH, AREA_SOUTH, AREA_CENTRE,
                AREA_CENTRE, AREA_SOUTH, AREA_SOUTH, AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST,
                AREA_WEST } },
        },
        { /* DUELIST_SYRUS_2 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_CHAZZ_2 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 76 */
            { 2401, 3304, { 0 } },
            { 2401, 3304, { 0 } },
        },
        { /* 77 */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 78 */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 79 */
            { 2401, 3304, { 0 } },
            { 2401, 3304, { 0 } },
        },
        { /* 80 */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 81 */
            { 2401, 3304, { 0 } },
            { 2401, 3304, { 0 } },
        },
        { /* 82 */
            { 2401, 3304, { 0 } },
            { 2401, 3304, { 0 } },
        },
        { /* 83 */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
        },
        { /* 84 */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 85 */
            { 2401, 3304, { 0 } },
            { 2401, 3304, { 0 } },
        },
        { /* 86 */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
        },
        { /* 87 */
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 2401, 3304, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 88 */
            { 2401, 3304, { 0 } },
            { 2401, 3304, { 0 } },
        },
        { /* 89 */
            { 2401, 3304, { 0 } },
            { 2401, 3304, { 0 } },
        },
        { /* 90 */
            { 2401, 3304, { 0 } },
            { 2401, 3304, { 0 } },
        },
        { /* 91 */
            { 2401, 3304, { 0 } },
            { 2401, 3304, { 0 } },
        },
        { /* DUELIST_WINGED_KURIBOH */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_OJAMA_YELLOW */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_CHUMLEY_2 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 95 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
    },
    { /* Phase 6 */
        { /* 0 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_JADEN */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_SYRUS */
            { 3401, 3503, { 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, 0, 0, AREA_WEST,
                AREA_WEST, AREA_WEST, 0, 0 } },
            { 3401, 3503, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0, AREA_WEST,
                AREA_WEST, AREA_WEST, 0, AREA_SOUTH, AREA_SOUTH, 0, 0, 0 } },
        },
        { /* DUELIST_CHUMLEY */
            { 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, AREA_CENTRE,
                AREA_CENTRE, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
            { 0, 0, { 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_NORTH, AREA_NORTH, 0, 0, 0, AREA_EAST,
                AREA_EAST, 0, AREA_NORTH, AREA_NORTH } },
        },
        { /* 4 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_GIRLS_DORM) } },
            { 3401, 3903, { 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_EAST, AREA_SOUTH, AREA_SOUTH, AREA_WEST, AREA_WEST,
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE) } },
        },
        { /* DUELIST_CHAZZ */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 6 */
            { 3401, 3903, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
            { 3401, 3903, { 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE, AREA_CENTRE,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_EAST, AREA_EAST,
                AREA_EAST } },
        },
        { /* DUELIST_ZANE */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 8 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                AREA_EAST, AREA_EAST, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_EAST, 0 } },
            { 3401, 3903, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), 0, 0, 0 } },
        },
        { /* 9 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), 0 } },
            { 3401, 3903, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM) } },
        },
        { /* 10 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 11 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 12 */
            { 3401, 3903, { 0, 0, 0, 0, 0, INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE,
                AREA_CENTRE, INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT) } },
            { 3401, 3903, { AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_BLUE_DORM), AREA_EAST,
                AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_CENTRE, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
        },
        { /* 13 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_CENTRE, AREA_CENTRE, AREA_EAST, AREA_EAST } },
            { 3401, 3903, { 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_EAST, 0, 0, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE, AREA_CENTRE } },
        },
        { /* 14 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, 0, AREA_EAST,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH } },
            { 3401, 3903, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH, INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, 0 } },
        },
        { /* 15 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST } },
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_WEST } },
        },
        { /* 16 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 17 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 18 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_HASSLEBERRY */
            { 3901, 3903, { 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_NORTH,
                AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0 } },
            { 3901, 3903, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_CENTRE, AREA_CENTRE, 0, 0, 0, 0, 0 } },
        },
        { /* 20 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 21 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 22 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 23 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 24 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_CROWLER */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM), AREA_NORTH, AREA_NORTH, 0, 0,
                INSIDE(PLACE_BLUE_DORM) } },
            { 3401, 3903, { 0, 0, 0, 0, AREA_NORTH, INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), AREA_CENTRE, AREA_CENTRE, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, 0, 0, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM) } },
        },
        { /* 26 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 27 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM) } },
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH } },
        },
        { /* 28 */
            { 3401, 3903, { 0, 0, 0, 0, 0, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM) } },
            { 3401, 3903, { 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST, 0, 0, 0, 0, AREA_EAST, AREA_EAST } },
        },
        { /* 29 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 30 */
            { 3401, 3903, { 0 } },
            { 3401, 3903, { AREA_NORTH, AREA_NORTH, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        },
        { /* 31 */
            { 3401, 3903, { 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
            { 3401, 3903, { 0 } },
        },
        { /* 32 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 33 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 34 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 35 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 36 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 37 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 38 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 39 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 40 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 41 */
            { 0, 0, { 0 } },
            { 3401, 3903, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST,
                AREA_WEST, AREA_WEST } },
        },
        { /* 42 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 43 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 44 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BLAIR */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 46 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 47 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 48 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT) } },
            { 0, 0, { 0 } },
        },
        { /* 49 */
            { 0, 0, { 0 } },
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_HOT_SPRINGS),
                INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS),
                INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS) } },
        },
        { /* 50 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 51 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 52 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 53 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 54 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_DON_ZALOOG */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 56 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 57 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 58 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 59 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 60 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 61 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 62 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_DARK_ZANE */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 64 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 65 */
            { 3401, 3903, { 0, 0, 0, 0, 0, AREA_NORTH, AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST,
                AREA_EAST, AREA_EAST, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE } },
            { 3401, 3903, { AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), 0, 0, 0, 0, 0, 0 } },
        },
        { /* 66 */
            { 3401, 3903, { 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST, AREA_EAST, AREA_EAST } },
            { 3401, 3903, { INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, INSIDE(PLACE_BLUE_DORM), AREA_SOUTH, 0, 0, 0, 0, 0 } },
        },
        { /* 67 */
            { 3401, 3903, { 0 } },
            { 3401, 3903, { 0, 0, 0, 0, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, 0, 0 } },
        },
        { /* 68 */
            { 3401, 3903, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH, 0, 0 } },
            { 3401, 3903, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, 0, AREA_SOUTH, 0, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH } },
        },
        { /* 69 */
            { 3401, 3903, { 0, 0, 0, 0, 0, AREA_WEST, 0, AREA_WEST, AREA_WEST, 0, AREA_WEST,
                AREA_WEST, 0, 0, 0, 0 } },
            { 3401, 3903, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST,
                AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), 0, 0, 0 } },
        },
        { /* 70 */
            { 3401, 3903, { 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, 0, AREA_WEST, AREA_WEST, 0, 0,
                AREA_WEST, AREA_WEST, AREA_WEST, 0 } },
            { 3401, 3903, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                AREA_WEST, AREA_WEST } },
        },
        { /* 71 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BANNER */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_BLAIR_2 */
            { 0, 0, { 0 } },
            { 3401, 3903, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_SOUTH, AREA_SOUTH, AREA_CENTRE,
                AREA_CENTRE, AREA_SOUTH, AREA_SOUTH, AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST,
                AREA_WEST } },
        },
        { /* DUELIST_SYRUS_2 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_CHAZZ_2 */
            { 3401, 3903, { 0, 0, 0, 0, 0, AREA_CENTRE, INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_NORTH,
                AREA_NORTH, AREA_NORTH, AREA_NORTH } },
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
        },
        { /* 76 */
            { 3401, 3903, { 0 } },
            { 3401, 3903, { 0 } },
        },
        { /* 77 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 78 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 79 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
        },
        { /* 80 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 81 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 82 */
            { 3401, 3903, { 0 } },
            { 3401, 3903, { 0 } },
        },
        { /* 83 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
        },
        { /* 84 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 85 */
            { 3401, 3903, { 0 } },
            { 3401, 3903, { 0 } },
        },
        { /* 86 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
        },
        { /* 87 */
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 3401, 3903, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 88 */
            { 3401, 3903, { 0 } },
            { 3401, 3903, { 0 } },
        },
        { /* 89 */
            { 3401, 3903, { 0 } },
            { 3401, 3903, { 0 } },
        },
        { /* 90 */
            { 3401, 3903, { 0 } },
            { 3401, 3903, { 0 } },
        },
        { /* 91 */
            { 3401, 3903, { 0 } },
            { 3401, 3903, { 0 } },
        },
        { /* DUELIST_WINGED_KURIBOH */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_OJAMA_YELLOW */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_CHUMLEY_2 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 95 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
    },
    { /* Phase 7 */
        { /* 0 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_JADEN */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_SYRUS */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_CHUMLEY */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 4 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_GIRLS_DORM) } },
            { 4001, 4403, { 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_EAST, AREA_SOUTH, AREA_SOUTH, AREA_WEST, AREA_WEST,
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE) } },
        },
        { /* DUELIST_CHAZZ */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 6 */
            { 4001, 4403, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
            { 4001, 4403, { 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE, AREA_CENTRE,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_EAST, AREA_EAST,
                AREA_EAST } },
        },
        { /* DUELIST_ZANE */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 8 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                AREA_EAST, AREA_EAST, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), AREA_EAST, 0 } },
            { 4001, 4403, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), 0, 0, 0 } },
        },
        { /* 9 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), 0 } },
            { 4001, 4403, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM) } },
        },
        { /* 10 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 11 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 12 */
            { 4001, 4403, { 0, 0, 0, 0, 0, INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE,
                AREA_CENTRE, INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT) } },
            { 4001, 4403, { AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_BLUE_DORM), AREA_EAST,
                AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_CENTRE, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
        },
        { /* 13 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_CENTRE, AREA_CENTRE, AREA_EAST, AREA_EAST } },
            { 4001, 4403, { 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_EAST, 0, 0, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE, AREA_CENTRE } },
        },
        { /* 14 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, 0, AREA_EAST,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH } },
            { 4001, 4403, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH, INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, 0 } },
        },
        { /* 15 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_WEST } },
        },
        { /* 16 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 17 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 18 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_HASSLEBERRY */
            { 4001, 4403, { 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_NORTH,
                AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0 } },
            { 4001, 4403, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_CENTRE, AREA_CENTRE, 0, 0, 0, 0, 0 } },
        },
        { /* 20 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 21 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 22 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 23 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 24 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_CROWLER */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM), AREA_NORTH, AREA_NORTH, 0, 0,
                INSIDE(PLACE_BLUE_DORM) } },
            { 4001, 4403, { 0, 0, 0, 0, AREA_NORTH, INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), AREA_CENTRE, AREA_CENTRE, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, 0, 0, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM) } },
        },
        { /* 26 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 27 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM) } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH } },
        },
        { /* 28 */
            { 4001, 4403, { 0, 0, 0, 0, 0, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST,
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM) } },
            { 4001, 4403, { 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST, 0, 0, 0, 0, AREA_EAST, AREA_EAST } },
        },
        { /* 29 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 30 */
            { 4001, 4403, { 0 } },
            { 4001, 4403, { AREA_NORTH, AREA_NORTH, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        },
        { /* 31 */
            { 4001, 4403, { 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
            { 4001, 4403, { 0 } },
        },
        { /* 32 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 33 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 34 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 35 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 36 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 37 */
            { 4002, 4403, { 0 } },
            { 4002, 4403, { AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE,
                AREA_CENTRE, 0, 0, 0, 0 } },
        },
        { /* 38 */
            { 4002, 4403, { 0 } },
            { 4002, 4403, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_NORTH, AREA_NORTH, 0, 0, 0,
                0 } },
        },
        { /* 39 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 40 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 41 */
            { 0, 0, { 0 } },
            { 0, 0, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST } },
        },
        { /* 42 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 43 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 44 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BLAIR */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 46 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 47 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 48 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT) } },
            { 0, 0, { 0 } },
        },
        { /* 49 */
            { 0, 0, { 0 } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_HOT_SPRINGS),
                INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS),
                INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS) } },
        },
        { /* 50 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 51 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 52 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 53 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 54 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_DON_ZALOOG */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 56 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 57 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 58 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 59 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 60 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 61 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 62 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_DARK_ZANE */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 64 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* 65 */
            { 4001, 4403, { 0, 0, 0, 0, 0, AREA_NORTH, AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST,
                AREA_EAST, AREA_EAST, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE } },
            { 4001, 4403, { AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), 0, 0, 0, 0, 0, 0 } },
        },
        { /* 66 */
            { 4001, 4403, { 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST, AREA_EAST, AREA_EAST } },
            { 4001, 4403, { INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, INSIDE(PLACE_BLUE_DORM), AREA_SOUTH, 0, 0, 0, 0, 0 } },
        },
        { /* 67 */
            { 4001, 4403, { 0 } },
            { 4001, 4403, { 0, 0, 0, 0, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, 0, 0 } },
        },
        { /* 68 */
            { 4001, 4403, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH, 0, 0 } },
            { 4001, 4403, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, 0, AREA_SOUTH, 0, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH } },
        },
        { /* 69 */
            { 4001, 4403, { 0, 0, 0, 0, 0, AREA_WEST, 0, AREA_WEST, AREA_WEST, 0, AREA_WEST,
                AREA_WEST, 0, 0, 0, 0 } },
            { 4001, 4403, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST,
                AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), 0, 0, 0 } },
        },
        { /* 70 */
            { 4001, 4403, { 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, 0, AREA_WEST, AREA_WEST, 0, 0,
                AREA_WEST, AREA_WEST, AREA_WEST, 0 } },
            { 4001, 4403, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                AREA_WEST, AREA_WEST } },
        },
        { /* 71 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BANNER */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
        { /* DUELIST_BLAIR_2 */
            { 0, 0, { 0 } },
            { 4001, 4403, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_SOUTH, AREA_SOUTH, AREA_CENTRE,
                AREA_CENTRE, AREA_SOUTH, AREA_SOUTH, AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST,
                AREA_WEST } },
        },
        { /* DUELIST_SYRUS_2 */
            { 4302, 4303, { 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, 0, 0, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST } },
            { 4302, 4303, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0, AREA_WEST,
                AREA_WEST, AREA_WEST, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH
                } },
        },
        { /* DUELIST_CHAZZ_2 */
            { 4001, 4403, { 0, 0, 0, 0, 0, AREA_CENTRE, INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_NORTH,
                AREA_NORTH, AREA_NORTH, AREA_NORTH } },
            { 4001, 4403, { 0, 0, AREA_NORTH, 0, AREA_NORTH, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH } },
        },
        { /* 76 */
            { 4001, 4403, { 0 } },
            { 4001, 4403, { 0 } },
        },
        { /* 77 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 78 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 79 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
        },
        { /* 80 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 81 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 82 */
            { 4001, 4403, { 0 } },
            { 4001, 4403, { 0 } },
        },
        { /* 83 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
        },
        { /* 84 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 85 */
            { 4001, 4403, { 0 } },
            { 4001, 4403, { 0 } },
        },
        { /* 86 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
        },
        { /* 87 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 88 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 89 */
            { 4001, 4403, { 0 } },
            { 4001, 4403, { 0 } },
        },
        { /* 90 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 91 */
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
            { 4001, 4403, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
        },
        { /* DUELIST_WINGED_KURIBOH */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_OJAMA_YELLOW */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_CHUMLEY_2 */
            { 4002, 4403, { 0 } },
            { 4002, 4403, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_CENTRE, AREA_WEST, AREA_WEST, AREA_WEST } },
        },
        { /* 95 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
    },
    { /* Phase 8 */
        { /* 0 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_JADEN */
            { 4501, 4501, { 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
            { 4501, 4501, { 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_WEST, AREA_WEST,
                AREA_WEST, AREA_WEST, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH } },
        },
        { /* DUELIST_SYRUS */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { 0 } },
        },
        { /* DUELIST_CHUMLEY */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { 0 } },
        },
        { /* 4 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, 0, 0, AREA_SOUTH,
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM) } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_SOUTH, AREA_SOUTH, AREA_WEST,
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE) } },
        },
        { /* DUELIST_CHAZZ */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { 0 } },
        },
        { /* 6 */
            { 4501, 4501, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH, AREA_EAST, AREA_EAST, AREA_EAST, INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM) } },
            { 4501, 4501, { 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM) } },
        },
        { /* DUELIST_ZANE */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { 0 } },
        },
        { /* 8 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST } },
            { 4501, 4501, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, 0, 0, 0, 0, 0, 0, 0, 0 } },
        },
        { /* 9 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST } },
            { 4501, 4501, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, AREA_CENTRE, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, 0, 0, INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM),
                0, 0, 0, 0 } },
        },
        { /* 10 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 11 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 12 */
            { 4501, 4501, { 0, 0, 0, 0, 0, INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE,
                AREA_CENTRE, INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT) } },
            { 4501, 4501, { AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_BLUE_DORM), 0,
                AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, 0,
                AREA_NORTH, AREA_NORTH, AREA_NORTH } },
        },
        { /* 13 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_CENTRE, AREA_CENTRE, AREA_EAST, AREA_EAST } },
            { 4501, 4501, { 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_EAST, 0, 0, 0, 0, 0,
                AREA_CENTRE, AREA_CENTRE } },
        },
        { /* 14 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH } },
            { 4501, 4501, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH, INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, 0 } },
        },
        { /* 15 */
            { 4501, 4501, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH, 0, 0, 0, 0, 0 } },
            { 4501, 4501, { 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, 0, 0, 0,
                AREA_CENTRE, AREA_CENTRE, 0, AREA_WEST, AREA_WEST, AREA_WEST } },
        },
        { /* 16 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 17 */
            { 4501, 4501, { 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_EAST, AREA_EAST,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST }
                },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, AREA_WEST, AREA_WEST } },
        },
        { /* 18 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_HASSLEBERRY */
            { 4501, 4501, { 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_NORTH,
                AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0 } },
            { 4501, 4501, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_CENTRE, AREA_CENTRE, 0, 0, 0, 0, 0 } },
        },
        { /* 20 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 21 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 22 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 23 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 24 */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { 0 } },
        },
        { /* DUELIST_CROWLER */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM), AREA_NORTH, AREA_NORTH, 0, 0,
                INSIDE(PLACE_BLUE_DORM) } },
            { 4501, 4501, { 0, 0, 0, 0, AREA_NORTH, INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), AREA_CENTRE, AREA_CENTRE, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, 0, 0, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM) } },
        },
        { /* 26 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 27 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0,
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM) } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH } },
        },
        { /* 28 */
            { 4501, 4501, { 0, 0, 0, 0, 0, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), 0, 0, AREA_EAST, AREA_EAST, INSIDE(PLACE_GIRLS_DORM),
                INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM), INSIDE(PLACE_GIRLS_DORM) } },
            { 4501, 4501, { 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST, 0, 0, 0, 0, AREA_EAST, AREA_EAST } },
        },
        { /* 29 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 30 */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { 0 } },
        },
        { /* 31 */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { 0 } },
        },
        { /* 32 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 33 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 34 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 35 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 36 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 37 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST } },
            { 4501, 4501, { AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE,
                AREA_CENTRE, 0, 0, 0, 0 } },
        },
        { /* 38 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST } },
            { 4501, 4501, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_NORTH, AREA_NORTH, 0, 0, 0,
                0 } },
        },
        { /* 39 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 40 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 41 */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST,
                AREA_WEST, AREA_WEST } },
        },
        { /* 42 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 43 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 44 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BLAIR */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { 0 } },
        },
        { /* 46 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 47 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 48 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT) } },
            { 4501, 4501, { 0 } },
        },
        { /* 49 */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_HOT_SPRINGS),
                INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS),
                INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS), INSIDE(PLACE_HOT_SPRINGS) } },
        },
        { /* 50 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 51 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* 52 */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { 0 } },
        },
        { /* 53 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_OLD_CASTLE),
                INSIDE(PLACE_OLD_CASTLE), INSIDE(PLACE_OLD_CASTLE), INSIDE(PLACE_OLD_CASTLE) } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_OLD_CASTLE),
                INSIDE(PLACE_OLD_CASTLE), INSIDE(PLACE_OLD_CASTLE), INSIDE(PLACE_OLD_CASTLE) } },
        },
        { /* 54 */
            { 4501, 4501, { 0, 0, 0, 0, 0, INSIDE(PLACE_COLISEUM), INSIDE(PLACE_COLISEUM),
                INSIDE(PLACE_COLISEUM), INSIDE(PLACE_COLISEUM), 0, 0, INSIDE(PLACE_COLISEUM),
                INSIDE(PLACE_COLISEUM), 0, 0, 0 } },
            { 4501, 4501, { INSIDE(PLACE_COLISEUM), INSIDE(PLACE_COLISEUM), INSIDE(PLACE_COLISEUM),
                0, INSIDE(PLACE_COLISEUM), INSIDE(PLACE_COLISEUM), INSIDE(PLACE_COLISEUM), 0,
                INSIDE(PLACE_COLISEUM), INSIDE(PLACE_COLISEUM), INSIDE(PLACE_COLISEUM), 0, 0, 0, 0,
                0 } },
        },
        { /* DUELIST_DON_ZALOOG */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_SPIRIT_GATES),
                INSIDE(PLACE_SPIRIT_GATES), 0, INSIDE(PLACE_SPIRIT_GATES),
                INSIDE(PLACE_SPIRIT_GATES), INSIDE(PLACE_SPIRIT_GATES) } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_SPIRIT_GATES),
                INSIDE(PLACE_SPIRIT_GATES), 0, INSIDE(PLACE_SPIRIT_GATES),
                INSIDE(PLACE_SPIRIT_GATES), INSIDE(PLACE_SPIRIT_GATES), INSIDE(PLACE_SPIRIT_GATES),
                INSIDE(PLACE_SPIRIT_GATES) } },
        },
        { /* 56 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE) } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE) } },
        },
        { /* 57 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_HAUNTED_DORM),
                INSIDE(PLACE_HAUNTED_DORM), INSIDE(PLACE_HAUNTED_DORM), INSIDE(PLACE_HAUNTED_DORM) }
                },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_HAUNTED_DORM),
                INSIDE(PLACE_HAUNTED_DORM), INSIDE(PLACE_HAUNTED_DORM), INSIDE(PLACE_HAUNTED_DORM) }
                },
        },
        { /* 58 */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { 0 } },
        },
        { /* 59 */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE } },
        },
        { /* 60 */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { 0 } },
        },
        { /* 61 */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { 0 } },
        },
        { /* 62 */
            { 4501, 4501, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_EAST, AREA_EAST, AREA_EAST, 0, 0, 0, 0 } },
            { 4501, 4501, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, 0, 0,
                INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM), 0, AREA_CENTRE, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE } },
        },
        { /* DUELIST_DARK_ZANE */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE } },
            { 4501, 4501, { 0 } },
        },
        { /* 64 */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { 0 } },
        },
        { /* 65 */
            { 4501, 4501, { 0, 0, 0, 0, 0, AREA_NORTH, AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST,
                AREA_EAST, AREA_EAST, 0, 0, 0, 0 } },
            { 4501, 4501, { AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), 0, 0, 0, 0, 0, 0 } },
        },
        { /* 66 */
            { 4501, 4501, { 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST, 0, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, 0, AREA_EAST, AREA_EAST, AREA_EAST } },
            { 4501, 4501, { INSIDE(PLACE_BLUE_DORM), INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, INSIDE(PLACE_BLUE_DORM), AREA_SOUTH, 0, 0, 0, 0, 0 } },
        },
        { /* 67 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH } },
            { 4501, 4501, { 0, 0, 0, 0, INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM),
                INSIDE(PLACE_YELLOW_DORM), INSIDE(PLACE_YELLOW_DORM), AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST, AREA_EAST, AREA_EAST, 0, 0 } },
        },
        { /* 68 */
            { 4501, 4501, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH, 0, 0, 0, AREA_SOUTH,
                AREA_SOUTH, AREA_SOUTH, 0, 0 } },
            { 4501, 4501, { 0, 0, 0, 0, 0, AREA_SOUTH, AREA_SOUTH, 0, AREA_SOUTH, 0, AREA_SOUTH, 0,
                0, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH } },
        },
        { /* 69 */
            { 4501, 4501, { 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, 0,
                0, 0, 0, 0, 0 } },
            { 4501, 4501, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0 } },
        },
        { /* 70 */
            { 4501, 4501, { 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, 0,
                0, 0, 0, 0, 0 } },
            { 4501, 4501, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0 } },
        },
        { /* 71 */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_BANNER */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH } },
        },
        { /* DUELIST_BLAIR_2 */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { AREA_EAST, AREA_EAST, AREA_EAST, AREA_SOUTH, AREA_SOUTH, AREA_CENTRE,
                AREA_CENTRE, AREA_SOUTH, AREA_SOUTH, AREA_WEST, INSIDE(PLACE_LIGHT_HOUSE),
                INSIDE(PLACE_LIGHT_HOUSE), INSIDE(PLACE_LIGHT_HOUSE), AREA_WEST, AREA_WEST,
                AREA_WEST } },
        },
        { /* DUELIST_SYRUS_2 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST,
                AREA_WEST, 0, 0 } },
            { 4501, 4501, { AREA_NORTH, AREA_NORTH, AREA_NORTH, AREA_NORTH, 0, 0, 0, AREA_WEST,
                AREA_WEST, AREA_WEST, 0, AREA_SOUTH, AREA_SOUTH, 0, 0, 0 } },
        },
        { /* DUELIST_CHAZZ_2 */
            { 4501, 4501, { 0, 0, 0, 0, 0, AREA_CENTRE, INSIDE(PLACE_BLUE_DORM),
                INSIDE(PLACE_BLUE_DORM), 0, AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_NORTH,
                AREA_NORTH, AREA_NORTH, AREA_NORTH } },
            { 4501, 4501, { 0, 0, AREA_NORTH, 0, AREA_NORTH, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH } },
        },
        { /* 76 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_HAUNTED_DORM), INSIDE(PLACE_HAUNTED_DORM), INSIDE(PLACE_HAUNTED_DORM),
                INSIDE(PLACE_HAUNTED_DORM) } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_HAUNTED_DORM), INSIDE(PLACE_HAUNTED_DORM), INSIDE(PLACE_HAUNTED_DORM),
                INSIDE(PLACE_HAUNTED_DORM) } },
        },
        { /* 77 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 78 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 79 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
        },
        { /* 80 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 81 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 82 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_HAUNTED_DORM), INSIDE(PLACE_HAUNTED_DORM), INSIDE(PLACE_HAUNTED_DORM),
                INSIDE(PLACE_HAUNTED_DORM) } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_HAUNTED_DORM), INSIDE(PLACE_HAUNTED_DORM), INSIDE(PLACE_HAUNTED_DORM),
                INSIDE(PLACE_HAUNTED_DORM) } },
        },
        { /* 83 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
        },
        { /* 84 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 85 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT) } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT) } },
        },
        { /* 86 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
        },
        { /* 87 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 88 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL), INSIDE(PLACE_DRIED_WELL),
                INSIDE(PLACE_DRIED_WELL) } },
        },
        { /* 89 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT) } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT), INSIDE(PLACE_POWER_PLANT),
                INSIDE(PLACE_POWER_PLANT) } },
        },
        { /* 90 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_NORTH, AREA_NORTH, AREA_NORTH,
                AREA_NORTH, AREA_NORTH } },
        },
        { /* 91 */
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
            { 4501, 4501, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, AREA_EAST, AREA_EAST, AREA_EAST,
                AREA_EAST, AREA_EAST } },
        },
        { /* DUELIST_WINGED_KURIBOH */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_OJAMA_YELLOW */
            { -1, 0, { 0 } },
            { -1, 0, { 0 } },
        },
        { /* DUELIST_CHUMLEY_2 */
            { 4501, 4501, { 0 } },
            { 4501, 4501, { AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_WEST, AREA_CENTRE,
                AREA_CENTRE, AREA_CENTRE, AREA_CENTRE, AREA_SOUTH, AREA_SOUTH, AREA_SOUTH,
                AREA_CENTRE, AREA_WEST, AREA_WEST, AREA_WEST } },
        },
        { /* 95 */
            { 0, 0, { 0 } },
            { 0, 0, { 0 } },
        },
    },
};
