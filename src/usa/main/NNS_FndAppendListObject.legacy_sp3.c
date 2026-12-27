extern void SetFirstObject(char *list, char *object);

void NNS_FndAppendListObject(char *list, char *object) {
    unsigned short off;
    char *oldTail;

    if (*(int *)list == 0) {
        SetFirstObject(list, object);
        return;
    }

    off = *(unsigned short *)(list + 0xa);
    oldTail = *(char **)(list + 0x4);
    *(int *)(object + off) = (int)oldTail;
    *(int *)(object + off + 4) = 0;

    off = *(unsigned short *)(list + 0xa);
    oldTail = *(char **)(list + 0x4);
    *(int *)(oldTail + off + 4) = (int)object;

    *(int *)(list + 4) = (int)object;

    *(unsigned short *)(list + 0x8) += 1;
}
