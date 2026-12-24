extern char *GetSystemWork(void);
extern int SysWork_GetPartOfDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void SysWork_SetPlace(unsigned int value);
extern void SysWork_MarkStoryDay(void);
extern void Mail_SendSpecial(int a0);
struct Bit0 { unsigned int b:1; };
struct Bit1 { unsigned int pad:1; unsigned int b:1; };
void func_02014280(int *o) {
    char *sw = GetSystemWork();
    if (((struct Bit0 *)(sw + 0x8d8))->b == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 1:
        if (SysWork_GetPartOfDay() != 2) return;
        if (StoryEvent_GetTrigger(o) != 4) return;
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(sw + 0x8dc) + 1)) return;
        *(unsigned int *)(sw + 0x900) |= 0x1000000;
        o[2] = 0x60100;
        if (((struct Bit1 *)(sw + 0x8e0))->b != 0) return;
        Mail_SendSpecial(11);
        return;
    case 2:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(sw + 0x924) = 4;
        case 4:
            if (SysWork_GetPlace() != 0x6b) return;
            o[2] = 0x60200;
            *(unsigned int *)(sw + 0x8e0) = (*(unsigned int *)(sw + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (((struct Bit0 *)(sw + 0x8e0))->b != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                o[2] = 0x60204;
                if (((struct Bit1 *)(sw + 0x8e0))->b == 0) --*(int *)(sw + 0x924);
                SysWork_MarkStoryDay();
                *(unsigned int *)(sw + 0x900) &= ~0x1000000;
            } else {
                o[2] = 0x60202;
            }
            return;
        case 2:
            o[2] = 0x60203;
            if (((struct Bit1 *)(sw + 0x8e0))->b == 0) {
                *(int *)(sw + 0x920) = 2;
                *(int *)(sw + 0x924) = 5;
            }
            if (((struct Bit1 *)(sw + 0x8e0))->b != 0) return;
            SysWork_SetPlace(0);
            return;
        }
        break;
    case 3:
        if (StoryEvent_GetTrigger(o) == 4) o[2] = 0x60205;
        return;
    }
}

