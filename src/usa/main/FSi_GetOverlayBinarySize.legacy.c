#include "../game/file_system.h"

/* The length of the overlay's binary as it is loaded, before any unpacking: packedSize when it is
 * compressed, else ramSize. */
unsigned int FSi_GetOverlayBinarySize(unsigned char *overlay) {
    FsOverlayInfo *info = (FsOverlayInfo *)overlay;

    if (info->flags & 1) {
        return info->packedSize;
    }
    return info->ramSize;
}
