#include "../game/text.h"
#include <nitro/mi.h>

extern void Memory_FreeGroup(int group);

void Text_FreeFonts(void) {
    Memory_FreeGroup(FONT_GROUP);
    Fill32(0, data_02102c24, sizeof(data_02102c24));
}
