struct S0207d1e8_Obj;
extern void NNSi_FndInitHeapHead(struct S0207d1e8_Obj *heap, int tag, void *start, void *end,
    unsigned short flags);

void *InitFrameHeap(void *heap, void *end, unsigned short flags) {
    void **fields = (void **)((char *)heap + 0x24);

    NNSi_FndInitHeapHead(heap, 0x46524d48, fields + 3, end, flags);
    *(void **)((char *)heap + 0x24) = *(void **)((char *)heap + 0x18);
    fields[1] = *(void **)((char *)heap + 0x1c);
    fields[2] = 0;
    return heap;
}
