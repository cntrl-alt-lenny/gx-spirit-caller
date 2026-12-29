#ifndef GAME_OV002_SUMMON_VIEW_H_
#define GAME_OV002_SUMMON_VIEW_H_

/* An entry of the table at gSummonViews, sorted by id. */
typedef struct {
    short id, kind, scale, angle, x, y, z, rx, ry, rz;
    short values[6];                /* 0x14, script values 6 to 11 */
    int frame;
} SummonView;                       /* 0x24 bytes */

typedef struct {
    SummonView entries[57];         /* 56 searchable views and the -1 terminator */
    unsigned int pad804[2];
} SummonViewTable;

extern SummonViewTable gSummonViews;
extern SummonView *Ov002_FindSummonView(int cardId);

int Ov002_CompareSummonViewIds(const void *left, const void *right);
void *Ov002_GetSummonView(int unused, int cardId, int allowFallback, int player, int slot);

#endif /* GAME_OV002_SUMMON_VIEW_H_ */
