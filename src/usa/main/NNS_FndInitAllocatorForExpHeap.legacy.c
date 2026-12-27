extern unsigned char data_020bedb0[];

typedef struct {
    void *vtable;
    int a, b, state;
} Object;

void NNS_FndInitAllocatorForExpHeap(Object *allocator, int a, int b) {
    allocator->vtable = data_020bedb0;
    allocator->a = a;
    allocator->b = b;
    allocator->state = 0;
}
