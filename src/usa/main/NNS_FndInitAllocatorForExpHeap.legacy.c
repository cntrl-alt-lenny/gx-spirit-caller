extern unsigned char gExpHeapAllocatorFunctions[];

typedef struct {
    void *vtable;
    int a, b, state;
} Object;

void NNS_FndInitAllocatorForExpHeap(Object *allocator, int a, int b) {
    allocator->vtable = gExpHeapAllocatorFunctions;
    allocator->a = a;
    allocator->b = b;
    allocator->state = 0;
}
