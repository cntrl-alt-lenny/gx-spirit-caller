#include "../game/cell_animation.h"
#include "../game/sprite_list.h"

void NNS_G2dSetImagePaletteLocation(SpritePaletteLocation *palette, int engine, int offset) {
    palette->location[engine] = offset;
}
