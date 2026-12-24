extern char *GetSystemWork(void);
extern unsigned short SysWork_GetDay(void);
extern int SysWork_GetWeekday(void);
/* The original caller consumes the result preserved by this forwarder. */
extern int SysWork_IsWeekday(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int value);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_RemoveMapMark(int n);
extern void SysWork_MarkStoryDay(void);
struct Bits { unsigned int b0:1; unsigned int b1:1; };
void func_020152ec(int *o) {
    char *sw = GetSystemWork();
    int x;
    if (((struct Bits *)(sw + 0x8d8))->b0 == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 1:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(sw + 0x924) = 4;
        case 4:
            if (SysWork_GetPlace() != 0x65) return;
            if (SysWork_GetDuelist() != 1) return;
            o[2] = 0x00100100;
            x = *(int *)(sw + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)(sw + 0x8e0) = x;
            break;
        case 3:
            if (((struct Bits *)(sw + 0x8e0))->b0 != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                o[2] = 0x00100104;
                if (((struct Bits *)(sw + 0x8e0))->b1 == 0)
                    *(int *)(sw + 0x924) -= 1;
                SysWork_MarkStoryDay();
                SysWork_RemoveMapMark(1);
            } else {
                o[2] = 0x00100102;
            }
            break;
        case 2:
            o[2] = 0x00100103;
            if (((struct Bits *)(sw + 0x8e0))->b1 == 0) {
                *(int *)(sw + 0x920) = 1;
                *(int *)(sw + 0x924) = 5;
            }
            if (((struct Bits *)(sw + 0x8e0))->b1 != 0) return;
            SysWork_SetPlace(0);
            break;
        }
        break;
    case 2:
        if (SysWork_GetDuelist() != 4) return;
        if (SysWork_GetPlace() != 0x6a) return;
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(sw + 0x8dc) + 1)) return;
        if (SysWork_GetWeekday() == 4) return;
        if (SysWork_GetWeekday() == 5) return;
        if (SysWork_IsWeekday() == 0) return;
        o[2] = 0x00100200;
        SysWork_MarkStoryDay();
        break;
    }
}
