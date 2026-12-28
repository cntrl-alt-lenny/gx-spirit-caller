#include "../game/ov000_story.h"

/* The address of the label's tiles in the sprite memory of its screen. */
char *Ov000_GetLabelTiles(const Label *label) {
    return (char *)(label->tiles + (label->engine == ENGINE_MAIN ? OBJ_TILES : SUB_OBJ_TILES));
}
