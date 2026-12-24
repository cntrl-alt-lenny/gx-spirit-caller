extern char *GetSystemWork(void);
extern int SysWork_GetTimeSlot(void);
extern void SysWork_SetMusic(unsigned int value);
extern void SysWork_ClearMusic(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
struct Bit0 { unsigned int b:1; };
struct Bit1 { unsigned int pad:1; unsigned int b:1; };
void func_02014920(int *o) {
    char *sw = GetSystemWork();
    if (((struct Bit0 *)(sw + 0x8d8))->b == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 0: break;
    case 1:
        if (SysWork_GetTimeSlot() != 0) return;
        if (StoryEvent_GetTrigger(o) == 4) o[2] = 0xa0100;
        break;
    case 2:
        if (StoryEvent_GetTrigger(o) == 5) o[2] = 0xa0200;
        break;
    case 3:
        if (SysWork_GetPlace() == 0x67) o[2] = 0xa0300;
        break;
    case 4:
        o[2] = 0xa0400;
        SysWork_SetMusic(0x13);
        break;
    case 5:
        o[2] = 0xa0500;
        *(unsigned int *)(sw + 0x900) |= 0x1000000;
        break;
    case 6:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(sw + 0x924) = 5;
        case 5:
            if (SysWork_GetDuelist() != 0x2d) return;
            o[2] = 0xa0600;
            SysWork_ClearMusic();
            *(unsigned int *)(sw + 0x8e0) = (*(unsigned int *)(sw + 0x8e0) & ~1) | 1;
            break;
        case 4:
            if (((struct Bit0 *)(sw + 0x8e0))->b != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                o[2] = 0xa0601;
                if (((struct Bit1 *)(sw + 0x8e0))->b == 0) --*(int *)(sw + 0x924);
            } else {
                o[2] = 0xa0602;
            }
            break;
        case 3:
            if (StoryEvent_GetTrigger(o) != 4) return;
            o[2] = 0xa0603;
            if (((struct Bit1 *)(sw + 0x8e0))->b == 0) {
                *(int *)(sw + 0x920) = 5;
                *(int *)(sw + 0x924) = 1;
            }
            break;
        case 2:
            o[2] = 0xa0604;
            *(unsigned int *)(sw + 0x900) &= ~0x1000000;
            break;
        }
        break;
    case 7:
        o[2] = 0xa0700;
        SysWork_MarkStoryDay();
        break;
    }
}
