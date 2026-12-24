/* func_02048208 - main - class C (bind-vs-reload)
 * store arg0 into the pointer var, memset 0x260, then RELOAD *pp per field store
 * _LIT0 = gDwcLogin : global pointer object (written here)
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

extern Ctrl *gDwcLogin;

void func_02048208(Ctrl *a0, int a1, int a2, int a3,
                   int a4, int a5, int a6, int a7)
{
    gDwcLogin = a0;
    MI_CpuFill8(a0, 0, 0x260);

    gDwcLogin->f0  = a2;
    gDwcLogin->f4  = 0;
    gDwcLogin->f8  = a3;
    gDwcLogin->fc  = a4;
    gDwcLogin->f10 = a5;
    gDwcLogin->f14 = a6;
    gDwcLogin->f18 = a7;
    gDwcLogin->f1c = a1;
}
