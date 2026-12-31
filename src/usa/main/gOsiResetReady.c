#include "../game/os_state.h"
#include "../game/vram_owners.h"

/* The flag lies at a multiple of 4, with two unused bytes before the next variable. */
volatile unsigned short gOsiResetReady;
unsigned int gOsVramLockedBanks;
unsigned short gOsiVramBankOwners[9];
