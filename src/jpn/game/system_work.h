#ifndef GAME_SYSTEM_WORK_H_
#define GAME_SYSTEM_WORK_H_

#include "game/types.h"

/* Player zero has separate coordinates. The other duelists share a record when
 * Duelist_GetPerson returns the same number for them. */
typedef struct {
    fx32 x, y;
    u32 area : 8, : 24;
    s32 met : 16, : 16;
    u32 : 4, duelsToday : 8, : 20;
    u8 results[3], unk17;
} DuelistState;                     /* 0x18 bytes */

typedef struct {
    void *script;
    int nextScene;
    int chapterScript;
    u32 trigger : 4, : 28;
    u32 flags;
    u32 duelist : 8, : 24;
    u32 flags18;
    u32 : 8;
    s32 value : 8, kind : 5, : 11;
} StoryRequest;                     /* 0x20 bytes */

typedef struct {
    DuelistState people[86];
    StoryRequest event;             /* 0x810 */
    char pad830[0xa0];
    u32 area : 4, lastOpponent : 8, duelResult : 4, time : 8, : 8;
    union {
        u32 calendar;
        struct {
            u32 day : 16;           /* 0x8d4 */
            s32 place : 8, duelist : 8;
        };
    };
    union {
        u32 flags8d8;
        struct {
            u32 unk8d8 : 1, : 31;
        };
    };
    u32 storyDay;
    u32 storyChosen : 1, keepStoryDay : 1, : 5, visitEventSeen : 1, : 5;
    u32 duelsSinceSpirit : 8, : 11;
    u32 spiritDuelDay : 16, : 16;
    u32 firstSpirit : 8, : 3, mapMusic : 8, showWindow : 1, hideWindow : 1, : 11;
    char pad8ec[8];
    u32 openPlaces;                /* bit zero is map place 1 */
    u32 : 12, northOpen : 1, : 2, gameCleared : 1, : 16;
    int mapMarks;                   /* 0x8fc: bit zero marks place 1 */
    u32 places : 8, : 1, keepMusic : 2, noFade : 1, noWindow : 1, : 19;
    u32 preLists;
    fx32 playerX, playerY;          /* 0x908 */
    fx32 pointX, pointY;
    int scriptStep;
    int chapter;                    /* 0x91c */
    u32 part, unk924;
    int unk928;
} SavedSystem;                      /* 0x92c bytes, at gSave + 0xc */

/* The paired travel scripts have separate _0 and _1 files. */
enum {
    STORY_GO_HOME = 0x2000, STORY_GO_SCHOOL = 0x4000, STORY_GO_SCHOOL_R = 0x8000,
    STORY_GO_TEST = 0x10000, STORY_GO_TEST_R = 0x20000
};
enum { STORY_READY, STORY_CHECK_DUEL, STORY_AFTER_DUEL, STORY_TEST_NEXT, STORY_TRAVEL_NEXT };
extern int MapPlace_GetBit(int place);
extern char *GetSystemWork(void);
#define SAVED_SYSTEM() ((SavedSystem *)GetSystemWork())
#define FIRST_ACADEMY_PLACE 0x75

#endif /* GAME_SYSTEM_WORK_H_ */
