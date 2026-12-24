/* Save_IsGameCleared: minimal pass-through thunk to SysWork_IsGameCleared. */

extern unsigned int SysWork_IsGameCleared(void);

unsigned int Save_IsGameCleared(void) {
    return SysWork_IsGameCleared();
}
