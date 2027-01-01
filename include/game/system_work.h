#ifndef GAME_SYSTEM_WORK_H_
#define GAME_SYSTEM_WORK_H_

#include "types.h"

/* Player zero has separate coordinates. The other duelists share a record when
 * Duelist_GetPerson returns the same number for them. */
typedef struct DuelistState {
    fx32 x, y;
    u32 area : 8;                   /* 0x08: 0 when the duelist is not on the map */
    u32 talkedHere : 1;             /* the player has met the duelist in this area */
    u32 duelist : 8, : 15;          /* the number that the person has now */
    s32 met : 16, : 16;
    u32 placeVisible : 1;           /* 0x10: the list of duelists shows where the person is */
    u32 recipeReceived : 1;
    u32 givenItems : 2;             /* a bit for each item of Duelist_ListClosetItems */
    u32 duelsToday : 8, : 20;
    u8 results[3], unk17;
} DuelistState;                     /* 0x18 bytes */

typedef struct StoryRequest {
    void *script;
    int nextScene;
    int chapterScript;              /* CHAPTER_SCRIPT, 0 for none */
    u32 trigger : 4, : 28;          /* STORY_TRIGGER_ */
    u32 flags;                      /* 0x10: STORY_... */
    u32 duelist : 8, : 6, ownCard : 16, : 2;
    union {
        u32 flags18;
        struct { u32 card : 16, : 16; };
        struct { u32 yourCard : 16, yourPack : 8, : 8; };
        struct { u32 : 16, listNumber : 8, : 8; };
    };
    union {
        struct { u32 place : 8, duelPlace : 8, duelKind : 5, : 11; };
        struct { u32 : 8; s32 value : 8, kind : 5, : 11; };
    };
} StoryRequest;                     /* 0x20 bytes */

typedef struct SavedSystem {
    DuelistState people[86];
    StoryRequest event;             /* 0x810 */
    char pad830[0xa0];
    u32 area : 4, lastOpponent : 8;
    u32 duelResult : 4;             /* RESULT_ */
    u32 time : 8, : 8;
    union {
        u32 calendar;
        struct {
            u32 day : 16;           /* 0x8d4 */
            s32 place : 8;          /* where the player is: see MAP_EVENT_PLACE; 0: none */
            s32 duelist : 8;        /* met there; at a map event the number of its map mark */
        };
    };
    union {
        u32 flags8d8;
        struct {
            u32 chapterEnabled : 1, : 31;
        };
    };
    u32 storyDay;                   /* 0x8dc: set by SysWork_MarkStoryDay; events wait from it */
    /* 0x8e0. storyChosen: the story has asked for a duel that was not fought yet (a guess from
     * who sets it; Duelist_CountDuel clears it). keepStoryDay: the story is only looked ahead.
     * dispatchAgain: Story_DispatchChapter runs the handler of the chapter that is set now. */
    u32 storyChosen : 1, keepStoryDay : 1, dispatchAgain : 1, : 4, visitEventSeen : 1, : 5;
    u32 duelsSinceSpirit : 8, : 11;
    u32 spiritDuelDay : 16;         /* 0x8e4 */
    u32 shipPoints : 8;             /* both ships need SHIP_POINTS_DUE */
    u32 rareDuelistPoints : 8;      /* half of them count in Area_GetRareDuelistChance */
    u32 firstSpirit : 8;            /* 0x8e8 */
    u32 allIcons : 1;               /* a guess: the map shows the icon of every duelist it can */
    u32 seikoSeen : 1;              /* the store has shown the first script with clerk 2 */
    u32 referenceRoomSeen : 1;      /* the first visit to the open reference room */
    u32 mapMusic : 8, showWindow : 1, hideWindow : 1, : 11;
    char pad8ec[8];
    u32 openPlaces;                 /* 0x8f4: bit zero is map place 1 */
    u32 duelistsPlaced : 8;         /* 0x8f8: how many Area_PlaceDuelists put on the map */
    u32 metDuelist4AtLighthouseEarly : 1;
    u32 firstShipMailSent : 1, secondShipMailSent : 1;
    u32 secondShipEnabled : 1, northOpen : 1, : 2, gameCleared : 1, : 3;
    u32 backgroundVariant : 3, : 10;
    int mapMarks;                   /* 0x8fc: bit zero marks place 1 */
    u32 places : 8;                 /* 0x900 */
    u32 duelledSpirit : 1;
    u32 keepMusic : 2, noFade : 1, noWindow : 1, : 6;
    u32 unk900_19 : 2, unk900_21 : 1, : 2;      /* cleared by StoryEvent_ClearNextSceneAndPlace */
    u32 staysUp : 1, : 3;           /* a guess: the story keeps the player up. No sleep, not sent
                                     * home; the pack shop gets new stock when it is sold out */
    u32 chapterScriptReady : 1, : 3;
    u32 preLists;
    fx32 playerX, playerY;          /* 0x908 */
    fx32 pointX, pointY;
    int scriptStep;                 /* 0x918: STORY_READY, ... */
    int chapter;                    /* 0x91c */
    u32 part;
    /* 0x924: counts down the scripts of a part. 1 until the chapter's handler sets a higher
     * number. Story_StartChapterScript calls Story_Advance as it loads a script: that takes one
     * off, or from 2 or 1 sets 1 and advances unless holdPart is set. */
    u32 partStep;
    int holdPart;
} SavedSystem;                      /* 0x92c bytes, at gSave + 0xc */

enum { SHIP_POINTS_DUE = 15 };

/* StoryRequest.flags: what the duelist gives or tells after a duel, what a meeting is, and where the
 * player is sent. The paired travel scripts have separate _0 and _1 files. */
