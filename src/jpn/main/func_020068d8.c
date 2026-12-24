/* func_020068d8: free every block of the heap that belongs to `group` (func_02006898 tests each). */
typedef struct {
    char pad0[0x1c];
    void *heap;
} State;

extern State data_02104e3c;
extern void func_02006898(void *block, void *heap, int group);
extern void func_0207d238(void *heap, void (*visit)(void *block, void *heap, int group), int group);

void func_020068d8(int group) {
    func_0207d238(data_02104e3c.heap, func_02006898, group);
}
