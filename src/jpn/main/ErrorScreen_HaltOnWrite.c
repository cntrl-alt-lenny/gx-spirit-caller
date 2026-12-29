#include "../game/save_io.h"

/* ErrorScreen_Show  Reports error 4, then halts. */

void ErrorScreen_HaltOnWrite(void) {
    ErrorScreen_Show(4);
    for (;;) {
    }
}
