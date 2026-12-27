/* Free the cells of each entry before releasing the list and its owner. */
extern void Task_InvokeLocked(void *block);

typedef struct Node0200af24 {
    char pad[0xc];
    void **cells;
} Node0200af24;

typedef struct Cont0200af24 {
    int count;
    Node0200af24 **list;
} Cont0200af24;

int Object3d_FreeColourTracks(Cont0200af24 *group) {
    int i;
    int j;
    int count;

    if (group != 0) {
        count = group->count;
        for (i = 0; i < count; i++) {
            for (j = 0; j < 13; j++) {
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
