struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);

int SysWork_ReturnZeroStub(void) {
    (void)GetSystemWork();
    return 0;
}
