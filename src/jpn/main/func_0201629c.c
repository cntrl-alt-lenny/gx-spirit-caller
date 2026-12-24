extern char *GetSystemWork(void);
extern int SysWork_GetPartOfDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
struct Bit0 { unsigned int b : 1; };
void func_0201629c(void *o) {
    char *w = GetSystemWork();
    if (((struct Bit0 *)(w + 0x8d8))->b == 0) return;
    switch (*(int *)(w + 0x920)) {
    case 1:
        switch (*(int *)(w + 0x924)) {
        case 1:
            *(int *)(w + 0x924) = 4;
        case 4:
            if (SysWork_GetDuelist() != 1) break;
            if (SysWork_GetPartOfDay() != 2) break;
            *(int *)((char *)o + 8) = 0x00190100;
            *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
            *(int *)(GetSystemWork() + 0x8f8) |= 0x1000;
            break;
        case 3:
            if (((struct Bit0 *)(w + 0x8e0))->b != 0) break;
            if (SysWork_GetDuelResult() == 0) {
                *(int *)((char *)o + 8) = 0x00190101;
                break;
            } else {
                *(int *)((char *)o + 8) = 0x00190102;
                break;
            }
        case 2:
            *(int *)((char *)o + 8) = 0x00190103;
            *(int *)(GetSystemWork() + 0x8f8) &= ~0x1000;
            break;
        }
        break;
    case 2:
        if (StoryEvent_GetTrigger(o) != 4) return;
        *(int *)((char *)o + 8) = 0x00190200;
        *(int *)(w + 0x900) &= ~0x1000000;
        SysWork_MarkStoryDay();
        return;
    }
}






