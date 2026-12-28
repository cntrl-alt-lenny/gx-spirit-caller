#include "../../game/ov012_core.h"

extern char gOv012_PathWeekdayNcer[];
extern char gOv012_PathWeekdayNanr[];
extern char gOv012_PathWeekdayNcgr[];
extern char gOv012_PathWeekdayNclr[];
extern char gOv012_PathMapWalkHitMap[];

/* The six walk map paths repeat the same file. Only the weekday files have a known reader. */
const RoomWeekdayFiles gOv012_WeekdayFiles = {
    {
        gOv012_PathWeekdayNcer, gOv012_PathWeekdayNanr,
        gOv012_PathWeekdayNcgr, gOv012_PathWeekdayNclr
    },
    { {
        gOv012_PathMapWalkHitMap, gOv012_PathMapWalkHitMap, gOv012_PathMapWalkHitMap,
        gOv012_PathMapWalkHitMap, gOv012_PathMapWalkHitMap, gOv012_PathMapWalkHitMap
    } }
};
