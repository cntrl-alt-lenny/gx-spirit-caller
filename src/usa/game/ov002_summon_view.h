#ifndef GAME_OV002_SUMMON_VIEW_H_
#define GAME_OV002_SUMMON_VIEW_H_

/* An entry of the table at gSummonViews, sorted by id. */
typedef struct {
    unsigned short id;              /* from Card_GetMonsterVisualId */
    unsigned short pad2[17];
} SummonView;                       /* 0x24 bytes */

extern SummonView *Ov002_FindSummonView(int cardId);

#endif /* GAME_OV002_SUMMON_VIEW_H_ */
