/* Free the cells of each entry before releasing the list and its owner. */
extern void Task_InvokeLocked(void *block);

typedef struct Node0200afc8 {
    char pad[0x8];
    void **cells;
} Node0200afc8;

typedef struct Cont0200afc8 {
    int count;
    Node0200afc8 **list;
} Cont0200afc8;

int Object3d_FreeMatrixTracks(Cont0200afc8 *group) {
    int i;
    int j;
    int count;

    if (group != 0) {
        count = group->count;
        for (i = 0; i < count; i++) {
            for (j = 0; j < 5; j++) {
                void *cell = group->list[i]->cells[j];

                if (cell != 0) {
                    Task_InvokeLocked(cell);
                }
            }
            if (group->list[i]->cells != 0) {
                Task_InvokeLocked(group->list[i]->cells);
            }
            if (group->list[i] != 0) {
                Task_InvokeLocked(group->list[i]);
            }
        }
        Task_InvokeLocked(group->list);
        Task_InvokeLocked(group);
        return 1;
    }
    return 0;
}
