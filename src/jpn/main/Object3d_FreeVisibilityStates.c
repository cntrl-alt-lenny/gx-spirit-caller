/* Free an allocated block and report whether there was one. */
extern void Task_InvokeLocked(void *block);

int Object3d_FreeVisibilityStates(void *block) {
    if (block == 0) {
        return 0;
    }
    Task_InvokeLocked(block);
    return 1;
}
