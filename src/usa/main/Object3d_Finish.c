/* Object3d_Finish: if gObject3dState[0x14] is non-null, dispatch it via
 * Task_InvokeLocked and then clear the slot.
 */

extern void Task_InvokeLocked(void *p);

typedef struct {
    char  _pad_00[0x14];
    void *slot;
} data_02186ae8_t;

extern data_02186ae8_t gObject3dState;

void Object3d_Finish(void) {
    void *p = gObject3dState.slot;
    if (p == 0) return;
    Task_InvokeLocked(p);
    gObject3dState.slot = 0;
}
