#include "ov004_wifi.h"

extern void func_02081598(TextCanvas *a0, int a1, int a2, int a3, int a4, int a5, int flags, const void *x0);

void func_ov004_021fee8c(UiCanvas *self, int a1, int a2, int a3, int a4, int a5, int flags, const u16 *x0)
{
    func_02081598(&self->text, a1, a2, a3, a4, a5, flags, x0);
}
