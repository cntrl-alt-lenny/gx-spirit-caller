#include "../game/ov000_story.h"

char *Ov000_GetLabelTiles(const Label *label) {
    return (char *)(label->tiles + (label->engine == ENGINE_MAIN ? 0x6400000 : 0x6600000));
}
