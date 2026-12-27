/* SOCLi_StartupSocket: critsec'd indirect call through data_0219ecd8's vtable
 * (field_18), then dispatch cleanup calls on the result if non-null.
 */

#include <nitro/os_irq.h>

typedef void *(*Cb0x18_t)(void *);

typedef struct {
    unsigned char _pad_00[0x18];
    Cb0x18_t field_18;
} Vt_0206c380_t;

extern Vt_0206c380_t *data_0219ecd8;
extern void *SOCLi_GetSizeSocket(void *self);
extern void MI_CpuFill8(void *a, int b, void *c);
extern char *SOCLi_InitSocket(void *obj, void *desc);
extern void func_0206e590(void *a);

void *SOCLi_StartupSocket(void *param0) {
    void *r4 = SOCLi_GetSizeSocket(param0);
    void *r6;
    int irq = OS_DisableIrq();
    r6 = data_0219ecd8->field_18(r4);
    if (r6 != 0) {
        MI_CpuFill8(r6, 0, r4);
        SOCLi_InitSocket(r6, param0);
        func_0206e590(r6);
    }
    OS_RestoreIrq(irq);
    return r6;
}
