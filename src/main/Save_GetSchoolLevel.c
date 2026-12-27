#include "game/types.h"

extern struct {
    char pad00[0x52];
    u16 level;                      /* gSave.level */
} data_0210594c;

u32 Save_GetSchoolLevel(void) {
    return data_0210594c.level;
}
