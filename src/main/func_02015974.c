extern char *GetSystemWork(void);
extern int SysWork_GetPartOfDay(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int value);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int n);
extern void SysWork_RemoveMapMark(int n);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);

struct Bits { unsigned int b0:1; unsigned int b1:1; };

void func_02015974(int *o) {
    char *sw = GetSystemWork();
    int x;
    if (((struct Bits *)(sw + 0x8d8))->b0 == 0) return;
    if (*(int *)(sw + 0x920) != 1) return;
    switch (*(int *)(sw + 0x924)) {
    case 0: break;
    case 1:
        *(int *)(sw + 0x924) = 5;
    case 5:
        if (StoryEvent_GetTrigger(o) != 4) return;
        if (SysWork_GetPartOfDay() != 2) return;
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(sw + 0x8dc) + 2)) return;
        o[2] = 0x00140100;
        SysWork_AddMapMark(5);
        x = *(int *)(sw + 0x900);
        x |= 0x1000000;
        *(int *)(sw + 0x900) = x;
        break;
    case 4:
        if (SysWork_GetPlace() != 0x65) return;
        if (SysWork_GetDuelist() != 5) return;
        o[2] = 0x00140101;
        x = *(int *)(sw + 0x8e0);
        x = (x & ~1) | 1;
        *(int *)(sw + 0x8e0) = x;
        break;
    case 3:
        if (((struct Bits *)(sw + 0x8e0))->b0 != 0) return;
        if (SysWork_GetDuelResult() == 0) {
            o[2] = 0x00140104;
            if (((struct Bits *)(sw + 0x8e0))->b1 == 0) {
                *(int *)(sw + 0x924) = *(int *)(sw + 0x924) - 1;
            }
            SysWork_MarkStoryDay();
            SysWork_RemoveMapMark(5);
            x = *(int *)(sw + 0x900);
            x &= ~0x1000000;
            *(int *)(sw + 0x900) = x;
        } else {
            o[2] = 0x00140102;
        }
        break;
    case 2:
        o[2] = 0x00140103;
        if (((struct Bits *)(sw + 0x8e0))->b1 == 0) {
            *(int *)(sw + 0x920) = 1;
            *(int *)(sw + 0x924) = 5;
        }
        if (((struct Bits *)(sw + 0x8e0))->b1 != 0) return;
        SysWork_SetPlace(0);
        break;
    }
}
