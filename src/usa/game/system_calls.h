#ifndef GAME_SYSTEM_CALLS_H_
#define GAME_SYSTEM_CALLS_H_

#include "system_work.h"

extern int Duelist_GetPerson(int duelist);
extern int Duelist_GetDuelsToday(int duelist);
extern int Duelist_IsSpirit(int id);
extern int SysWork_GetWeekday(void);
extern int SysWork_GetWeekdayAfter(int days);
extern int SysWork_IsWeekday(void);
extern int Weekday_IsMondayToFriday(int weekday);
extern u16 SysWork_GetDay(void);
extern u32 SysWork_GetTime(void);
extern void SysWork_SetTime(u32 time);
extern int SysWork_GetTimeSlot(void);
extern int Time_GetPartOfDay(int time);
extern int Time_GetSlot(int time);
extern int SysWork_HasMapMark(int place);
extern void Academy_OpenPlace(int place);
extern u32 SysWork_IsGameCleared(void);
extern void Story_AddChapters(int count);

/* What the handlers of the story chapters use besides. */
extern int SysWork_GetPartOfDay(void);
extern int SysWork_IsMondayToThursday(void);
extern void SysWork_MarkStoryDay(void);             /* storyDay = today, unless only looked ahead */
extern u32 SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void SysWork_SetPlace(u32 place);
extern int SysWork_GetDuelist(void);
extern void SysWork_SetDuelist(int duelist);
extern void SysWork_SetMusic(u32 music);            /* the music of the map */
extern void SysWork_ClearMusic(void);
extern void SysWork_AddMapMark(int place);
extern void SysWork_RemoveMapMark(int place);
extern void SysWork_SetBackgroundVariant(unsigned int value);
extern void SysWork_SetSecondShipEnabled(unsigned int value);
extern int SysWork_CheckFirstShip(void);
extern void Academy_ClosePlace(int place);          /* Academy_OpenPlace opens one */
extern void MapPlace_Open(int place);
extern void MapPlace_Close(int place);
extern u32 *MapPlace_GetBits(void);
extern int Duelist_GetRecord(int duelist, int result);
extern u32 StoryEvent_GetTrigger(StoryRequest *event);
extern void Mail_SendSpecial(int index);
extern u32 Save_GetSchoolLevel(void);

extern int MapPlace_GetBitForNumber(int number);
extern void SysWork_AddDays(u32 days);
extern void SysWork_AddShipAndRarePoints(int result);
extern void SysWork_AddTime(int ticks);
extern int SysWork_CheckSecondShip(void);
extern void SysWork_ResetRareDuelistPoints(void);
extern void SysWork_ClearStoryEvent(void);
extern u32 SysWork_GetBackgroundVariant(void);
extern int SysWork_GetDuelistThunk(void);
extern void SysWork_Init(void);
extern int SysWork_IsFirstShipDue(int weekday);
extern int SysWork_IsSecondShipDue(int weekday);
extern void SysWork_ResetShipPoints(void);
extern int SysWork_ReturnZeroStub(void);
extern void SysWork_SetArea(int area);
extern void SysWork_SetGameCleared(u32 cleared);
extern void SysWork_SetVisitEventSeen(u32 seen);
extern void SysWork_StartNewDay(void);
extern void Time_ComputeCurrentSlotBit(void);
extern int Time_GetSlotBit(int time);

#endif /* GAME_SYSTEM_CALLS_H_ */
