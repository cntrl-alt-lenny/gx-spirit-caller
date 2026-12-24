#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_ClearBackground(void) {
    Fill32(0, &data_ov000_021c74b4, sizeof(Background));
}
