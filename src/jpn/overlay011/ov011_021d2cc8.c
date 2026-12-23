/* func_ov011_021d2cc8: conditional dispatch + clear.
 *   p = data_ov011_021d4720[0xc];
 *   if (p) { Task_InvokeLocked(p); data_ov011_021d4720[0xc] = NULL; }
 */

extern void Task_InvokeLocked(void *p);

typedef struct {
    char  _pad_00[0xc];
    void *handle;
} data_ov011_021d4800_t;

extern data_ov011_021d4800_t data_ov011_021d4720;

void func_ov011_021d2cc8(void) {
    void *p = data_ov011_021d4720.handle;
    if (p == 0) return;
    Task_InvokeLocked(p);
    data_ov011_021d4720.handle = 0;
}
