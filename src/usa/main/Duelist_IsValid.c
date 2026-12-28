struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);

int Duelist_IsValid(int duelist) {
    (void) GetSystemWork();
    if (duelist >= 100) {
        goto zero;
    }
    if (duelist > 0) {
        return 1;
    }
zero:
    return 0;
}
