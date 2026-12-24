extern char *GetSystemWork(void);
extern int SysWork_GetPartOfDay(void);
extern void SysWork_SetMusic(unsigned int value);
extern void SysWork_ClearMusic(void);
extern unsigned short SysWork_GetDay(void);
extern int SysWork_GetWeekday();
extern unsigned int Save_GetSchoolLevel(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void MapPlace_Open(int arg);
extern void MapPlace_Close(int arg);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
struct Bit0 { unsigned int b:1; };
struct Bit1 { unsigned int pad:1; unsigned int b:1; };
void func_02014c3c(int *o) {
    char *sw = GetSystemWork();
    if (((struct Bit0 *)(sw + 0x8d8))->b == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 0: break;
    case 1:
        if ((int)Save_GetSchoolLevel() < 9) return;
        if (SysWork_GetPartOfDay() != 2) return;
        if (StoryEvent_GetTrigger(o) != 4) return;
        if (SysWork_GetWeekday() == 6 || SysWork_GetWeekday() == 0 ||
            SysWork_GetWeekday() == 1 || SysWork_GetWeekday() == 2) {
            o[2] = 0xd0100;
            *(unsigned int *)(sw + 0x900) |= 0x1000000;
        }
        break;
    case 2:
        if (StoryEvent_GetTrigger(o) != 5) return;
        o[2] = 0xd0200;
        SysWork_MarkStoryDay();
        *(unsigned int *)(sw + 0x900) &= ~0x1000000;
        break;
    case 3:
        if (StoryEvent_GetTrigger(o) != 4) return;
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(sw + 0x8dc) + 1)) return;
        if (SysWork_GetPartOfDay() != 2) return;
        o[2] = 0xd0300;
        *(unsigned int *)(sw + 0x900) |= 0x1000000;
        SysWork_SetMusic(0x13);
        MapPlace_Open(0xc);
        break;
    case 4:
        if (SysWork_GetPlace() != 0x71) return;
        o[2] = 0xd0400;
        SysWork_ClearMusic();
        break;
    case 5:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(sw + 0x924) = 4;
        case 4:
            o[2] = 0xd0500;
            *(unsigned int *)(sw + 0x8e0) = (*(unsigned int *)(sw + 0x8e0) & ~1) | 1;
            break;
        case 3:
            if (((struct Bit0 *)(sw + 0x8e0))->b != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                o[2] = 0xd0501;
            } else {
                o[2] = 0xd0502;
                if (((struct Bit1 *)(sw + 0x8e0))->b == 0) {
                    *(int *)(sw + 0x920) = 5;
                    *(int *)(sw + 0x924) = 5;
                }
            }
            break;
        case 2:
            o[2] = 0xd0503;
            SysWork_MarkStoryDay();
            *(unsigned int *)(sw + 0x900) &= ~0x1000000;
            MapPlace_Close(0xc);
            break;
        }
        break;
    }
}
