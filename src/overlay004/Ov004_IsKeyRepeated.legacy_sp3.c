#include "ov004_wifi.h"

/* Whether the buttons were pressed now, or have been held long enough to count again. */
BOOL Ov004_IsKeyRepeated(int keys) {
    return keys == (keys & gOv004_Input->keyRepeat);
}
