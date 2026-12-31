#include "game/os_state.h"
#include "game/vram_owners.h"

/* The flag lies at a multiple of 4, which only a file with a larger variable after it gives. */
volatile unsigned short gOsiResetReady;
unsigned int gOsVramLockedBanks;
unsigned short gOsiVramBankOwners[9];
