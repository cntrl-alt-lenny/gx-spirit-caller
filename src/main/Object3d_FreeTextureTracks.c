extern void Task_InvokeLocked(void *block);

typedef struct {
    int count;
    void **tasks;
} task_list_06c_t;

int Object3d_FreeTextureTracks(task_list_06c_t *list) {
    int i;
    int count;

    if (list != 0) {
        count = list->count;
        for (i = 0; i < count; i++) {
            void *block = list->tasks[i];

            if (block != 0) {
                Task_InvokeLocked(block);
            }
        }
        Task_InvokeLocked(list->tasks);
        Task_InvokeLocked(list);
        return 1;
    }
    return 0;
}
