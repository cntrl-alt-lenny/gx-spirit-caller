/* Memory_FreeGroup: free every block of the heap that belongs to `group` (Memory_FreeIfGroup tests each). */
typedef struct {
    char pad0[0x1c];
    void *heap;
} State;

extern State data_02104f1c;
extern void Memory_FreeIfGroup(void *block, void *heap, int group);
extern void func_0207d320(void *heap, void (*visit)(void *block, void *heap, int group), int group);

void Memory_FreeGroup(int group) {
    func_0207d320(data_02104f1c.heap, Memory_FreeIfGroup, group);
}
