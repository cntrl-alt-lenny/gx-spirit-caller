/* func_0200ad74: if data_02186a08[0x14] is non-null, dispatch it via
 * Task_InvokeLocked and then clear the slot.
 */

extern void Task_InvokeLocked(void *p);

typedef struct {
    char  _pad_00[0x14];
    void *slot;
} data_02186ae8_t;

extern data_02186ae8_t data_02186a08;

void func_0200ad74(void) {
    void *p = data_02186a08.slot;
    if (p == 0) return;
    Task_InvokeLocked(p);
    data_02186a08.slot = 0;
}
