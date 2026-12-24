extern char *GetSystemWork(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern unsigned short SysWork_GetDay(void);
extern int SysWork_IsMondayToThursday(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int value);
extern int SysWork_GetPlace(void);
extern void SysWork_OpenPlace(int id);
extern void Academy_ClosePlace(int unused0);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
extern unsigned Ov000_GetMenuChoice(void);
struct Bit0 { unsigned int b:1; };
struct Bit1 { unsigned int pad:1; unsigned int b:1; };
void func_02014e38(int *o) {
    char *sw = GetSystemWork();
    if (((struct Bit0 *)(sw + 0x8d8))->b == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 0: break;
    case 1:
        if (SysWork_IsMondayToThursday() == 0) return;
        if (SysWork_GetTimeSlot() == 5) o[2] = 0xe0100;
        break;
    case 2:
        o[2] = 0xe0200;
        SysWork_MarkStoryDay();
        break;
    case 3:
        switch (*(int *)(sw + 0x924)) {
        case 1: *(int *)(sw + 0x924) = 3;
        case 3:
            if (SysWork_IsWeekday() == 0) return;
            if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(sw + 0x8dc) + 1)) return;
            if (SysWork_GetTimeSlot() == 5) o[2] = 0xe0300;
            break;
        case 2: o[2] = 0xe0301; break;
        }
        break;
    case 4:
        o[2] = 0xe0400;
        SysWork_OpenPlace(0x7b);
        *(unsigned int *)(sw + 0x900) |= 0x1000000;
        break;
    case 5:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1: *(int *)(sw + 0x924) = 4;
        case 4:
            o[2] = 0xe0500;
            *(unsigned int *)(sw + 0x8e0) = (*(unsigned int *)(sw + 0x8e0) & ~1) | 1;
            break;
        case 3:
            if (((struct Bit0 *)(sw + 0x8e0))->b != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                o[2] = 0xe0504;
                if (((struct Bit1 *)(sw + 0x8e0))->b == 0) --*(int *)(sw + 0x924);
            } else {
                o[2] = 0xe0502;
            }
            break;
        case 2:
            o[2] = 0xe0503;
            if (((struct Bit1 *)(sw + 0x8e0))->b == 0) {
                *(int *)(sw + 0x91c) = 0xe;
                *(int *)(sw + 0x920) = 3;
                *(int *)(sw + 0x924) = 4;
                *(unsigned int *)(sw + 0x8e0) |= 4;
            }
            if (((struct Bit1 *)(sw + 0x8e0))->b == 0) SysWork_SetPlace(0);
            break;
        }
        break;
    case 6:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1: *(int *)(sw + 0x924) = 4;
        case 4:
            if (StoryEvent_GetTrigger(o) != 3) return;
            if (SysWork_GetPlace() != 0x7b) return;
            o[2] = 0xe0600;
            *(unsigned int *)(sw + 0x8e0) = (*(unsigned int *)(sw + 0x8e0) & ~1) | 1;
            break;
        case 3:
            if (Ov000_GetMenuChoice() == 2) {
                *(int *)(sw + 0x91c) = 0xe;
                *(int *)(sw + 0x920) = 6;
                *(int *)(sw + 0x924) = 4;
                *(unsigned int *)(sw + 0x8e0) |= 4;
                SysWork_SetPlace(0);
                *(unsigned int *)(sw + 0x8e0) |= 4;
            } else {
                if (((struct Bit0 *)(sw + 0x8e0))->b != 0) return;
                if (SysWork_GetDuelResult() == 0) o[2] = 0xe0601;
                else o[2] = 0xe0602;
            }
            break;
        case 2:
            o[2] = 0xe0603;
            SysWork_MarkStoryDay();
            Academy_ClosePlace(0x7b);
            *(unsigned int *)(sw + 0x900) &= ~0x1000000;
            break;
        }
        break;
    }
}
