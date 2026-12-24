/* func_020068f4: free every block of the heap that belongs to `group` (func_020068b4 tests each). */
typedef struct {
    char pad0[0x1c];
    void *heap;
} State;

extern State data_02104f1c;
extern void func_020068b4(void *block, void *heap, int group);
extern void func_0207d320(void *heap, void (*visit)(void *block, void *heap, int group), int group);

void func_020068f4(int group) {
    func_0207d320(data_02104f1c.heap, func_020068b4, group);
}
