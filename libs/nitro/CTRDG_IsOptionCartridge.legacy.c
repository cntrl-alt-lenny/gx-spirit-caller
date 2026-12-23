#include <nitro/types.h>

extern int func_020a5f8c(void); /* the cartridge from start-up is still in the slot */
extern int func_020a60a8(void); /* bit 0 of the cartridge flags at 0x027ffc35 */

/* Whether the slot holds a cartridge without that bit. */
BOOL CTRDG_IsOptionCartridge(void) {
    if (func_020a5f8c() && !func_020a60a8()) {
        return TRUE;
    }
    return FALSE;
}
