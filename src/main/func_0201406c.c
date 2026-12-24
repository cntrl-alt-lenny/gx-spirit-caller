extern char *GetSystemWork(void);
extern int SysWork_GetPartOfDay(void);
extern void SysWork_SetMusic(unsigned int value);
extern void SysWork_ClearMusic(void);
extern unsigned short SysWork_GetDay(void);
extern int Duelist_GetRecord(int a0, int a1);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int value);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int n);
extern void SysWork_RemoveMapMark(int n);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
struct Bit0 { unsigned int b:1; };
struct Bit1 { unsigned int pad:1; unsigned int b:1; };
void func_0201406c(int *o) {
    char *sw = GetSystemWork();
    if (((struct Bit0 *)(sw + 0x8d8))->b == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 1:
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(sw + 0x8dc) + 3)) return;
        if (Duelist_GetRecord(0x42, 0) < 2) return;
        if (Duelist_GetRecord(0x41, 0) < 2) return;
        if (StoryEvent_GetTrigger(o) != 4) return;
        if (SysWork_GetPartOfDay() != 2) return;
        SysWork_AddMapMark(1);
        o[2] = 0x50100;
        *(unsigned int *)(sw + 0x900) |= 0x1000000;
        SysWork_SetMusic(19);
        return;
    case 2:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(sw + 0x924) = 4;
        case 4:
            if (SysWork_GetPlace() != 0x65) return;
            if (SysWork_GetDuelist() != 1) return;
            o[2] = 0x50200;
            SysWork_ClearMusic();
            *(unsigned int *)(sw + 0x8e0) = (*(unsigned int *)(sw + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (((struct Bit0 *)(sw + 0x8e0))->b != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                o[2] = 0x50204;
                if (((struct Bit1 *)(sw + 0x8e0))->b == 0) --*(int *)(sw + 0x924);
                SysWork_MarkStoryDay();
                *(unsigned int *)(sw + 0x900) &= ~0x1000000;
                SysWork_RemoveMapMark(1);
            } else {
                o[2] = 0x50202;
            }
            return;
        case 2:
            o[2] = 0x50203;
            if (((struct Bit1 *)(sw + 0x8e0))->b == 0) {
                *(int *)(sw + 0x920) = 2;
                *(int *)(sw + 0x924) = 5;
            }
            if (((struct Bit1 *)(sw + 0x8e0))->b == 0) SysWork_SetPlace(0);
            SysWork_SetMusic(19);
            return;
        }
        break;
    case 3:
        o[2] = 0x50300;
        return;
    case 4:
        if (Duelist_GetRecord(8, 0) < 2) return;
        if (Duelist_GetRecord(9, 0) < 2) return;
        if (StoryEvent_GetTrigger(o) != 4) return;
        o[2] = 0x50400;
        SysWork_MarkStoryDay();
        return;
    }
}
