typedef unsigned long long u64;
typedef unsigned int u32;
typedef struct AreaDuelistCandidate {
    u32 id : 16;
    u32 rest : 16;
} AreaDuelistCandidate;

typedef struct {
    u64 state, multiplier, increment;
} Random;

extern Random gRandom;

typedef struct {
    signed char kind, fields[6];
} CharParam;

typedef struct {
    short start, end;
    unsigned char categories[16];
} Schedule;

extern const CharParam gDuelistParams[];
extern const Schedule gDuelistSchedules[][96][2];
struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);
extern int SysWork_GetTimeSlot(void);
extern void Time_ComputeCurrentSlotBit(void);
extern int Story_GetPhase(int chapter);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern int SysWork_GetWeekday(void);
extern int Weekday_IsMondayToFriday(int weekday);
extern int Duelist_IsSpirit(int id);
extern unsigned int Area_GetSpecialDuelistChance(void);
extern unsigned int Area_GetRareDuelistChance(void);

extern int Spirit_IsObtained(int duelist);
extern int SysWork_CheckFirstShip(void);
extern int SysWork_CheckSecondShip(void);
extern int Area_GetDuelistCountLimit(int x);

static inline const Schedule *schedule(int chapter, int id, int mode) {
    return &gDuelistSchedules[Story_GetPhase(chapter) - 1][id][!Weekday_IsMondayToFriday(mode)];
}

static inline u32 MATH_Rand32(Random *context, u32 max) {
    context->state = context->multiplier * context->state + context->increment;
    if (max == 0) {
        return (u32)(context->state >> 32);
    } else {
        return (u32)(((context->state >> 32) * max) >> 32);
    }
}

void Area_PickDuelists(int category, int unused, AreaDuelistCandidate *out, int *count) {
    AreaDuelistCandidate candidates[16];
    int n, i, chapter, mode, id;
    int special, allow3, allow4, score;
    AreaDuelistCandidate *next;
    int offset, rare;
    u32 r, threshold;
    int amount, j, chosen;
    int min_amount;

    GetSystemWork();
    Time_ComputeCurrentSlotBit();
    Story_GetPhase(Story_GetChapter());
    chapter = Story_GetChapter();
    offset = SysWork_GetTimeSlot();
    r = MATH_Rand32(&gRandom, 4);
    threshold = MATH_Rand32(&gRandom, 101);
    special = r * (Area_GetSpecialDuelistChance() > threshold);
    rare = special != 0;
    if (rare) {
        threshold = MATH_Rand32(&gRandom, 101);
        rare = Area_GetRareDuelistChance() > threshold;
    }
    if (!rare) {
        rare = 0;
    } else {
        rare = special - 1;
    }
    n = 0;
    mode = SysWork_GetWeekday();
    allow3 = SysWork_CheckFirstShip();
    allow4 = SysWork_CheckSecondShip();
    next = candidates;
    *count = 0;
    for (i = 0; i < 95; i++) {
        id = i + 1;
        score = Story_GetPart();
        score += Story_GetChapter() * 100;
        if (gDuelistParams[id].kind == -1) {
            continue;
        }
        if (score < schedule(chapter, i + 1, mode)->start) {
            continue;
        }
        if (score > schedule(chapter, i + 1, mode)->end) {
            continue;
        }
        if (category != schedule(chapter, i + 1, mode)->categories[offset]) {
            continue;
        }
        if (id == 47) {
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
            case 3:
                if (allow3) {
                    break;
                }
                continue;
            case 4:
                if (allow4 == 0) {
                    continue;
                }
                break;
            }
        }
        n++;
        next->id = id;
        next++;
    }
    Area_GetDuelistCountLimit(category);
    min_amount = 1;
    amount = min_amount + MATH_Rand32(&gRandom, Area_GetDuelistCountLimit(category) - min_amount + 1);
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
            chosen = MATH_Rand32(&gRandom, n);
            out[*count].id = candidates[chosen].id;
            (*count)++;
            for (; chosen < n - 1; chosen++) {
                candidates[chosen] = candidates[chosen + 1];
            }
            n--;
        }
    }
}
