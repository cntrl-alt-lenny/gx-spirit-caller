extern char *GetSystemWork(void);
extern void SysWork_SetMusic(unsigned int value);
extern void SysWork_ClearMusic(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void Academy_ClosePlace(int value);
extern void MapPlace_Open(int arg);
extern void MapPlace_Close(int a0);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);

struct Bit0 { unsigned int b : 1; };

void func_02016b60(void *o) {
    char *w = GetSystemWork();
    if (((struct Bit0 *)(w + 0x8d8))->b == 0) return;
    switch (*(int *)(w + 0x920)) {
    case 1:
        if (StoryEvent_GetTrigger(o) != 3) return;
        if (SysWork_GetPlace() != 0x7a) return;
        *(int *)((char *)o + 8) = 0x001e0100;
        Academy_ClosePlace(0x7a);
        return;
    case 2:
        if (StoryEvent_GetTrigger(o) == 4)
            *(int *)((char *)o + 8) = 0x001e0200;
        return;
    case 3:
        *(int *)((char *)o + 8) = 0x001e0300;
        *(int *)(w + 0x900) |= 0x1000000;
        SysWork_SetMusic(0x14);
        MapPlace_Open(0xc);
        return;
    case 4:
        switch (*(int *)(w + 0x924)) {
        case 1:
            *(int *)(w + 0x924) = 4;
        case 4:
            if (SysWork_GetPlace() != 0x71) return;
            *(int *)((char *)o + 8) = 0x001e0400;
            SysWork_ClearMusic();
            *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (((struct Bit0 *)(w + 0x8e0))->b != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                *(int *)((char *)o + 8) = 0x001e0401;
                return;
            } else {
                *(int *)((char *)o + 8) = 0x001e0402;
                return;
            }
            return;
        case 2:
            *(int *)((char *)o + 8) = 0x001e0403;
            *(int *)(w + 0x900) &= ~0x1000000;
            SysWork_MarkStoryDay();
            MapPlace_Close(0xc);
            return;
        }
        return;
    }
}

