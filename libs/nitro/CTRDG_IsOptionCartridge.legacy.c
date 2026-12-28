#include <nitro/types.h>

extern int Cartridge_CheckIdentity(void); /* the cartridge from start-up is still in the slot */
extern unsigned int Cartridge_GetNonOptionBit(void); /* bit 0 of the cartridge flags at 0x027ffc35 */

/* Whether the slot holds a cartridge without that bit. */
BOOL CTRDG_IsOptionCartridge(void) {
    if (Cartridge_CheckIdentity() && !Cartridge_GetNonOptionBit()) {
        return TRUE;
    }
    return FALSE;
}
