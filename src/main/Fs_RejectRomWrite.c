/* The cartridge cannot be written to: always 1, a failure. */

#include "game/file_system.h"

int Fs_RejectRomWrite(void) { return 1; }
