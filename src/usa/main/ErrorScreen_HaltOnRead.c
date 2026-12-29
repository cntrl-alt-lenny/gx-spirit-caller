#include "../game/save_io.h"

/* ErrorScreen_Show  Reports error 1, then halts. */

void ErrorScreen_HaltOnRead(void) {
    ErrorScreen_Show(1);
    for (;;) {
    }
}
