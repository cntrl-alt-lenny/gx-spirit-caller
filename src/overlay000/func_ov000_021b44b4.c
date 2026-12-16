struct Stack {
    int *data;
    int count;
    int capacity;
};

int func_ov000_021b44b4(void *context, struct Stack *stack) {
    int *entry;

    if (stack->count == 0) {
        entry = 0;
    } else {
        entry = &stack->data[--stack->count];
    }
    return *entry;
}
