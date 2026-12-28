struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);
extern char gMapMarkEntries[];

char *MapMark_GetEntry(int idx) {
    (void)GetSystemWork();
    return gMapMarkEntries + (idx - 1) * 6;
}
