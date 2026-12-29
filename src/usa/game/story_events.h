#ifndef GAME_STORY_EVENTS_H_
#define GAME_STORY_EVENTS_H_

#include "../game/system_work.h"

/* Story progression, event scripts and duel results. */

extern unsigned int Duel_GetBaseResultAmount(int i);
extern int Duel_GetOpponentSummonFlagForThreeCards(void);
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
