/* func_ov006_021b8d1c: conditional Task_InvokeLocked + clear at obj + 0xc000 + 0xa90.
 *
 * 12 insns, 0x30 bytes.
 */

extern void Task_InvokeLocked(void *p);

typedef struct {
    char  _pad_00[0xca90];
    void *handle;
} ov006_obj_t;

int func_ov006_021b8d1c(ov006_obj_t *obj) {
    void *p = obj->handle;
    if (p != 0) {
        Task_InvokeLocked(p);
        obj->handle = 0;
    }
    return 1;
}
