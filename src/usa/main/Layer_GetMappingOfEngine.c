#include "../game/graphics_file.h"

int Layer_GetMappingOfEngine(int engine) {
    return Layer_GetSpriteMapping(Layer_GetSpriteLayer(engine));
}