enum {
    STORY_GIVE_CLOSET_ITEM = 0x2, STORY_REVEAL_PLACE = 0x4, STORY_GIVE_RECIPE = 0x8,
    STORY_GIVE_CARD = 0x10, STORY_GIVE_SPIRIT = 0x20,
    STORY_TALK_ONLY = 0x80,         /* a meeting without a duel */
    STORY_DUEL = 0x100, STORY_SHADOW_DUEL = 0x200,
    STORY_GO_HOME = 0x2000, STORY_GO_SCHOOL = 0x4000, STORY_GO_SCHOOL_R = 0x8000,
    STORY_GO_TEST = 0x10000, STORY_GO_TEST_R = 0x20000
};
/* StoryRequest.flags18, above the card or the pack. The unknown one is set by StoryEvent_Prepare
 * when it finds neither a chapter script nor that the day is over; nothing reads it. */
#define STORY_UNK_1000000 0x1000000
#define STORY_CHAPTER_SCRIPT_STARTED 0x2000000
/* SavedSystem.scriptStep */
enum { STORY_READY, STORY_CHECK_DUEL, STORY_AFTER_DUEL, STORY_TEST_NEXT, STORY_TRAVEL_NEXT };

/* Where the player is or what comes next, set by the scenes with StoryEvent_SetTrigger (the end of
 * a duel by StoryEvent_HandleDuelEnd): in the Academy, in their own room, on the map, at a duelist
 * or a new event there, at the end of a duel, going to bed. */
enum {
    STORY_TRIGGER_ACADEMY = 3, STORY_TRIGGER_ROOM, STORY_TRIGGER_MAP, STORY_TRIGGER_MEETING,
    STORY_TRIGGER_DUEL_END, STORY_TRIGGER_SLEEP
};

/* Of SysWork_GetWeekday. */
enum { SUNDAY, MONDAY, TUESDAY, WEDNESDAY, THURSDAY, FRIDAY, SATURDAY };

/* Story_HandleChapterN, called by Story_DispatchChapter, looks at the current part of chapter N
 * and, if its conditions hold, puts the number of a script into event->chapterScript.
 * That number, as Ov000_FindChapterScript takes it apart for the file name: */
#define CHAPTER_SCRIPT(chapter, part, script) ((chapter) << 16 | (part) << 8 | (script))

/* SavedSystem.duelResult, and the index in DuelistState.results. */
enum { RESULT_WON, RESULT_LOST, RESULT_DRAWN };

enum { PART_OF_DAY_NIGHT = 2 };     /* of SysWork_GetPartOfDay */

/* The buildings of the map as MapPlace_Open counts them; PLACE_ in ov011_core.h. */
enum {
    MAP_DUEL_ACADEMY = 1, MAP_BLUE_DORM, MAP_RED_DORM, MAP_POWER_PLANT, MAP_LIGHT_HOUSE,
    MAP_GIRLS_DORM, MAP_YELLOW_DORM, MAP_OLD_CASTLE, MAP_HOT_SPRINGS, MAP_COLISEUM,
    MAP_SPIRIT_GATES, MAP_HAUNTED_DORM, MAP_DRIED_WELL
};
/* The bits of the two ships in SavedSystem.openPlaces; OPEN_SHIP_ in ov011_core.h. */
#define PLACE_BIT_FIRST_SHIP 0x2000
#define PLACE_BIT_SECOND_SHIP 0x4000
/* SavedSystem.place: an event marked on the map, a building of the map, or below a room of the
 * Academy. */
#define MAP_EVENT_PLACE 101
#define PLACE_ON_MAP(building) (MAP_EVENT_PLACE + (building))
/* The rooms of the Academy that the story opens and closes; they follow FIRST_ACADEMY_PLACE. */
enum {
    ACADEMY_CHANCELLORS_OFFICE = 0x78,
    ACADEMY_INFIRMARY = 0x7a,
    ACADEMY_OFFICIAL_FIELD = 0x7b
};

/* The scripts that ReferenceRoom_ChooseScripts asks for. DONE stands for three bits: one for each
 * part of the tutorial, or for each difficulty of the puzzles. */
enum {
    REFERENCE_CLOSED = 0x400,
    REFERENCE_FIRST_VISIT = 0x800,
    REFERENCE_NEW_TUTORIAL = 0x1000,
    REFERENCE_NEW_PUZZLE = 0x2000,
    REFERENCE_NOTHING_NEW = 0x4000,
    REFERENCE_TUTORIAL_DONE = 0x8000,
    REFERENCE_PUZZLE_DONE = 0x40000,
    REFERENCE_LEAVE = 0x200000
};

/* One row for each duelist number, from the game's file CharParam.inc. The chances are the base of
 * a threshold: StoryEvent_CheckDuelist wants a roll of 0 to 100 below it, so 100 can still fail. */
typedef struct {
    s8 kind;                        /* CHAR_... */
    s8 unk1;
    s8 spiritChance;                /* the spirit joins the player */
    s8 placeChance;                 /* the duelist tells where to find him or her; 0: never */
    s8 recipeChance;
    s8 cardChance;
    s8 closetItemChance;
} CharParam;                        /* 7 bytes */
extern const CharParam gDuelistParams[96];
enum {
    CHAR_UNUSED = -1,
    CHAR_SHADOW = 2,                /* duels are shadow duels */
    CHAR_FIRST_SHIP = 3,            /* only there with that ship */
    CHAR_SECOND_SHIP = 4
};

extern int MapPlace_GetBitForPlace(int place);
extern SavedSystem *GetSystemWork(void);
#define SAVED_SYSTEM() GetSystemWork()
#define FIRST_ACADEMY_PLACE 0x75

#endif /* GAME_SYSTEM_WORK_H_ */
