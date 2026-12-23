/* func_02048208 - main - class C (bind-vs-reload)
 * store arg0 into the pointer var, memset 0x260, then RELOAD *pp per field store
 * _LIT0 = data_0219db98 : global pointer object (written here)
 */
#include <nitro/mi.h>

typedef struct {
    int f0;     /* +0x00 */
    int f4;     /* +0x04 */
    int f8;     /* +0x08 */
    int fc;     /* +0x0c */
    int f10;    /* +0x10 */
    int f14;    /* +0x14 */
    int f18;    /* +0x18 */
    int f1c;    /* +0x1c */
} Ctrl;

extern Ctrl *data_0219db98;

void func_02048208(Ctrl *a0, int a1, int a2, int a3,
                   int a4, int a5, int a6, int a7)
{
    data_0219db98 = a0;
    MI_CpuFill8(a0, 0, 0x260);

    data_0219db98->f0  = a2;
    data_0219db98->f4  = 0;
    data_0219db98->f8  = a3;
    data_0219db98->fc  = a4;
    data_0219db98->f10 = a5;
    data_0219db98->f14 = a6;
    data_0219db98->f18 = a7;
    data_0219db98->f1c = a1;
}
