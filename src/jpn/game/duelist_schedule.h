#ifndef GAME_DUELIST_SCHEDULE_H_
#define GAME_DUELIST_SCHEDULE_H_

/* Inclusive story limits use chapter * 100 + part. */
typedef struct {
    short start, end;
    unsigned char categories[16];   /* one location code per time slot, or zero */
} Schedule;

/* Story phase, duelist number, then weekdays and weekends. */
extern const Schedule gDuelistSchedules[][96][2];

typedef struct AreaDuelistCandidate {
    unsigned id : 16;
    unsigned : 16;
} AreaDuelistCandidate;

extern void Area_PickDuelists(int category, int, AreaDuelistCandidate *out, int *count);

#endif
