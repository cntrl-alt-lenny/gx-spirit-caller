extern char *GetSystemWork(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_GetPartOfDay(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void SysWork_OpenPlace(int id);
extern void SysWork_MarkStoryDay(void);

struct Bit0 { unsigned int b : 1; };

void func_020169d0(void *o) {
    char *w = GetSystemWork();
    if (((struct Bit0 *)(w + 0x8d8))->b == 0) return;
    switch (*(int *)(w + 0x920)) {
    case 1:
        if (SysWork_IsWeekday() == 0) return;
        if (SysWork_GetTimeSlot() != 5) return;
        if ((unsigned int)SysWork_GetDay() >= (unsigned int)(*(int *)(w + 0x8dc) + 1))
            *(int *)((char *)o + 8) = 0x001d0100;
        return;
    case 2:
        if (SysWork_GetPlace() != 0x6a) return;
        if (SysWork_GetPartOfDay() != 2) return;
        *(int *)((char *)o + 8) = 0x001d0200;
        *(int *)(w + 0x900) |= 0x1000000;
        return;
    case 3:
        *(int *)((char *)o + 8) = 0x001d0300;
        return;
    case 4:
        *(int *)((char *)o + 8) = 0x001d0400;
        return;
    case 5:
        switch (*(int *)(w + 0x924)) {
        case 1:
            *(int *)(w + 0x924) = 4;
        case 4:
            *(int *)((char *)o + 8) = 0x001d0500;
            *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (((struct Bit0 *)(w + 0x8e0))->b != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                *(int *)((char *)o + 8) = 0x001d0501;
                return;
            } else {
                *(int *)((char *)o + 8) = 0x001d0502;
                return;
            }
            return;
        case 2:
            *(int *)((char *)o + 8) = 0x001d0503;
            *(int *)(w + 0x900) &= ~0x1000000;
            SysWork_MarkStoryDay();
            return;
        }
        break;
    case 6:
        *(int *)((char *)o + 8) = 0x001d0600;
        SysWork_OpenPlace(0x7a);
        return;
    }
}






