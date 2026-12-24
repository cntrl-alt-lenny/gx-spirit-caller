extern char *GetSystemWork(void);
extern int SysWork_GetPartOfDay(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int value);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int n);
extern void SysWork_RemoveMapMark(int n);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
struct Bit0 { unsigned int b : 1; };
struct Bit1 { unsigned int pad : 1; unsigned int b : 1; };
void func_020175f8(void *o) {
    char *w = GetSystemWork();
    if (((struct Bit0 *)(w + 0x8d8))->b == 0) return;
    switch (*(int *)(w + 0x920)) {
    case 1:
        switch (*(int *)(w + 0x924)) {
        case 1:
            *(int *)(w + 0x924) = 3;
        case 3:
            if (SysWork_IsWeekday() == 0) return;
            if (SysWork_GetTimeSlot() != 0) return;
            if (StoryEvent_GetTrigger(o) != 4) return;
            if ((unsigned int)SysWork_GetDay() >= (unsigned int)*(int *)(w + 0x8dc) + 1)
                *(int *)((char *)o + 8) = 0x00220100;
            return;
        case 2:
            *(int *)((char *)o + 8) = 0x00220101;
            return;
        }
        return;
    case 2:
        if (StoryEvent_GetTrigger(o) != 4) return;
        if (SysWork_GetPartOfDay() != 2) return;
        *(int *)((char *)o + 8) = 0x00220200;
        SysWork_AddMapMark(5);
        *(int *)(w + 0x900) |= 0x1000000;
        return;
    case 3:
        switch (*(int *)(w + 0x924)) {
        case 1:
            *(int *)(w + 0x924) = 4;
        case 4:
            if (SysWork_GetPlace() != 0x65) return;
            if (SysWork_GetDuelist() != 5) return;
            *(int *)((char *)o + 8) = 0x00220300;
            *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (((struct Bit0 *)(w + 0x8e0))->b != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                *(int *)((char *)o + 8) = 0x00220304;
                if (((struct Bit1 *)(w + 0x8e0))->b == 0)
                    --*(int *)(w + 0x924);
                SysWork_MarkStoryDay();
                SysWork_RemoveMapMark(5);
                *(int *)(w + 0x900) &= ~0x1000000;
                return;
            }
            *(int *)((char *)o + 8) = 0x00220302;
            return;
        case 2:
            *(int *)((char *)o + 8) = 0x00220303;
            if (((struct Bit1 *)(w + 0x8e0))->b == 0) {
                *(int *)(w + 0x920) = 3;
                *(int *)(w + 0x924) = 5;
            }
            if (((struct Bit1 *)(w + 0x8e0))->b == 0)
                SysWork_SetPlace(0);
            return;
        }
        break;
    case 4:
        if (SysWork_IsWeekday() == 0) return;
        if (SysWork_GetTimeSlot() != 5) return;
        if ((unsigned int)SysWork_GetDay() < (unsigned int)*(int *)(w + 0x8dc) + 2) return;
        *(int *)((char *)o + 8) = 0x00220400;
        SysWork_MarkStoryDay();
        return;
    }
}
