#include "game/os_state.h"
#include "game/vram_owners.h"

unsigned short gOsiResetInitDone;
volatile unsigned short gOsiResetReady;
unsigned int gOsVramLockedBanks;
