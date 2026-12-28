#include "../game/ov000_story.h"

/* Clears a PathOwner and frees its path. */
void Ov000_ResetOwnerAndFreePath(void *owner) {
    PathOwner *pathOwner = owner;

    Ov000_ResetPathOwner(pathOwner);
    Ov000_FreePath(pathOwner->path);
    pathOwner->path = 0;
}
