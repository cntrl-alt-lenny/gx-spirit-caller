/* Free each block, then the array and the list itself. */
extern void Task_InvokeLocked(void *block);

typedef struct {
    int count;
    void **arr; /* 0x4 */
} List;

int Object3d_FreeVisibilityTracks(List *list) {
    int i;

    if (list) {
        int count = list->count;

        i = 0;
        if (count > 0) {
            do {
                void *block = list->arr[i];

                if (block) {
                    Task_InvokeLocked(block);
                }
                i++;
            } while (i < count);
        }
        Task_InvokeLocked((void *)list->arr);
        Task_InvokeLocked((void *)list);
        return 1;
    }
    return 0;
}
