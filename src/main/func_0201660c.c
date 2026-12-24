extern char *GetSystemWork(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void SysWork_OpenPlace(int id);
extern void Academy_ClosePlace(int id);
extern void MapPlace_Open(int arg);
extern void MapPlace_Close(int a0);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
struct Bit0 { unsigned int b : 1; };
void func_0201660c(void *o) {
    char *w = GetSystemWork();
    if (((struct Bit0 *)(w + 0x8d8))->b == 0) return;
    switch (*(int *)(w + 0x920)) {
    case 1:
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(w + 0x8dc) + 1)) return;
        if (SysWork_IsWeekday() == 0) return;
        if (SysWork_GetTimeSlot() != 5) return;
        *(int *)((char *)o + 8) = 0x001b0100;
        SysWork_OpenPlace(0x78);
        *(int *)(w + 0x900) |= 0x1000000;
        return;
    case 2:
        if (StoryEvent_GetTrigger(o) != 3) return;
        if (SysWork_GetPlace() != 0x78) return;
        *(int *)((char *)o + 8) = 0x001b0200;
        Academy_ClosePlace(0x78);
        MapPlace_Open(0xa);
        return;
    case 3:
        if (SysWork_GetPlace() != 0x6f) return;
        *(int *)((char *)o + 8) = 0x001b0300;
        SysWork_MarkStoryDay();
        *(int *)(w + 0x900) &= ~0x1000000;
        return;
    case 4:
        switch (*(int *)(w + 0x924)) {
        case 1:
            *(int *)(w + 0x924) = 4;
        case 4:
            if (SysWork_GetPlace() != 0x6f) return;
            if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(w + 0x8dc) + 1)) return;
            *(int *)((char *)o + 8) = 0x001b0400;
            *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (((struct Bit0 *)(w + 0x8e0))->b != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                *(int *)((char *)o + 8) = 0x001b0401;
                return;
            } else {
                *(int *)((char *)o + 8) = 0x001b0402;
                return;
            }
            return;
        case 2:
            *(int *)((char *)o + 8) = 0x001b0403;
            MapPlace_Close(0xa);
            return;
        }
        return;
    }
}

