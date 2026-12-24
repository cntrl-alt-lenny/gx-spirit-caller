/* Save_Exists: returns 1 iff `gSaveState.f_c >= 0` (signed). */

typedef struct {
    char _pad[0xc];
    int  f_c;
} state_02104f3c_t;

extern state_02104f3c_t gSaveState;

int Save_Exists(void) {
    return gSaveState.f_c >= 0;
}
