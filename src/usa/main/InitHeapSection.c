/* InitHeapSection: makes an empty list; the two pointers stand first in each object. */
#include "../game/heap_ops.h"
#include <nnsys/fnd.h>

#include "../game/library_objects.h"

void InitHeapSection(SndHeapSection *section) {
    NNS_FndInitList(&section->blocks, 0);
}
