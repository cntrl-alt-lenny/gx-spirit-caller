extern char *GetSystemWork(void);
extern int SysWork_GetPartOfDay(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_IsMondayToThursday(void);
extern void SysWork_SetMusic(unsigned int value);
extern void SysWork_ClearMusic(void);
extern int Duelist_GetRecord(int a0, int a1);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
struct Bit0 { unsigned int b:1; };
void func_02013e4c(int *o) {
    char *sw = GetSystemWork();
    if (((struct Bit0 *)(sw + 0x8d8))->b == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 1:
        if (Duelist_GetRecord(13, 0) <= 0) return;
        if (Duelist_GetRecord(14, 0) <= 0) return;
        if (SysWork_IsMondayToThursday() == 0) return;
        if (SysWork_GetTimeSlot() == 5) o[2] = 0x40100;
        return;
    case 2: o[2] = 0x40200; return;
    case 3: o[2] = 0x40300; return;
    case 4: o[2] = 0x40400; return;
    case 5:
        if (StoryEvent_GetTrigger(o) != 4) return;
        if (SysWork_GetPartOfDay() != 2) return;
        *(unsigned int *)(sw + 0x900) |= 0x1000000;
        o[2] = 0x40500;
        SysWork_SetMusic(19);
        return;
    case 6:
        if (SysWork_GetDuelist() == 0x42) o[2] = 0x40600;
        return;
    case 7:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(sw + 0x924) = 4;
        case 4:
            if (SysWork_GetDuelist() != 0x40) return;
            o[2] = 0x40700;
            SysWork_ClearMusic();
            *(unsigned int *)(sw + 0x8e0) = (*(unsigned int *)(sw + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (((struct Bit0 *)(sw + 0x8e0))->b != 0) return;
            if (SysWork_GetDuelResult() == 0) { o[2] = 0x40701; return; }
            else { o[2] = 0x40702; return; }
            return;
        case 2:
            o[2] = 0x40703;
            *(unsigned int *)(sw + 0x900) &= ~0x1000000;
            return;
        }
        break;
    case 8:
        if (StoryEvent_GetTrigger(o) == 4) o[2] = 0x40800;
        return;
    case 9:
        if (SysWork_IsWeekday() == 0) return;
        if (SysWork_GetTimeSlot() != 5) return;
        o[2] = 0x40900;
        SysWork_MarkStoryDay();
        return;
    }
}



