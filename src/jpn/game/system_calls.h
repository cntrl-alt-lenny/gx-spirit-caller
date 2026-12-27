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
extern void SysWork_OpenPlace(int place);
extern u32 SysWork_IsGameCleared(void);
extern void Story_AddChapters(int count);

#endif /* GAME_SYSTEM_CALLS_H_ */
