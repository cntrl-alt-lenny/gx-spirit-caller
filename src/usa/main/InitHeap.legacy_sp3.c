#include "../game/heap_ops.h"
#include "../game/sequence_player.h"
#include <nnsys/fnd.h>

#include "../game/library_objects.h"

int InitHeap(SndHeap *p, void *heap) {
    NNS_FndInitList(&p->sectionList, 0xc);
    p->frameHeap = heap;
    if (NewSection(p) != 0) {
        return 1;
    }
    return 0;
}
