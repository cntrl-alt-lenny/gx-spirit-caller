#include "game/cartridge_slot.h"
#include "game/cartridge_state.h"

/* Of variables with the same size, the compiler places the first one last. */
int (*gCtrdgPulledOutCallback)(int);
int gCtrdgEnabled;
CartridgeWork gCtrdgInitState;
int gCtrdgSharedInfoInitDone;
int data_021a9940;
int gCtrdgInitialized;
int gCtrdgPulledOut;
