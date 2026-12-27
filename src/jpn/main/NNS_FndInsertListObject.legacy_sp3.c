#include <nnsys/fnd.h>

extern void NNS_FndPrependListObject(void *hdr, void *b);

void NNS_FndInsertListObject(void *list, void *before, void *object) {
    if (before == 0) {
        NNS_FndAppendListObject(list, object);
        return;
    }
    if (before == *(void **)list) {
        NNS_FndPrependListObject(list, object);
        return;
    }
    {
        unsigned short off = *(unsigned short *)((char *)list + 0xa);
        char *aLink = (char *)before + off;
        char *bLink = (char *)object + off;
        void *aNext = *(void **)aLink;
        *(void **)bLink = aNext;
        *(void **)(bLink + 4) = before;
        *(void **)((char *)aNext + off + 4) = object;
        off = *(volatile unsigned short *)((char *)list + 0xa);
        *(void **)((char *)before + off) = object;
        {
            unsigned short *countPtr = (unsigned short *)((char *)list + 8);
            *countPtr = *countPtr + 1;
        }
    }
}
