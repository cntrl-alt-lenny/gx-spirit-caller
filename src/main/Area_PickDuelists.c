#include "game/scene_random.h"
#include "game/duelist.h"
#include "game/player_rewards.h"
#include "game/story_chapters.h"
#include "game/story_events.h"
#include "game/system_calls.h"
#include "game/system_work.h"
#include "game/duelist_schedule.h"

static inline const Schedule *schedule(int chapter, int id, int weekday) {
    return &gDuelistSchedules[Story_GetPhase(chapter) - 1][id][!Weekday_IsMondayToFriday(weekday)];
}

/* As Random_Below; with a limit of 0 any 32-bit number. */
static inline u32 randomBelow(SceneRandom *random, u32 limit) {
    random->seed = random->multiplier * random->seed + random->increment;
    if (limit == 0) {
        return (u32)(random->seed >> 32);
    } else {
        return (u32)(((random->seed >> 32) * limit) >> 32);
    }
}

/* Lists the duelists who are in a place of this category now: those whose schedule covers the
 * story point and the time slot, spirits not yet obtained and the rare duelist (47) only on a
 * lucky roll, ship guests only while their ship is there. Then draws a random number of them,
 * from 1 to what the area allows; only 1 for a category above 16. */
void Area_PickDuelists(int category, int unused, AreaDuelistCandidate *out, int *count) {
    AreaDuelistCandidate candidates[16];
    int n, i, chapter, weekday, id;
    int special, firstShipHere, secondShipHere;
    int storyPoint;             /* chapter * 100 + part, as the schedules count */
    AreaDuelistCandidate *next;
    int timeSlot, rare;
    u32 roll, threshold;
    int amount, j, chosen;
    int minAmount;

    /* Results unused, as in the original. */
    GetSystemWork();
    Time_ComputeCurrentSlotBit();
    Story_GetPhase(Story_GetChapter());
    chapter = Story_GetChapter();
    timeSlot = SysWork_GetTimeSlot();
    /* special: 0, or the roll (0 to 3) when the chance for a special duelist comes up; not 0
     * lets spirits appear. rare: after a second lucky roll, special - 1; not 0 lets DUELIST_RARE
     * appear. */
    roll = randomBelow(&gRandom, 4);
    threshold = randomBelow(&gRandom, 101);
    special = roll * (Area_GetSpecialDuelistChance() > threshold);
    rare = special != 0;
    if (rare) {
        threshold = randomBelow(&gRandom, 101);
        rare = Area_GetRareDuelistChance() > threshold;
    }
    if (!rare) {
        rare = 0;
    } else {
        rare = special - 1;
    }
    n = 0;
    weekday = SysWork_GetWeekday();
    firstShipHere = SysWork_CheckFirstShip();
    secondShipHere = SysWork_CheckSecondShip();
    next = candidates;
    *count = 0;
    for (i = 0; i < DUELIST_LAST; i++) {
        id = i + 1;
        storyPoint = Story_GetPart();
        storyPoint += Story_GetChapter() * 100;
        if (gDuelistParams[id].kind == CHAR_UNUSED) {
            continue;
        }
        if (storyPoint < schedule(chapter, i + 1, weekday)->start) {
            continue;
        }
        if (storyPoint > schedule(chapter, i + 1, weekday)->end) {
            continue;
        }
        if (category != schedule(chapter, i + 1, weekday)->categories[timeSlot]) {
            continue;
        }
        if (id == DUELIST_RARE) {
            if (rare) {
            } else {
                continue;
            }
        } else if (Duelist_IsSpirit(id)) {
            if (special == 0) {
                continue;
            }
            if (!Spirit_IsObtained(id)) {
            } else {
                continue;
            }
        } else {
            switch (gDuelistParams[id].kind) {
            case CHAR_FIRST_SHIP:
                if (firstShipHere) {
                    break;
                }
                continue;
            case CHAR_SECOND_SHIP:
                if (secondShipHere == 0) {
                    continue;
                }
                break;
            }
        }
        n++;
        next->id = id;
        next++;
    }
    Area_GetDuelistCountLimit(category);        /* result unused */
    minAmount = 1;
    amount = minAmount +
             randomBelow(&gRandom, Area_GetDuelistCountLimit(category) - minAmount + 1);
    if (n == 0) {
        *count = 0;
    }
    if (category > 16) {
        amount = 1;
    }
    if (n <= amount) {
        for (j = 0; j < n; j++) {
            out[*count].id = candidates[j].id;
            (*count)++;
        }
    } else {
        for (j = 0; j < amount; j++) {
            chosen = randomBelow(&gRandom, n);
            out[*count].id = candidates[chosen].id;
            (*count)++;
            for (; chosen < n - 1; chosen++) {
                candidates[chosen] = candidates[chosen + 1];
            }
            n--;
        }
    }
}
