extern char *GetSystemWork(void);
extern int SysWork_GetPartOfDay(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern void SysWork_SetMusic(unsigned int value);
extern void SysWork_ClearMusic(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void MapPlace_Open(int arg);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
struct Bits { unsigned int b0:1; };
void func_02015460(int *o) {
    char *sw = GetSystemWork();
    int x;
    if (((struct Bits *)(sw + 0x8d8))->b0 == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 0: break;
    case 1:
        if (SysWork_IsWeekday() == 0) return;
        if (SysWork_GetTimeSlot() != 5) return;
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(sw + 0x8dc) + 1)) return;
        o[2] = 0x00110100;
        *(int *)(sw + 0x900) |= 0x1000000;
        break;
    case 2:
        if (SysWork_GetPartOfDay() != 2) return;
        if (StoryEvent_GetTrigger(o) != 4) return;
        o[2] = 0x00110200;
        MapPlace_Open(4);
        SysWork_SetMusic(0x13);
        break;
    case 3:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(sw + 0x924) = 4;
        case 4:
            if (SysWork_GetPlace() != 0x69) return;
            o[2] = 0x00110300;
            SysWork_ClearMusic();
            x = *(int *)(sw + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)(sw + 0x8e0) = x;
            break;
        case 3:
            if (((struct Bits *)(sw + 0x8e0))->b0 != 0) return;
            if (SysWork_GetDuelResult() == 0) o[2] = 0x00110301;
            else o[2] = 0x00110302;
            break;
        case 2:
            o[2] = 0x00110303;
            SysWork_MarkStoryDay();
            *(int *)(sw + 0x900) &= ~0x1000000;
            break;
        }
        break;
    case 4:
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(sw + 0x8dc) + 1)) return;
        if (SysWork_GetTimeSlot() == 5) o[2] = 0x00110400;
        break;
    }
}
