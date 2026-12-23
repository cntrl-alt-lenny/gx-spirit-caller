struct S0207d1e8_Obj;
extern void NNSi_FndInitHeapHead(struct S0207d1e8_Obj *a0, int a1, int a2, int a3, unsigned short a4);
void *InitFrameHeap(void *heap, int size, unsigned short flags)
{
    int *fields = (int *)((char *)heap+0x24);
    NNSi_FndInitHeapHead(heap, 0x46524d48, (int)(fields+3), size, flags);
    *(int *)((char *)heap+0x24) = *(int *)((char *)heap+0x18);
    fields[1] = *(int *)((char *)heap+0x1c);
    fields[2] = 0;
    return heap;
}
