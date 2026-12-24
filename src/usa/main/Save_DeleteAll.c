/* Save_DeleteAll: 7-call sequence with conditional 50-iter loop + final field set. */

extern void Save_ResetData(void);
extern int func_02034a18(void);
extern int  Save_Exists(void);
extern int Save_EraseBlocks(void);
extern int Save_EraseFriends(void);
extern int  Save_EraseRecipe(int i);

typedef struct {
    char _pad0[0xc];
    int  f_c;
} state_02104f3c_t;
extern state_02104f3c_t gSaveState;

int Save_DeleteAll(void) {
    Save_ResetData();
    func_02034a18();
    if (Save_Exists()) {
        int i;
        Save_EraseBlocks();
        Save_EraseFriends();
        for (i = 0; i < 0x32; i++) {
            Save_EraseRecipe(i);
        }
    }
    gSaveState.f_c = -1;
    return 1;
}
