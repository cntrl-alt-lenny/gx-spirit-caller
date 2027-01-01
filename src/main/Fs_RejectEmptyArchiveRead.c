/* The empty archive has nothing to read: always 1, a failure. */

#include "game/file_system.h"

int Fs_RejectEmptyArchiveRead(void) { return 1; }
