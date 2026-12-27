extern void SetFirstObject(char *list, char *object);

void NNS_FndPrependListObject(char *r0, char *r1) {
    unsigned short off;
    char *oldHead;

    if (*(int *)r0 == 0) {
        SetFirstObject(r0, r1);
        return;
    }

    off = *(unsigned short *)(r0 + 0xa);
    *(int *)(r1 + off) = 0;
    *(int *)(r1 + off + 4) = *(int *)r0;

    off = *(unsigned short *)(r0 + 0xa);
    oldHead = *(char **)r0;
    *(int *)(oldHead + off) = (int)r1;

    *(int *)r0 = (int)r1;

    *(unsigned short *)(r0 + 0x8) += 1;
}
