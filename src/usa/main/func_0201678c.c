extern char *GetSystemWork(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_OpenPlace(int id);
extern void Academy_ClosePlace(int unused0);
extern void SysWork_AddMapMark(int n);
extern void SysWork_RemoveMapMark(int n);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
struct Bit0 { unsigned int b : 1; };
void func_0201678c(void *o) {
    char *w = GetSystemWork();
    if (((struct Bit0 *)(w + 0x8d8))->b == 0) return;
    switch (*(int *)(w + 0x920)) {
    case 1:
        if (SysWork_IsWeekday() == 0) return;
        if (SysWork_GetTimeSlot() != 5) return;
        *(int *)((char *)o + 8) = 0x001c0100;
        SysWork_OpenPlace(0x78);
        *(int *)(w + 0x900) |= 0x1000000;
        return;
    case 2:
        if (StoryEvent_GetTrigger(o) != 3) return;
        if (SysWork_GetPlace() != 0x78) return;
        *(int *)((char *)o + 8) = 0x001c0200;
        Academy_ClosePlace(0x78);
        return;
    case 3:
        if (StoryEvent_GetTrigger(o) == 5)
            *(int *)((char *)o + 8) = 0x001c0300;
        return;
    case 4:
        *(int *)((char *)o + 8) = 0x001c0400;
        return;
    case 5:
        *(int *)((char *)o + 8) = 0x001c0500;
        return;
    case 6:
        *(int *)((char *)o + 8) = 0x001c0600;
        *(int *)(w + 0x900) &= ~0x1000000;
        return;
    case 7:
        if (StoryEvent_GetTrigger(o) != 8) return;
        *(int *)((char *)o + 8) = 0x001c0700;
        SysWork_AddMapMark(7);
        *(int *)(w + 0x900) |= 0x1000000;
        return;
    case 8:
        switch (*(int *)(w + 0x924)) {
        case 1:
            *(int *)(w + 0x924) = 4;
        case 4:
            if (SysWork_GetPlace() != 0x65) return;
            if (SysWork_GetDuelist() != 7) return;
            *(int *)((char *)o + 8) = 0x001c0800;
            *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (((struct Bit0 *)(w + 0x8e0))->b != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                *(int *)((char *)o + 8) = 0x001c0801;
                return;
            } else {
                *(int *)((char *)o + 8) = 0x001c0802;
                return;
            }
        case 2:
            *(int *)((char *)o + 8) = 0x001c0803;
            SysWork_MarkStoryDay();
            *(int *)(w + 0x900) &= ~0x1000000;
            SysWork_RemoveMapMark(7);
            return;
        }
        return;
    }
}
