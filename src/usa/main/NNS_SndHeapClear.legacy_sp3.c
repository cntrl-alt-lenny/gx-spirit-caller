#include <nnsys/fnd.h>

#include "../game/library_objects.h"

extern void *NNS_FndGetPrevListObject(FndList *list, void *object);
extern void NNS_FndFreeToFrmHeap(void *p, int flags);
extern void EraseSync(void);
extern int NewSection(SndHeap *p);

void NNS_SndHeapClear(SndHeap *p) {
    SndHeapSection *group;
    SndHeapBlock *node;
    int called = 0;

    group = NNS_FndGetPrevListObject(&p->sectionList, 0);
    while (group) {
        node = NNS_FndGetPrevListObject(&group->blocks, 0);
        while (node) {
            if (node->dispose) {
                node->dispose(node + 1, node->size, node->arg1, node->arg2);
                called = 1;
            }
            node = NNS_FndGetPrevListObject(&group->blocks, node);
        }
        NNS_FndRemoveListObject(&p->sectionList, group);
        group = NNS_FndGetPrevListObject(&p->sectionList, 0);
    }
    NNS_FndFreeToFrmHeap(p->frameHeap, 3);
    if (called) {
        EraseSync();
    }
    NewSection(p);
}
