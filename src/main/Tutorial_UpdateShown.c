/* Tutorial_UpdateShown: refresh two 8-word bitfield snapshots from
 * gSave (+0x1868 / +0x1888) via Tutorial_ListShown, report whether the
 * first snapshot differs from what was previously stored, then commit the
 * fresh snapshots back and run the deferred-task drain CardData_Free. */

#include <nitro/mi.h>

extern void CardData_Load(int flag);
extern void Tutorial_ListShown(int *out1, int *out2);
extern void CardData_Free(void);

typedef struct {
    char _pad_00[0x14];
    unsigned int f_14 : 3;
    unsigned int      : 29;
} state_02104f3c_t;
extern state_02104f3c_t gSaveState;

extern unsigned int gSave[];

int Tutorial_UpdateShown(void) {
    int buf20[8];
    int buf0[8];
    unsigned int *g = gSave;
    int result = 0;
    int i;

    CardData_Load(gSaveState.f_14);
    Tutorial_ListShown(buf20, buf0);

    for (i = 0; i < 8; i++) {
        if ((buf20[i] ^ (int)g[0x61a + i]) != 0) {
            result = 1;
            break;
        }
    }

    Copy32(buf20, &g[0x61a], 0x20);
    Copy32(buf0, &g[0x622], 0x20);
    CardData_Free();

    return result;
}
