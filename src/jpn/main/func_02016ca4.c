extern char *GetSystemWork(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_GetTimeSlot(void);
extern unsigned int Save_GetSchoolLevel(void);
extern unsigned short SysWork_GetDay(void);
extern int SysWork_GetPlace(void);
extern unsigned int SysWork_GetDuelResult(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
extern void SysWork_OpenPlace(int id);
extern void Academy_ClosePlace(int unused0);
extern void SysWork_AddMapMark(int n);
extern void SysWork_MarkStoryDay(void);
extern void SysWork_SetMusic(unsigned int value);
extern void SysWork_ClearMusic(void);
extern void MapPlace_Open(int arg);
extern void MapPlace_Close(int a0);
struct Bit0 { unsigned int b : 1; };
void func_02016ca4(void *o) {
 char *w = GetSystemWork();
 if (((struct Bit0 *)(w + 0x8d8))->b == 0) return;
 switch (*(int *)(w + 0x920)) {
 case 1:
  if (SysWork_IsWeekday() == 0) return;
  if ((int)Save_GetSchoolLevel() < 0x12) return;
  if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(w + 0x8dc) + 1)) return;
  if (SysWork_GetTimeSlot() != 5) return;
  *(int *)((char *)o + 8) = 0x001f0100;
  SysWork_OpenPlace(0x78);
  *(int *)(w + 0x900) |= 0x1000000;
  return;
 case 2:
  if (StoryEvent_GetTrigger(o) != 3) return;
  if (SysWork_GetPlace() != 0x78) return;
  *(int *)((char *)o + 8) = 0x001f0200;
  Academy_ClosePlace(0x78);
  SysWork_MarkStoryDay();
  *(int *)(w + 0x900) &= ~0x1000000;
  return;
 case 3:
  if (StoryEvent_GetTrigger(o) != 4) return;
  if (SysWork_GetTimeSlot() != 0) return;
  if ((unsigned int)SysWork_GetDay() >= (unsigned int)(*(int *)(w + 0x8dc) + 1))
   *(int *)((char *)o + 8) = 0x001f0300;
  return;
 case 4:
  if (SysWork_IsWeekday() == 0) return;
  if (SysWork_GetTimeSlot() != 5) return;
  *(int *)((char *)o + 8) = 0x001f0400;
  *(int *)(w + 0x900) |= 0x1000000;
  SysWork_SetMusic(0x13);
  MapPlace_Open(0xc);
  return;
 case 5:
  if (SysWork_GetPlace() != 0x71) return;
  *(int *)((char *)o + 8) = 0x001f0500;
  SysWork_ClearMusic();
  return;
 case 6:
  switch (*(int *)(w + 0x924)) {
  case 1: *(int *)(w + 0x924) = 6;
  case 6:
   *(int *)((char *)o + 8) = 0x001f0600;
   *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
   return;
  case 5:
   if (((struct Bit0 *)(w + 0x8e0))->b != 0) return;
   if (SysWork_GetDuelResult() == 0) { *(int *)((char *)o + 8) = 0x001f0601; return; }
   else { *(int *)((char *)o + 8) = 0x001f0602; return; }
  case 4:
   *(int *)((char *)o + 8) = 0x001f0603;
   *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
   return;
  case 3:
   if (((struct Bit0 *)(w + 0x8e0))->b != 0) return;
   if (SysWork_GetDuelResult() == 0) { *(int *)((char *)o + 8) = 0x001f0604; return; }
   else { *(int *)((char *)o + 8) = 0x001f0605; return; }
  case 2:
   *(int *)((char *)o + 8) = 0x001f0606;
   *(int *)(w + 0x900) &= ~0x1000000;
   SysWork_MarkStoryDay();
   MapPlace_Close(0xc);
   return;
  }
  break;
 case 7:
  switch (*(int *)(w + 0x924)) {
  case 1: *(int *)(w + 0x924) = 3;
  case 3:
   if (SysWork_IsWeekday() == 0) return;
   if (SysWork_GetTimeSlot() != 5) return;
   *(int *)((char *)o + 8) = 0x001f0700;
   SysWork_OpenPlace(0x78);
   *(int *)(w + 0x900) |= 0x1000000;
   return;
  case 2:
   if (StoryEvent_GetTrigger(o) != 3) return;
   if (SysWork_GetPlace() != 0x78) return;
   *(int *)((char *)o + 8) = 0x001f0701;
   SysWork_AddMapMark(4);
   Academy_ClosePlace(0x78);
   *(int *)(w + 0x900) &= ~0x1000000;
   return;
  }
  return;
 }
}









