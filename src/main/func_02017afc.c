extern char *GetSystemWork(void);
extern int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern int StoryEvent_GetTrigger(void *o);
extern void SysWork_AddMapMark(int v);
extern void SysWork_MarkStoryDay(void);

struct Bit0 { unsigned int b : 1; };

void func_02017afc(void *o) {
    char *w = GetSystemWork();

    if (((struct Bit0 *)(w + 0x8d8))->b == 0) {
        return;
    }
    if (*(int *)(w + 0x920) != 1) {
        return;
    }

    switch (*(int *)(w + 0x924)) {
    case 1:
        *(int *)(w + 0x924) = 4;
        /* fallthrough */
    case 4:
        if (StoryEvent_GetTrigger(o) != 5) {
            return;
        }
        if (SysWork_GetPlace() != 0x68) {
            return;
        }
        *(int *)((char *)o + 8) = 0x00250100;
        *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
        return;
    case 3:
        if (((struct Bit0 *)(w + 0x8e0))->b != 0) {
            return;
        }
        if (SysWork_GetDuelResult() != 0) {
            goto L_b;
        }
        *(int *)((char *)o + 8) = 0x00250101;
        return;
L_b:
        *(int *)((char *)o + 8) = 0x00250102;
        return;
    case 2:
        *(int *)((char *)o + 8) = 0x00250103;
        SysWork_MarkStoryDay();
        SysWork_AddMapMark(7);
        return;
    }
}
