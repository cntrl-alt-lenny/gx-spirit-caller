/* Free an allocated block and report whether there was one. */

#include "../game/object_animation.h"

int Object3d_FreeVisibilityStates(void *block) {
    if (block == 0) {
        return 0;
    }
    Memory_FreeBlock(block);
    return 1;
}
