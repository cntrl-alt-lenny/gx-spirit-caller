extern void Task_InvokeLocked(void *block);

typedef struct {
    char _pad_00[0x14];
    void *objects;
} data_02186ae8_t;

extern data_02186ae8_t gObject3dState;

void Object3d_Finish(void) {
    void *objects = gObject3dState.objects;

    if (objects == 0) {
        return;
    }
    Task_InvokeLocked(objects);
    gObject3dState.objects = 0;
}
