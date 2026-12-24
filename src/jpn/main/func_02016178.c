extern char *GetSystemWork(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_GetDay(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_IsMondayToThursday(void);
extern int SysWork_GetPlace(void);
extern void SysWork_OpenPlace(int);
extern void Academy_ClosePlace(int);
extern void SysWork_MarkStoryDay(void);
extern int StoryEvent_GetTrigger(void *o);

struct Bit0 { unsigned int b : 1; };

void func_02016178(void *o) {
    char *w = GetSystemWork();

    if (((struct Bit0 *)(w + 0x8d8))->b == 0) {
        return;
    }

    switch (*(int *)(w + 0x920)) {
    case 1:
        if (StoryEvent_GetTrigger(o) != 4) {
            return;
        }
        if (SysWork_IsMondayToThursday() == 0) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(w + 0x8dc) + 2)) {
            return;
        }
        *(int *)((char *)o + 8) = 0x00180100;
        SysWork_MarkStoryDay();
        *(int *)(w + 0x8f8) |= 0x800;
        return;
    case 2:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(w + 0x8dc) + 1)) {
            return;
        }
        if (StoryEvent_GetTrigger(o) != 5) {
            return;
        }
        *(int *)((char *)o + 8) = 0x00180200;
        SysWork_OpenPlace(0x78);
        *(int *)(w + 0x900) |= 0x1000000;
        return;
    case 3:
        if (StoryEvent_GetTrigger(o) != 3) {
            return;
        }
        if (SysWork_GetPlace() != 0x78) {
            return;
        }
        *(int *)((char *)o + 8) = 0x00180300;
        Academy_ClosePlace(0x78);
        return;
    }
}
