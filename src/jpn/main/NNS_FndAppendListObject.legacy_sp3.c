extern void SetFirstObject(char *, char *);

void NNS_FndAppendListObject(char *r0, char *r1) {
    unsigned short off;
    char *oldTail;

    if (*(int *)r0 == 0) {
        SetFirstObject(r0, r1);
        return;
    }

    off = *(unsigned short *)(r0 + 0xa);
    oldTail = *(char **)(r0 + 0x4);
    *(int *)(r1 + off) = (int)oldTail;
    *(int *)(r1 + off + 4) = 0;

    off = *(unsigned short *)(r0 + 0xa);
    oldTail = *(char **)(r0 + 0x4);
    *(int *)(oldTail + off + 4) = (int)r1;

    *(int *)(r0 + 4) = (int)r1;

    *(unsigned short *)(r0 + 0x8) += 1;
}
