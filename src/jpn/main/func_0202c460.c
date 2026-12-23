/* func_0202c460: dispatch Task_InvokeLocked through 2-level indirection
 * and clear the slot.
 */

extern void Task_InvokeLocked(void *p);

typedef struct {
    char  _pad_00[0x8];
    void **slot;            /* +0x8: pointer to the actual handle slot */
} data_0219a93c_t;

extern data_0219a93c_t data_0219a85c;

void func_0202c460(void) {
    void *p = *data_0219a85c.slot;
    if (p == 0) return;
    Task_InvokeLocked(p);
    *data_0219a85c.slot = 0;
}
