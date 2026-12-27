#include "../game/ov002_turn.h"

/* The existing interface returns the link-ended flag in a pointer-sized word. */
void *Ov002_HasLinkEnded(void) {
    return (void *)TURN.linkEnded;
}
