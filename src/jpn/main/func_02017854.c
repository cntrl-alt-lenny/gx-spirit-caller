extern char *GetSystemWork(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern unsigned short SysWork_GetDay(void);
extern int SysWork_GetWeekday();
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int value);
extern int SysWork_GetPlace(void);
extern void SysWork_OpenPlace(int id);
extern void Academy_ClosePlace(int unused0);
extern void func_0201ab1c(unsigned int value);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
extern unsigned Ov000_GetMenuChoice(void);
struct Bit0 { unsigned int b : 1; };
void func_02017854(void *o) {
    char *w = GetSystemWork();
    if (((struct Bit0 *)(w + 0x8d8))->b == 0) return;
    switch (*(int *)(w + 0x920)) {
    case 1:
        if (SysWork_GetWeekday() == 1 || SysWork_GetWeekday() == 2 || SysWork_GetWeekday() == 3) {
            if (SysWork_GetTimeSlot() != 5) return;
            if ((unsigned int)SysWork_GetDay() >= (unsigned int)*(int *)(w + 0x8dc) + 1)
                *(int *)((char *)o + 8) = 0x00230100;
        }
        return;
    case 2:
        if (StoryEvent_GetTrigger(o) != 4) return;
        *(int *)((char *)o + 8) = 0x00230200;
        SysWork_MarkStoryDay();
        return;
    case 3:
        switch (*(int *)(w + 0x924)) {
        case 1:
            *(int *)(w + 0x924) = 5;
        case 5:
            if (SysWork_IsWeekday() == 0) return;
            if ((unsigned int)SysWork_GetDay() < (unsigned int)*(int *)(w + 0x8dc) + 1) return;
            if (SysWork_GetTimeSlot() != 5) return;
            *(int *)((char *)o + 8) = 0x00230300;
            *(int *)(w + 0x900) |= 0x1000000;
            SysWork_OpenPlace(0x7b);
            return;
        case 4:
            if (StoryEvent_GetTrigger(o) != 3) return;
            if (SysWork_GetPlace() != 0x7b) return;
            *(int *)((char *)o + 8) = 0x00230301;
            *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (Ov000_GetMenuChoice() == 2) {
                *(int *)(w + 0x91c) = 0x23;
                *(int *)(w + 0x920) = 3;
                *(int *)(w + 0x924) = 4;
                *(int *)(w + 0x8e0) |= 4;
                SysWork_SetPlace(0);
                return;
            }
            if (((struct Bit0 *)(w + 0x8e0))->b != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                *(int *)((char *)o + 8) = 0x00230302;
                return;
            }
            *(int *)((char *)o + 8) = 0x00230303;
            return;
        case 2:
            *(int *)((char *)o + 8) = 0x00230304;
            SysWork_MarkStoryDay();
            Academy_ClosePlace(0x7b);
            func_0201ab1c(2);
            *(int *)(w + 0x900) &= ~0x1000000;
            return;
        }
    }
}


