extern char *GetSystemWork(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_GetTimeSlot(void);
extern void SysWork_OpenPlace(int a);
extern int SysWork_GetPlace(void);
extern void Academy_ClosePlace(int a);
extern void SysWork_MarkStoryDay(void);
extern int StoryEvent_GetTrigger(void *obj);

typedef struct {
    char pad_0[0x8d8];
    unsigned int f8d8 : 1;
    char pad_8dc[0x900 - 0x8dc];
    unsigned int f900;
    char pad_904[0x920 - 0x904];
    int f920;
} SysWork;

void func_02017dbc(void *self) {
    SysWork *sys = (SysWork *)GetSystemWork();

    if (sys->f8d8 == 0) return;

    switch (sys->f920) {
    case 1:
        if (SysWork_IsWeekday() == 0) return;
        if (SysWork_GetTimeSlot() != 5) return;
        *(int *)((char *)self + 0x8) = 0x00280100;
        SysWork_OpenPlace(0x7b);
        sys->f900 |= 0x1000000;
        break;
    case 2:
        if (StoryEvent_GetTrigger(self) != 3) return;
        if (SysWork_GetPlace() != 0x7b) return;
        *(int *)((char *)self + 0x8) = 0x00280200;
        Academy_ClosePlace(0x7b);
        SysWork_MarkStoryDay();
        sys->f900 &= ~0x1000000;
        break;
    }
}
