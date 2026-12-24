extern char *GetSystemWork(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_IsMondayToThursday(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int value);
extern int SysWork_GetPlace(void);
extern void SysWork_OpenPlace(int id);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
struct Bit0 { unsigned int b:1; };
struct Bit1 { unsigned int pad:1; unsigned int b:1; };
void func_020145fc(int *o) {
    char *sw = GetSystemWork();
    if (((struct Bit0 *)(sw + 0x8d8))->b == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 1:
        if (SysWork_IsMondayToThursday() == 0) return;
        if (SysWork_GetTimeSlot() != 5) return;
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(sw + 0x8dc) + 1)) return;
        o[2] = 0x80100;
        SysWork_MarkStoryDay();
        return;
    case 2:
        if (SysWork_IsWeekday() == 0) return;
        if (SysWork_GetTimeSlot() != 5) return;
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(sw + 0x8dc) + 1)) return;
        o[2] = 0x80200;
        SysWork_OpenPlace(0x7b);
        *(unsigned int *)(sw + 0x900) |= 0x1000000;
        return;
    case 3:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(sw + 0x924) = 4;
        case 4:
            if (StoryEvent_GetTrigger(o) != 3) return;
            if (SysWork_GetPlace() != 0x7b) return;
            o[2] = 0x80300;
            *(unsigned int *)(sw + 0x8e0) = (*(unsigned int *)(sw + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (((struct Bit0 *)(sw + 0x8e0))->b != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                o[2] = 0x80304;
                if (((struct Bit1 *)(sw + 0x8e0))->b == 0) --*(int *)(sw + 0x924);
                SysWork_MarkStoryDay();
                *(unsigned int *)(sw + 0x900) &= ~0x1000000;
            } else {
                o[2] = 0x80302;
            }
            return;
        case 2:
            o[2] = 0x80303;
            if (((struct Bit1 *)(sw + 0x8e0))->b == 0) {
                *(int *)(sw + 0x920) = 3;
                *(int *)(sw + 0x924) = 5;
            }
            if (((struct Bit1 *)(sw + 0x8e0))->b != 0) return;
            SysWork_SetPlace(0);
            return;
        }
        break;
    }
}
