#include "../../game/ov012_strings.h"
#include "../../game/ov012_core.h"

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
