extern char *GetSystemWork(void);
extern int SysWork_GetTime(void);
extern int StoryEvent_GetTrigger(char *a);

int StoryEvent_CheckGoHome(char *a) {
    char *r5 = GetSystemWork();
    int r;
    if (*(int *)(a + 8) == 0 && *(int *)(r5 + 0x918) == 0 &&
        SysWork_GetTime() == 0xff &&
        ((unsigned int)((unsigned int)*(int *)(r5 + 0x900) << 7) >> 0x1f) == 0) {
        r = StoryEvent_GetTrigger(a);
        if (r == 2 || r == 5 || r == 7) {
            *(int *)(a + 0x10) |= 0x2000;
            return 1;
        }
    }
    return 0;
}
