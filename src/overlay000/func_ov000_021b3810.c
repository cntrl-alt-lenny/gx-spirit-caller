typedef struct {
    void *points;
} Path;

extern void Task_InvokeLocked(void *p);

void func_ov000_021b3810(Path *path) {
    if (path == 0) return;
    if (path->points != 0) {
        Task_InvokeLocked(path->points);
    }
    Task_InvokeLocked(path);
}
