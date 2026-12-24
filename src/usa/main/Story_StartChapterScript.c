extern char *GetSystemWork(void);
extern void *Ov000_LoadChapterScript(int value);
extern void Story_Advance(unsigned int n);

void Story_StartChapterScript(void) {
    char *state = GetSystemWork();
    *(void **)(state + 0x810) = Ov000_LoadChapterScript(*(int *)(state + 0x818));
    Story_Advance(1);
}
