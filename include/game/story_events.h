#ifndef GAME_STORY_EVENTS_H_
#define GAME_STORY_EVENTS_H_

#include "game/system_work.h"

/* Story progression, event scripts and duel results. */

/* The kinds of a duelist's script, for Ov000_LoadScript and Story_LoadDuelistScript. */
enum {
    DUELIST_SCRIPT_TALK,
    DUELIST_SCRIPT_BEFORE_DUEL,
    DUELIST_SCRIPT_RESULT,          /* three: add SavedSystem.duelResult */
    DUELIST_SCRIPT_FIRST_MEETING = 5,
    DUELIST_SCRIPT_CLOTHES,         /* gives clothes */
    DUELIST_SCRIPT_DISK,            /* gives a duel disk */
    DUELIST_SCRIPT_PLACE,           /* tells where to find the duelist */
    DUELIST_SCRIPT_RECIPE,
    DUELIST_SCRIPT_CARD,
    DUELIST_SCRIPT_CARD_FIRST_MEETING,
    DUELIST_SCRIPT_PERSON5_ITEM1,   /* person 5 has a script for each closet item */
    DUELIST_SCRIPT_PERSON5_ITEM2,
    DUELIST_SCRIPT_SPIRIT           /* the spirit joins the player */
};

extern unsigned int Duel_GetBaseResultAmount(int i);
extern int Duel_DidOpponentSummonUriaHamonOrRaviel(void);
extern int Duel_IsShadowDuel(void);
extern int Duel_RunScene(void);
/* The second argument takes the place of the opponent level in a normal duel. */
extern void Duel_SetUpPuzzle(int puzzle, int level);
extern int StoryEvent_CheckDuelist(StoryRequest *event);
extern int StoryEvent_CheckGoHome(StoryRequest *event);
extern int StoryEvent_CheckGoToSchool(StoryRequest *event);
extern int StoryEvent_CheckPreview(StoryRequest *event);
extern void StoryEvent_HandleDuelEnd(StoryRequest *event);
extern void StoryEvent_HandleMeeting(void);
extern void StoryEvent_Prepare(StoryRequest *event);
extern int Story_GetDuelEffectVariant(void);
extern int Story_GetPhase(int chapter);
extern int Story_IsShadowDuel(void);
extern void *Story_LoadDuelistScript(int duelist, int mode);
extern int Story_LoadGoHomeScript(void);
extern int Story_LoadGoToScript(int flags, int secondPart);
extern void Story_LoadResultScript(StoryRequest *event);
/* Set the flag for duelist 4 at the lighthouse through chapter 2. */
extern void Story_SetEarlyLighthouseDuelist4Flag(void);
extern void Story_StartChapterScript(void);
extern void SysWork_SetDuelResult(u32 result);

#endif /* GAME_STORY_EVENTS_H_ */
