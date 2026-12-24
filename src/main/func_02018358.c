extern char *GetSystemWork(void);
/* These forwarders preserve the return value consumed by this caller. */
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int value);
extern int SysWork_GetPlace(void);
extern void SysWork_OpenPlace(int id);
extern void Academy_ClosePlace(int unused0);
extern void MapPlace_Open(int arg);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
extern unsigned Ov000_GetMenuChoice(void);
struct Bits { unsigned int b0:1; unsigned int b1:1; };
void func_02018358(int *o) {
    char *w = GetSystemWork();
    int x;
    if (((struct Bits *)(w + 0x8d8))->b0 == 0) return;
    switch (*(int *)(w + 0x920)) {
    case 1:
        switch (*(int *)(w + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(w + 0x924) = 5;
        case 5:
            if (SysWork_IsWeekday() == 0) return;
            if (SysWork_GetDay() < *(unsigned int *)(w + 0x8dc) + 1) return;
            if (SysWork_GetTimeSlot() != 5) return;
            o[2] = 0x002c0100;
            SysWork_OpenPlace(0x7b);
            *(int *)(w + 0x900) |= 0x1000000;
            break;
        case 4:
            if (StoryEvent_GetTrigger(o) != 3) return;
            if (SysWork_GetPlace() != 0x7b) return;
            o[2] = 0x002c0101;
            x = *(int *)(w + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)(w + 0x8e0) = x;
            break;
        case 3:
            if (((struct Bits *)(w + 0x8e0))->b0 != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                o[2] = 0x002c0105;
                if (((struct Bits *)(w + 0x8e0))->b1 == 0) --*(int *)(w + 0x924);
                SysWork_MarkStoryDay();
            } else {
                o[2] = 0x002c0103;
            }
            break;
        case 2:
            o[2] = 0x002c0104;
            if (((struct Bits *)(w + 0x8e0))->b1 == 0) {
                *(int *)(w + 0x920) = 1;
                *(int *)(w + 0x924) = 5;
            }
            if (((struct Bits *)(w + 0x8e0))->b1 == 0) SysWork_SetPlace(0);
            break;
        }
        break;
    case 2:
        if (StoryEvent_GetTrigger(o) != 3) return;
        if (SysWork_GetPlace() != 0x7b) return;
        o[2] = 0x002c0200;
        if (((struct Bits *)(w + 0x8e0))->b1 == 0) SysWork_SetPlace(0);
        break;
    case 3:
        switch (*(int *)(w + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(w + 0x924) = 4;
        case 4:
            if (StoryEvent_GetTrigger(o) != 3) return;
            if (SysWork_GetPlace() != 0x7b) return;
            o[2] = 0x002c0300;
            x = *(int *)(w + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)(w + 0x8e0) = x;
            break;
        case 3:
            if (Ov000_GetMenuChoice() == 2) {
                *(int *)(w + 0x91c) = 0x2c;
                *(int *)(w + 0x920) = 3;
                *(int *)(w + 0x924) = 1;
                *(int *)(w + 0x8e0) |= 4;
                SysWork_SetPlace(0);
                return;
            }
            if (((struct Bits *)(w + 0x8e0))->b0 != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                o[2] = 0x002c0304;
                if (((struct Bits *)(w + 0x8e0))->b1 == 0) --*(int *)(w + 0x924);
                SysWork_MarkStoryDay();
                *(int *)(w + 0x900) &= ~0x1000000;
                Academy_ClosePlace(0x7b);
                MapPlace_Open(8);
                MapPlace_Open(12);
                MapPlace_Open(10);
                MapPlace_Open(11);
            } else {
                o[2] = 0x002c0302;
            }
            break;
        case 2:
            o[2] = 0x002c0303;
            if (((struct Bits *)(w + 0x8e0))->b1 == 0) {
                *(int *)(w + 0x920) = 3;
                *(int *)(w + 0x924) = 5;
            }
            if (((struct Bits *)(w + 0x8e0))->b1 == 0) SysWork_SetPlace(0);
            break;
        }
        break;
    }
}
