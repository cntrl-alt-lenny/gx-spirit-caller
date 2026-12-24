extern char *GetSystemWork(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int n);
extern void SysWork_RemoveMapMark(int n);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
struct Bits { unsigned int b0:1; unsigned int b1:1; };
void func_0201515c(int *o) {
    char *sw = GetSystemWork();
    int x;
    if (((struct Bits *)(sw + 0x8d8))->b0 == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 1:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1:
            if ((unsigned int)SysWork_GetDay() >= (unsigned int)(*(int *)(sw + 0x8dc) + 3)) SysWork_AddMapMark(2);
        case 4:
            if (SysWork_GetPlace() != 0x65) return;
            if (SysWork_GetDuelist() != 2) return;
            SysWork_RemoveMapMark(2);
            o[2] = 0xf0100;
            if (((struct Bits *)(sw + 0x8e0))->b1 == 0) {
                *(int *)(sw + 0x920) = 1;
                *(int *)(sw + 0x924) = 4;
            }
            x = *(int *)(sw + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)(sw + 0x8e0) = x;
            break;
        case 3:
            if (((struct Bits *)(sw + 0x8e0))->b0 != 0) return;
            if (SysWork_GetDuelResult() == 0) o[2] = 0xf0101;
            else o[2] = 0xf0102;
            break;
        case 2:
            o[2] = 0xf0103;
            SysWork_MarkStoryDay();
            break;
        }
        break;
    case 2:
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(sw + 0x8dc) + 3)) return;
        if (StoryEvent_GetTrigger(o) != 4) return;
        o[2] = 0xf0200;
        SysWork_AddMapMark(1);
        break;
    }
}
