extern char *GetSystemWork(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int Save_GetSchoolLevel(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int value);
extern int SysWork_GetPlace(void);
extern void SysWork_OpenPlace(int id);
extern void Academy_ClosePlace(int unused0);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
extern unsigned Ov000_GetMenuChoice(void);
struct Bits { unsigned int b0:1; unsigned int b1:1; };
void func_02015adc(int *o) {
    char *sw = GetSystemWork();
    int x;
    if (((struct Bits *)(sw + 0x8d8))->b0 == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 1:
        if (SysWork_IsWeekday() == 0) return;
        if (SysWork_GetTimeSlot() != 5) return;
        if ((int)Save_GetSchoolLevel() < 13) return;
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(sw + 0x8dc) + 1)) return;
        o[2] = 0x00150100;
        x = *(int *)(sw + 0x900);
        x |= 0x1000000;
        *(int *)(sw + 0x900) = x;
        SysWork_OpenPlace(0x7b);
        break;
    case 2:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(sw + 0x924) = 5;
        case 5:
            if (StoryEvent_GetTrigger(o) != 3) return;
            if (SysWork_GetPlace() != 0x7b) return;
            o[2] = 0x00150200;
            x = *(int *)(sw + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)(sw + 0x8e0) = x;
            break;
        case 4:
            if (((struct Bits *)(sw + 0x8e0))->b0 != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                o[2] = 0x00150201;
                if (((struct Bits *)(sw + 0x8e0))->b1 == 0)
                    *(int *)(sw + 0x924) -= 1;
            } else {
                o[2] = 0x00150202;
            }
            break;
        case 3:
            o[2] = 0x00150203;
            if (((struct Bits *)(sw + 0x8e0))->b1 == 0) {
                *(int *)(sw + 0x920) = 2;
                *(int *)(sw + 0x924) = 6;
            }
            break;
        case 2:
            o[2] = 0x00150204;
            SysWork_MarkStoryDay();
            SysWork_SetPlace(0);
            break;
        }
        break;
    case 3:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(sw + 0x924) = 4;
        case 4:
            if (StoryEvent_GetTrigger(o) != 3) return;
            if (SysWork_GetPlace() != 0x7b) return;
            o[2] = 0x00150300;
            x = *(int *)(sw + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)(sw + 0x8e0) = x;
            break;
        case 3:
            if (Ov000_GetMenuChoice() == 2) {
                *(int *)(sw + 0x91c) = 0x15;
                *(int *)(sw + 0x920) = 3;
                *(int *)(sw + 0x924) = 1;
                *(int *)(sw + 0x8e0) |= 4;
                SysWork_SetPlace(0);
                return;
            }
            if (((struct Bits *)(sw + 0x8e0))->b0 != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                o[2] = 0x00150304;
                *(int *)(sw + 0x900) &= ~0x1000000;
                SysWork_MarkStoryDay();
                Academy_ClosePlace(0x7b);
                if (((struct Bits *)(sw + 0x8e0))->b1 == 0)
                    *(int *)(sw + 0x924) -= 1;
            } else {
                o[2] = 0x00150302;
            }
            break;
        case 2:
            o[2] = 0x00150303;
            if (((struct Bits *)(sw + 0x8e0))->b1 == 0) {
                *(int *)(sw + 0x920) = 3;
                *(int *)(sw + 0x924) = 5;
            }
            break;
        }
        break;
    }
}
