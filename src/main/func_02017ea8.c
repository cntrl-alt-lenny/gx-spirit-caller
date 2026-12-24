extern char *GetSystemWork(void);
extern void Mail_SendSpecial(int a0);
extern int SysWork_GetPartOfDay(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern void SysWork_SetMusic(unsigned int value);
extern void SysWork_ClearMusic(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern int func_0201a3ec(void);
extern void SysWork_AddMapMark(int n);
extern void SysWork_RemoveMapMark(int n);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
struct Bit0 { unsigned int b : 1; };
struct Bits { unsigned int b0 : 1; unsigned int b1 : 1; };
void func_02017ea8(void *o) {
    char *w = GetSystemWork();
    if (((struct Bit0 *)(w + 0x8d8))->b == 0) return;
    switch (*(int *)(w + 0x920)) {
    case 1:
        if (func_0201a3ec() == 0) return;
        if (SysWork_GetDay() < *(unsigned int *)(w + 0x8dc) + 1) return;
        if (SysWork_GetTimeSlot() != 0) return;
        *(int *)((char *)o + 8) = 0x00290100;
        if (((struct Bits *)(w + 0x8e0))->b1 != 0) return;
        Mail_SendSpecial(6);
        break;
    case 2:
        if (StoryEvent_GetTrigger(o) != 5) return;
        *(int *)((char *)o + 8) = 0x00290200;
        SysWork_MarkStoryDay();
        break;
    case 3:
        if (SysWork_IsWeekday() == 0) return;
        if (SysWork_GetTimeSlot() != 5) return;
        if (SysWork_GetDay() < *(unsigned int *)(w + 0x8dc) + 1) return;
        *(int *)((char *)o + 8) = 0x00290300;
        *(int *)(w + 0x900) |= 0x1000000;
        break;
    case 4:
        if (StoryEvent_GetTrigger(o) != 4) return;
        *(int *)((char *)o + 8) = 0x00290400;
        SysWork_AddMapMark(3);
        SysWork_SetMusic(0x14);
        break;
    case 5:
        if (SysWork_GetPlace() != 0x65) return;
        if (SysWork_GetDuelist() != 3) return;
        *(int *)((char *)o + 8) = 0x00290500;
        SysWork_RemoveMapMark(3);
        SysWork_AddMapMark(2);
        SysWork_ClearMusic();
        break;
    case 6:
        if (SysWork_GetPlace() != 0x65) return;
        if (SysWork_GetDuelist() != 2) return;
        if (SysWork_GetPartOfDay() != 2) return;
        *(int *)((char *)o + 8) = 0x00290600;
        SysWork_RemoveMapMark(2);
        break;
    case 7:
        switch (*(int *)(w + 0x924)) {
        case 1:
            *(int *)(w + 0x924) = 4;
        case 4:
            if (SysWork_GetPartOfDay() == 2) {
                char *s;
                SysWork_AddMapMark(6);
                s = GetSystemWork();
                *(int *)(s + 0x8f8) |= 0x1000;
            }
            if (SysWork_GetPartOfDay() != 2) return;
            if (SysWork_GetPlace() != 0x65) return;
            if (SysWork_GetDuelist() != 6) return;
            *(int *)((char *)o + 8) = 0x00290700;
            ((struct Bits *)(w + 0x8e0))->b0 = 1;
            *(int *)(w + 0x900) |= 0x1000000;
            break;
        case 3:
            if (((struct Bits *)(w + 0x8e0))->b0 != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                *(int *)((char *)o + 8) = 0x00290701;
            } else {
                *(int *)((char *)o + 8) = 0x00290702;
            }
            break;
        case 2:
            {
                char *s;
                *(int *)((char *)o + 8) = 0x00290703;
                SysWork_MarkStoryDay();
                SysWork_RemoveMapMark(6);
                s = GetSystemWork();
                *(int *)(s + 0x8f8) &= ~0x1000;
                *(int *)(w + 0x900) &= ~0x1000000;
            }
            break;
        }
        break;
    }
}
