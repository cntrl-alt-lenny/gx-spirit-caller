#include <nnsys/fnd.h>

extern void NNS_FndPrependListObject(void *hdr, void *b);

void NNS_FndInsertListObject(void *hdr, void *a, void *b) {
    if (a == 0) {
        NNS_FndAppendListObject(hdr, b);
        return;
    }
    if (a == *(void **)hdr) {
        NNS_FndPrependListObject(hdr, b);
        return;
    }
    {
        unsigned short off = *(unsigned short *)((char *)hdr + 0xa);
        char *aLink = (char *)a + off;
        char *bLink = (char *)b + off;
        void *aNext = *(void **)aLink;
        *(void **)bLink = aNext;
        *(void **)(bLink + 4) = a;
        *(void **)((char *)aNext + off + 4) = b;
        off = *(volatile unsigned short *)((char *)hdr + 0xa);
        *(void **)((char *)a + off) = b;
        {
            unsigned short *countPtr = (unsigned short *)((char *)hdr + 8);
            *countPtr = *countPtr + 1;
        }
    }
}
